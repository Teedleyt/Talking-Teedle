#include "Teedle.hpp"
#include "Game.hpp"
#include <3ds.h>
#include <cstdio>
#include <cstring>
#include <citro2d.h>
#include <iostream>
#include <string>

//stores recorded audio
ndspWaveBuf waveBuf{};

//stores responses
ndspWaveBuf soundBuf{};

//Constructor
Teedle::Teedle(){
}


//SoundFX structure for storing data of game sounds
struct SoundFX
{
    s16* audioData = nullptr; 
    u32 sampleCount = 0;
    u32 audioDataSize = 0;
};

//Initilize NDSP, Microphone, and creates buffers for storing recorded audio
bool Teedle::initAudio()
{
    //allocate memory for recording
    micbuf = static_cast<u8*>(memalign(0x1000, micbuf_size));
    //Check if microphone buffer points to null
    if(micbuf == nullptr) //Error code 1
    {
        initMicBuf = false;
        errorcode = 1;
    }

    //allocate memory for saved audio
    recbuf = static_cast<u8*>(linearAlloc(recbuf_size));

    //Check if microphone buffer points to null
    if(recbuf == nullptr) //Error code 2
    {
        initRecBuf = false;
        errorcode = 2;
    }

    //Attempt to initilize the microphone
    if(R_SUCCEEDED(micInit(micbuf, micbuf_size)) && initMicBuf && initRecBuf) //Error code 3
    {
        u8 gain = 0;
        if(R_SUCCEEDED(MICU_GetGain(&gain)))
        {
            if(R_SUCCEEDED(MICU_SetGain(gain + 10)))
            {
            initMic = true;
            }
        } 
    }
    else
    {
        initMic = false;
        errorcode = 3;
    }

    //Attempt to initilize the microphone if the microphone was successfully initialized
    if(initMic)
    {
        if(R_SUCCEEDED(ndspInit())) //Error code 4
        {
            initSpeaker = true;
            //Congifures speakers for user audio playback
            ndspChnReset(0);
            ndspChnSetInterp(0, NDSP_INTERP_LINEAR);
            ndspChnSetRate(0, 16360);
            ndspChnSetFormat(0, NDSP_FORMAT_MONO_PCM16);
            waveBuf.data_vaddr = recbuf;
            waveBuf.looping = false;

            //Configures speakers for sound FX playback
            ndspChnReset(1);
            ndspChnSetInterp(1, NDSP_INTERP_LINEAR);
            ndspChnSetRate(1, 22050);
            ndspChnSetFormat(1, NDSP_FORMAT_MONO_PCM16);
            float mix[12] = {0};
            mix[0] = 60;
            mix[1] = 60;
            ndspChnSetMix(1, mix);
            soundBuf.data_vaddr = nullptr;
            soundBuf.looping = false;
            audio_initialized = true;
        }
        else
        {
          initSpeaker = false;
          errorcode = 4;  
        } 
    }
    
    if(loadSounds())
    {
        if(audio_initialized) return true;
    }
    return false; 
}

//Starts microphone sampling
void Teedle::startRecording()
{
 if(R_SUCCEEDED(MICU_StartSampling(MICU_ENCODING_PCM16_SIGNED, MICU_SAMPLE_RATE_16360, 0, micbuf_size - 4, false)) && !micIsSampling) //Error code 5
 {
    micbuf_pos = 0;
    micIsSampling = true;
    audioState = AudioState::Recording;
 }
 else errorcode = 5;  
}

//Stops microphone sampling
void Teedle::stopRecording() //Error code 6
{
    if(micIsSampling && R_SUCCEEDED(MICU_StopSampling()))
    {
        micIsSampling = false;
        audioState = AudioState::Idle;
    }
    else errorcode = 6;
}

//Updates recording and checks if limit was reached
void Teedle::updateRecording(bool callingTeedle) //Error code 7
{
    if(micIsSampling)
    {
        micbuf_pos = micGetLastSampleOffset();
        recbuf_pos = micbuf_pos;
        audioPlayed = 0;
        if(micbuf_pos > micbuf_size - 10)
        {
            stopRecording();
            if(callingTeedle)
            {
                Game::randomNumber = rand() %6;
                respond(Game::randomNumber);
            }
            else playAudio();
            audioPlayed = 1;

        }
    }
    //else errorcode = 7;
}

//Checks if a recording or response finished playing
void Teedle::updatePlayback()
{
    if(audioState == AudioState::Playing)
    {
        if(waveBuf.status == NDSP_WBUF_DONE)
        {
            audioState = AudioState::Idle;
        }
    }
    else if(audioState == AudioState::Responding)
    {
        if(soundBuf.status == NDSP_WBUF_DONE)
        {
            audioState = AudioState::Idle;
        }
    }
    
}

//Plays user recorded audio
void Teedle::playAudio()
{

 if((micbuf_pos > 16360 && audioPlayed == 0) && audio_initialized)
 {
 ndspChnSetRate(0, 16360 * 1.50);
 memcpy(recbuf, micbuf, recbuf_pos);
 waveBuf.nsamples = recbuf_pos/2;
 DSP_FlushDataCache(recbuf, recbuf_pos);
 ndspChnWaveBufAdd(0, &waveBuf);
 audioState = AudioState::Playing;
 } 
 
}

//Plays Teedle responses
void Teedle::playSound(SoundFX &soundfx)
{
    if(audio_initialized && (soundBuf.status != NDSP_WBUF_PLAYING && soundBuf.status != NDSP_WBUF_QUEUED) && soundfx.audioData != nullptr)
    {
       soundBuf.data_vaddr = soundfx.audioData;
       soundBuf.nsamples = soundfx.sampleCount;
       DSP_FlushDataCache(soundfx.audioData, soundfx.audioDataSize);
       ndspChnWaveBufAdd(1, &soundBuf);
       audioState = AudioState::Responding; 
    }
 
}

//Takes in a random number for responses or a fixed number for sound effects and plays it
// 6 = answer phone      7 = hang up phone   8 = punch | sound effects not added yet
void Teedle::respond(int response)
{
    switch (response)
   {
    case 0: 
        playSound(teedleYes);
        break;
    case 1:
        playSound(teedleNo);
        break;
    case 2:
        playSound(teedleLaugh);
        break;
    case 3:
        playSound(teedleEugh);
        break;
    case 4:
        playSound(teedleGetOut);
        break;
    case 5:
        if((rand() %4 == 1))
        {
            //game.playVineBoom = true;
            Game::playVineBoom = true;
            playSound(teedleVineBoom);
            break;
        }
        else
        {
            //game.playVineBoom = false;
            Game::playVineBoom = false;
            playSound(teedleEugh);
            break;
        }
    }
}


//Loads game sound effects from a file
bool Teedle::loadSound(const char* filePath, SoundFX &soundFX)
{
    FILE *PATH = fopen(filePath, "rb"); //opens the file given
    s16* playbackBuf; //buffer that PCM samples go into
    if(PATH == nullptr) //Makes sure the file opened and has stuff
    {
        return false;
    }
    else
    {
        fseek(PATH, 40, SEEK_SET); //Starting from start of file (SEEK_SET), move cursor 40 forward
        u32 audioSize; //Total size of audio buffer
        if(fread(&audioSize, 1, 4, PATH) != 4) //Should return 4 bytes (the 4 after data)
        {
            fclose(PATH);
            return false;
        }

        playbackBuf = static_cast<s16*>(linearAlloc(audioSize)); //Makes the playback buffer contain the PCM audio samples 
        if(playbackBuf == nullptr) //Checks to make sure playback buffer contains data
        {
            fclose(PATH);
            return false;
        }
        if(fread(playbackBuf, 1, audioSize, PATH) != audioSize) //Checks that the buffer is the size of the audioSize
        {
            fclose(PATH);
            linearFree(playbackBuf);
            return false;
        }

        soundFX.audioData = playbackBuf; //Sets SoundFX structure audioData to contain the info in playbackBuf
        soundFX.audioDataSize = audioSize; //Sets the SoundFX structure audioSize to be the size of the PCM segment
        soundFX.sampleCount = audioSize/2; //Sets sample count to be audioSize/2 because each sample is 2 bytes
        fclose(PATH);
        return true;
    }
}

//loads all game sounds (once)
bool Teedle::loadSounds()
{
    if(!loadSound("romfs:/audio/teedle-yes.wav", teedleYes)) return false;
    if(!loadSound("romfs:/audio/teedle-no.wav", teedleNo)) return false;
    if(!loadSound("romfs:/audio/teedle-laugh.wav", teedleLaugh)) return false;
    if(!loadSound("romfs:/audio/teedle-eugh.wav", teedleEugh)) return false;
    if(!loadSound("romfs:/audio/teedle-getout.wav", teedleGetOut)) return false;
    if(!loadSound("romfs:/audio/teedle-vineboom.wav", teedleVineBoom)) return false;
    return true;
}



//Returns the current AudioState of Teedle
Teedle::AudioState Teedle::getState() const
{
    return audioState;
    
}



//Gets error code from audio (does not work because error code can be the last thing that failed even if stuff failed before it)
int Teedle::getAudioError()
{
    return errorcode;
}

//Exits all sound systems
void Teedle::cleanupAudio()
{
    //Exits mic system if it was initialized
    if(initMic)
    {
        if(micIsSampling) MICU_StopSampling();
        micExit();
        free(micbuf);
    }

    //Exits speaker system if it was initialized
    if(initSpeaker)
    {
        ndspExit();
        linearFree(recbuf);
    }

    //Frees all sound effects
    if(teedleYes.audioData != nullptr)
    {
        linearFree(teedleYes.audioData);
    }
    if(teedleNo.audioData != nullptr)
    {
        linearFree(teedleNo.audioData);
    }
    if(teedleLaugh.audioData != nullptr)
    {
        linearFree(teedleLaugh.audioData);
    }
    if(teedleEugh.audioData != nullptr)
    {
        linearFree(teedleEugh.audioData);
    }
    if(teedleGetOut.audioData != nullptr)
    {
        linearFree(teedleGetOut.audioData);
    }
    if(teedleVineBoom.audioData != nullptr)
    {
        linearFree(teedleVineBoom.audioData);
    }
}


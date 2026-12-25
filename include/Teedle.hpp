#pragma once
#include "Game.hpp"
#include <3ds.h>
#include <cstdio>
#include <citro2d.h>
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>

class Teedle
{
    private:
    struct SoundFX
        {
            s16* audioData;
            u32 sampleCount;
            u32 audioDataSize;
        };
    
    
    public:
        Teedle();

        bool initAudio();
        void startRecording(); //start recording audio from microphone
        void stopRecording(); //stop recording audio from microphone
        void updateRecording(bool callingTeedle);
        void playAudio(); //Plays recorded output from player
        void respond(int response); //Plays sound to respond to player
        void updatePlayback();
        bool loadSound(const char* filePath, SoundFX &soundFX); //louds Teedle responses

   
        void cleanupAudio(); //Exits Microphone and NDSP
        int getAudioError(); //Doesn't work yet

        enum class AudioState //Different states Teedle is in based on what's happening
        {
            Idle,
            Listening,
            Recording,
            Responding,
            Playing
        };

        AudioState getState() const; //returns Teedle current AudioState


        

    private:


        AudioState audioState = AudioState::Idle;

        //AudioState audioState = AudioState::Idle;

        u32 micbuf_size = 0x30000;    
        u32 micbuf_pos = 0;

        u32 recbuf_size = 0x100000;
        u32 recbuf_pos = 0;

        u8* micbuf = nullptr;
        u8* recbuf = nullptr;

        bool audio_initialized = false;
        bool initMicBuf = true;
        bool initRecBuf = true;

        bool initMic = true;
        bool micIsSampling = false;
        bool initSpeaker = true;
        int errorcode = 0;
        int audioPlayed = 0;

        SoundFX teedleNo = SoundFX{};
        SoundFX teedleYes = SoundFX{};
        SoundFX teedleLaugh = SoundFX{};
        SoundFX teedleEugh = SoundFX{};
        SoundFX teedleGetOut = SoundFX{};
        SoundFX teedleVineBoom = SoundFX{};

        bool loadSounds();
        void playSound(SoundFX &soundfx);

        
};
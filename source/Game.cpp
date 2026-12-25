#include "Game.hpp"
#include "Teedle.hpp"
#include "Animations.hpp"
#include <3ds.h>
#include <cstdio>
#include <citro2d.h>
#include <cstdlib>
#include <ctime>

//constructor
Game::Game(){
}


Teedle teedle = Teedle();
Animations teedleYes = Animations();
Animations teedleNo = Animations();
Animations teedleEugh = Animations();
Animations teedleLaugh = Animations();
Animations teedleGetout  = Animations();
Animations teedleVineboom = Animations();
Animations teedleTalking = Animations();

bool Game::playVineBoom = false;

//stores the number for responses
int Game::randomNumber = 0;



//loads all the images from normal sprite sheet and animations sprite sheet
bool Game::loadImages()
{
  backgroundTop = C2D_SpriteSheetGetImage(spriteSheet, 0);
  backgroundBottom = C2D_SpriteSheetGetImage(spriteSheet, 1);
  phone = C2D_SpriteSheetGetImage(spriteSheet, 2);
  phoneCall = C2D_SpriteSheetGetImage(spriteSheet, 3);
  micOn = C2D_SpriteSheetGetImage(spriteSheet, 4);
  micOff = C2D_SpriteSheetGetImage(spriteSheet, 5);
  tIdle = C2D_SpriteSheetGetImage(spriteSheet, 6);
  tListen = C2D_SpriteSheetGetImage(spriteSheet, 7);

  teedleYes.loadAnimation(aniSpriteSheet, 0, 6, false);
  teedleNo.loadAnimation(aniSpriteSheet, 6, 6, false);
  teedleEugh.loadAnimation(aniSpriteSheet, 12, 6, false);
  teedleLaugh.loadAnimation(aniSpriteSheet, 18, 11, false);
  teedleGetout.loadAnimation(aniSpriteSheet, 29, 6, false);
  teedleVineboom.loadAnimation(aniSpriteSheet, 41, 9, false);
  teedleTalking.loadAnimation(aniSpriteSheet, 35, 6, true);

  


  
  return true;  
}


//Initiliaze the game
bool Game::initGame()
{
    //initilizae game
    gfxInitDefault();
    romfsInit();
    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
    C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
    C2D_Prepare();

    //Random number used to determine Teedle's responses
    srand(time(nullptr));
    randomNumber = 0;

    //Debug screen for if audio doesn't work (error code isn't set up properly)
    if(!teedle.initAudio())
    {
        consoleInit(GFX_BOTTOM, nullptr);
        printf("Failed to start audio system!\nCode: %d", teedle.getAudioError());
    }
    else{

        //Create screens
        topScreen = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
        bottomScreen = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);

        //Create sprite sheets from romfs
        spriteSheet = C2D_SpriteSheetLoad("romfs:/gfx/sprites.t3x"); //sprite sheet for game images and still Teedle
        aniSpriteSheet = C2D_SpriteSheetLoad("romfs:/gfx/anisprites.t3x"); //sprite sheet for animations
        if(spriteSheet == nullptr || aniSpriteSheet == nullptr)
        {
        end();
        return false;
        }

        //Get all iamges
        loadImages();


        return true;
    }   
}

void Game::render()
{
    //Begin render and clear top screen
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    C2D_TargetClear(topScreen, C2D_Color32(0, 0, 0, 255));
    C2D_SceneBegin(topScreen);
    C2D_DrawImageAt(backgroundTop, 0, 0, 0);

    //Render Teedle's character based on what Audio State he is in
    switch (teedle.getState())
    {
        case Teedle::AudioState::Idle:
        {
            C2D_DrawImageAt(tIdle, 157, 17, 0);
            break;
        }

        case Teedle::AudioState::Recording:
        {
            C2D_DrawImageAt(tListen, 157, 17, 0);
            break;
        }

        case Teedle::AudioState::Playing:
        {
            C2D_DrawImageAt(teedleTalking.getCurrentFrame(), 157, 17, 0);
            break;
        }

        case Teedle::AudioState::Responding:
        {
            getResponse();
            break;
        }

        default:
        {
            C2D_DrawImageAt(tIdle, 157, 17, 0);
            break;
        }


    }
    //end of top screen


    //clear bottom screen
    C2D_TargetClear(bottomScreen, C2D_Color32(0, 0, 0, 255));
    C2D_SceneBegin(bottomScreen);
    C2D_DrawImageAt(backgroundBottom, 0, 0, 0);
    


    //Show phone call image if calling Teedle
    if(callingTeedle)
    {
        C2D_DrawImageAt(phoneCall, 252, 31, 0);
    }
    else
    {
        C2D_DrawImageAt(phone, 252, 34, 0);
    }

    //Show "microphone on" image if recording audio
    if(teedle.getState() == Teedle::AudioState::Recording)
    {
     C2D_DrawImageAt(micOn, 143, 30, 0);   
    }
    else
    {
        C2D_DrawImageAt(micOff, 142, 30, 0); 
    }

    C3D_FrameEnd(0);
}

void Game::update()
{
    //scans all inputs
    hidScanInput();

    //Creates variables for when button is pressed, held, or released
    u32 kDown = hidKeysDown();
    u32 kHeld = hidKeysHeld();
    u32 kUp = hidKeysUp();
    
    //START to exit
    if(kDown & KEY_START) running = false;

    //Checks for touch inputs
    
    touchPosition touch;
    //Reads current touch position
    hidTouchRead(&touch);
    int tX = touch.px;
    int tY = touch.py;

    teedle.updatePlayback();

    //updates animation frames based on which response Teedle has (switches to next image in the image array)
    if(teedle.getState() == Teedle::AudioState::Playing)
    {
        teedleTalking.update();
    }
    if(teedle.getState() == Teedle::AudioState::Responding)
    {
        switch(randomNumber)
        {
        case 0:
            teedleYes.update();
            break;
        case 1:
            teedleNo.update();;
            break;
        case 2:
            teedleLaugh.update();
            break;
        case 3:
            teedleEugh.update();
            break;
        case 4:
            teedleGetout.update();
            break;
        case 5:
            if(playVineBoom)
            {
                teedleVineboom.update();
            }
            else
            {
                teedleEugh.update();
            }
            break;
        } 
    }

    if(kDown & KEY_TOUCH)
    {
        //Check if call icon is pressed
        if((tX >= 247 && tX < 310) && (tY >= 25 && tY < 88))
        {
            if(callingTeedle == false)
            {
                //activate cellphone call, play animation, and set phone icon to calling
                callingTeedle = true;
                teedleRepeat = false;
        }
            else
            {
                //deactiavte cellphone call and set phone icon to default
                callingTeedle = false;
                teedleRepeat = true;
            }   
        }

    }

        //Check if microphone icon is pressed
        if((tX >= 128 && tX < 191) && (tY >= 25 && tY < 88))
        {
            if(kDown & KEY_TOUCH && teedle.getState() == Teedle::AudioState::Idle)
            {
                teedle.startRecording();
                touchRecording = true;

            }
        }

        
        if(kHeld & KEY_TOUCH && teedle.getState() == Teedle::AudioState::Recording && touchRecording)
        {
            teedle.updateRecording(callingTeedle);
        }

            if(kUp & KEY_TOUCH && touchRecording)
        {
            teedle.stopRecording();
            touchRecording = false;
            if(!callingTeedle)
            {
              teedle.playAudio();  
            }
            else
            {
                randomNumber = rand() %6;
                teedleYes.resetAnimation();
                teedleNo.resetAnimation();
                teedleEugh.resetAnimation();
                teedleLaugh.resetAnimation();
                teedleGetout.resetAnimation();
                teedleVineboom.resetAnimation();
                teedleTalking.resetAnimation();
                teedle.respond(randomNumber);
            } 
        }


    //Checks for button inputs

    if(kDown & KEY_A)
    {
        if(teedle.getState() == Teedle::AudioState::Idle)
        {
        teedle.startRecording();
        }
    }

    if(kHeld & KEY_A)
    {
        if(teedle.getState() == Teedle::AudioState::Recording)
        {
        teedle.updateRecording(callingTeedle);
        }
    }

    if(kUp & KEY_A)
    {
        if(teedle.getState() == Teedle::AudioState::Recording)
        {
            teedle.stopRecording();
            if(!callingTeedle)
            {
                teedle.playAudio();
            }
            else
            {
              randomNumber = rand() %6;
              teedleYes.resetAnimation();
              teedleNo.resetAnimation();
              teedleEugh.resetAnimation();
              teedleLaugh.resetAnimation();
              teedleGetout.resetAnimation();
              teedleVineboom.resetAnimation();
              teedleTalking.resetAnimation();
              teedle.respond(randomNumber);  
            }
        }
    }

    
    
    
}

//Animates Teedle based on what the response is
void Game::getResponse()
{
    switch(randomNumber)
    {
        case 0:
            C2D_DrawImageAt(teedleYes.getCurrentFrame(), 157, 17, 0);
            break;
        case 1:
            C2D_DrawImageAt(teedleNo.getCurrentFrame(), 157, 17, 0);
            break;
        case 2:
            C2D_DrawImageAt(teedleLaugh.getCurrentFrame(), 157, 17, 0);
            break;
        case 3:
            C2D_DrawImageAt(teedleEugh.getCurrentFrame(), 157, 17, 0);
            break;
        case 4:
            C2D_DrawImageAt(teedleGetout.getCurrentFrame(), 157, 17, 0);
            break;
        case 5:
            if(playVineBoom)
            {
                C2D_DrawImageAt(teedleVineboom.getCurrentFrame(), 157, 17, 0);
            }
            else
            {
               C2D_DrawImageAt(teedleEugh.getCurrentFrame(), 157, 17, 0); 
            }
            break;
    }
}

bool Game::getCallState()
{
    return callingTeedle;
}


//Exits all systems before quitting the game
void Game::end()
{
    C2D_SpriteSheetFree(aniSpriteSheet);
    C2D_SpriteSheetFree(spriteSheet);
    C2D_Fini();
    C3D_Fini();
    gfxExit();
    teedle.cleanupAudio();
    romfsExit();
}

//Game loop that is used in main class
void Game::run()
{
    if(!initGame()) end();

    while(aptMainLoop() && running)
    {
       if(running)
       {
        update();
        render();
       }
       else break;
       

    }

    end();
}




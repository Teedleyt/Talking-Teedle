#pragma once
#include "Game.hpp"
#include <3ds.h>
#include <cstdio>
#include <citro2d.h>
#include <stdio.h>
#include <stdlib.h>

class Game
{
public:
    Game();

    void run();
    static bool playVineBoom;
    static int randomNumber;
    //int randomNumber;
    bool getCallState();

private:
   bool initGame();
   void update();
   void render();
   void end();
   bool loadImages();
   void getResponse();

   C3D_RenderTarget* topScreen = nullptr;
   C3D_RenderTarget* bottomScreen = nullptr;
   C2D_SpriteSheet spriteSheet = nullptr;
   C2D_SpriteSheet aniSpriteSheet = nullptr;
   C2D_Image backgroundTop{}; //{} gives it default values
   C2D_Image backgroundBottom{};
   C2D_Image phone{};
   C2D_Image phoneCall{};
   C2D_Image micOn{};
   C2D_Image micOff{};
   C2D_Image tIdle{};
   C2D_Image tListen{};

   //int randomNumber;
   
   
   bool teedleRepeat = true;
   bool running = true;
   bool touchRecording = false;
   bool callingTeedle = false;

   
   


};
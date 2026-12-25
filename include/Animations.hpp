#pragma once
#include <citro2d.h>
#include <3ds.h>

class Animations
{
    private:


    C2D_Image animationFrames[12] = {};
    int currentFrame = 0;
    int frameCounter = 0;
    int aFrames = 0;
    bool looping = true;


public:

Animations();

void resetAnimation();

void loadAnimation(C2D_SpriteSheet sheet, int startPos, int frames, bool loop);

C2D_Image getCurrentFrame();

void update();
};



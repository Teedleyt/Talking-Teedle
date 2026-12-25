#include "Animations.hpp"
#include "Teedle.hpp"
#include "Game.hpp"



//Constructor
Animations::Animations(){}

//Takes a spritesheet, position of first image to be animated in the sprite sheet and the total number of frames (images) to animate
//and puts them in an array. Max animation is 12 frames/images
void Animations::loadAnimation(C2D_SpriteSheet sheet, int startPos, int frames, bool loop)
{
    aFrames = frames;
    looping = loop;
    for(int i = 0; i < frames; i++)
    {
      animationFrames[i] = C2D_SpriteSheetGetImage(sheet, startPos);
      startPos++;  
    }
}

//Gets the current image 
C2D_Image Animations::getCurrentFrame()
{
    return animationFrames[currentFrame];
}

//Moves to the next image in the animation array
void Animations::update()
{
    frameCounter++;
    if(frameCounter == 5)
    {
        frameCounter= 0;
        if(currentFrame < aFrames -1)
        {
            currentFrame++;
        }
    }

    if(looping)
    {
        if(currentFrame == aFrames -1)
        {
        currentFrame = 0;
        }
    }
    
    



}

//Sets currentframe back to the first image in the array
void Animations::resetAnimation()
{
    currentFrame = 0;
}

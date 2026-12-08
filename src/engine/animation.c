#include "animation.h"

void InitAnimation(Anim_t* a, bool loop, int frameCount, float frameTime, OnAnimFinish_t onFinish, void* owner)
{
    a->loop         = loop;
    a->isFinished   = false;
    a->frame        = 0;
    a->timer        = 0.0f;
    a->frameCount   = frameCount;
    a->frameTime    = frameTime;
    a->onFinish     = onFinish;
    a->owner        = owner;
}

void UpdateAnimation(Anim_t* a)
{
    if (a->isFinished) 
        return;

    a->timer += GetFrameTime();
    
    if (a->timer >= a->frameTime)
    {
        a->timer = 0;
        ++a->frame;

        if (a->frame == a->frameCount)
        {
            if (a->loop) 
            {
                a->frame = 0;
                return;
            }

            a->frame = -1;      
            a->isFinished = true;
            if(a->onFinish != NULL)
                a->onFinish(a->owner);
        }
    }
}

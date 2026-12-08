#ifndef ANIMATION_H
#define ANIMATION_H

#include <stdbool.h>
#include "raylib.h"

typedef void (*OnAnimFinish_t)(void* owner);

typedef struct Anim{
    bool    loop;
    bool    isFinished;
    int     frame;
    float   timer;
    int     frameCount;
    float   frameTime;
    OnAnimFinish_t onFinish;   
    void*   owner;               
} Anim_t;

void InitAnimation(Anim_t* a, bool loop, int frameCount, float frameTime, OnAnimFinish_t onFinish, void* owner);
void UpdateAnimation(Anim_t* a);

#endif // ANIMATION_H
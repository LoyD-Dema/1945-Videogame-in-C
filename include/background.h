#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "spriteHandler.h"

extern Sprite_t waterSprites[];
extern Sprite_t islandsprites[];

void InitBackground();
void UpdateBackground();
void DrawBackground();
void PauseBackgroundScrolling();
void ResumeBackgroundScrolling();

#endif // BACKGROUND_H
#ifndef BOSS_H
#define BOSS_H

#include "raylib.h"

typedef void (*OnBossDie_t)(void);

extern float fireRateBoss;
extern float elapsedFireRateBoss;

extern float tiredTime;
extern float elapsedTiredTime;

extern OnBossDie_t OnBossDie;

void InitBoss();
void UpdateBoss();
void DrawBoss();
Vector2 GetShootingPos();

bool IsBossAlive();

#endif // BOSS_H
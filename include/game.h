#ifndef GAME_H
#define GAME_H

#include "my_collection.h"
#include "raylib.h"
#include <stdint.h>

typedef void (*UpdateFn_t)();
typedef struct Enemy Enemy_t;

// Variables
extern const int screenWidth;
extern const int screenHeight;

extern VectorList_t UpdateList;
extern VectorList_t DrawList;

void Init();
void Gameloop();

// GameManager
void OnEnemyDie(Enemy_t* e);
void OnPlayerDie();


float DirectionToAngle(Vector2 dir, float offset);
Vector2 GM_GetPlayerPos();
uint32_t GM_GetPlayerScore();
void GM_StopScrolling();
void GM_ResumeScrolling();

#endif // GAME_H
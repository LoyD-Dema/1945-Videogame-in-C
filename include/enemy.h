#ifndef ENEMY_H
#define ENEMY_H

#include <stdbool.h>
#include "raylib.h"
#include "spriteHandler.h"
#include "physic.h"

typedef struct Enemy{

    Vector2 position;
    Sprite_t sprite;
    BoxCollider_t enemyCollider;
    bool isActive;
    uint32_t score;
    Color color;
    bool isInvicible;

} Enemy_t;


void InitEnemy();
void UpdateEnemy();
void DrawEnemy();
void DrawEnemyCollider(Enemy_t* e);

#endif // ENEMY_H
#ifndef ENEMY_H
#define ENEMY_H

#include <stdbool.h>
#include "raylib.h"
#include "spriteHandler.h"

typedef struct Enemy{

    Vector2 position;
    Sprite_t sprite;
    Rectangle boxCollider;
    bool isActive;

} Enemy_t;


void InitEnemy();
void UpdateEnemy();
void DrawEnemy();
void DrawEnemyCollider(Enemy_t* e);

#endif // ENEMY_H
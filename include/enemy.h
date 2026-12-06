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
    uint32_t score;
    Color color;
    bool isInvicible;
    bool isInPosition;
    int enemyType;

} Enemy_t;

typedef enum PatternType {

    PATTERN_GRID,
    PATTERN_PYRAMID,
    PATTERN_MIRROR,

} PatternType_t;

typedef struct Pattern {
    float enemyW;
    int row;
    int col;
    Vector2 offset;
    PatternType_t type;
    float startY;
    int enemyType;

} Pattern_t;


void InitEnemy();
void UpdateEnemy();
void DrawEnemy();
void DrawEnemyCollider(Enemy_t* e);
void DestroyEnemy();

#endif // ENEMY_H
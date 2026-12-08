#ifndef ENEMY_H
#define ENEMY_H

#include <stdbool.h>
#include "raylib.h"
#include "spriteHandler.h"
#include "physic.h"
#include "animation.h"

typedef enum EnemyType{
    ENEMYTYPE_Active,
    ENEMYTYPE_Passive,
    ENEMYTYPE_Dead,
} EnemyType_t;


typedef enum ClassType{
    CLASSTYPE_Easy,
    CLASSTYPE_Normal,
    CLASSTYPE_Hard,
} ClassType_t;

typedef struct Enemy{

    bool isInvicible;
    bool isInPosition;

    float rotation;
    Vector2 position;
    Vector2 direction;
    BoxCollider_t enemyCollider;
    EnemyType_t enemyType;
    ClassType_t classType;
    uint32_t score;
    Sprite_t sprite;
    Color color;

    Anim_t planeAnim;
    Anim_t explosionAnim;

} Enemy_t;

typedef enum PatternType {

    PATTERN_GRID,
    PATTERN_PYRAMID,

} PatternType_t;

typedef struct Pattern {
    int row;
    int col;
    Vector2 enemySize;
    Vector2 enemyPivot;
    Vector2 offset;
    Vector2 startPos;
    PatternType_t type;
    ClassType_t classType;
    float lenght;

} Pattern_t;


void InitEnemy();
void UpdateEnemy();
void DrawEnemy();
void DrawEnemyCollider(Enemy_t* e);
void DestroyEnemy();

#endif // ENEMY_H
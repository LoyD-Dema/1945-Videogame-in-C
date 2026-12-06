#include "enemy.h"
#include <stddef.h>
#include "bullet.h"
#include "spriteHandler.h"
#include "game.h"
#include <stdlib.h>
#include <math.h>


#define CREATE_PATTER(EW, R, C, O, TYPE, SY, ET) (Pattern_t){(EW), (R), (C), O, (TYPE), SY, (ET)};


/* Un tot numero di nemici deve spawnare in riga fuori dallo schermo
 * Scendo piano e appena superano lo 0(y) iniziano a sparare (Bullets from pool)
 * Quando muoino devono segnalare la morte al player e ritornare nella pool
 * Finche non muoino tutte i nemici non ne possono spawnare altri
 * POSSIBILE IMPLEMENTAZIONE: 
 * finche' non muino tutti, solo i nemici volanti (entrano, sparano ed escono) possono spawnare
*/


static Sprite_t __sprites[3][3];

// Patterns
static Pattern_t stayPatterns[3];
static Pattern_t flyAwayPatterns[3];

// Collections
static Queue_t __eQueue;
static Queue_t __bQueue; 
static VectorList_t __activeEnemies;
static VectorList_t __activeBullets;

// Enemy params
static int __numOfDoneWithMovement;
static float __speed;
static float __spawnRate;
static float __elapsedSpawRate;
static float __fireRate;
static float __elapsedfireRate;

// Bullets
static float __baseBulletDamage;
static float __baseBulleSpeed;

// Enemies Group
static bool __areEnemiesSpawned;
static int __enemiesAlive;
static float __yPosToReach;

static bool __CompareTwoEnemy(const void* e1, const void* e2)
{
    Enemy_t* a = (Enemy_t*)e1;
    Enemy_t* b = (Enemy_t*)e2;
    return a == b;
}

static void __OnCollision(BoxCollider_t* self, BoxCollider_t* other)
{

    // Enemy hitted

    Enemy_t* e = (Enemy_t*)self->owner;
    if(e->isInvicible)
        return;

    OnEnemyDie(e);
    RemoveCollider(self);
    myCol_RemoveItemFromVectorList(&__activeEnemies, e, __CompareTwoEnemy);
    myCol_Enqueue(&__eQueue, &e);

    --__numOfDoneWithMovement;

    if(--__enemiesAlive == 0)
    { 
        __areEnemiesSpawned = false;
    }
}
static void __OnCollisionBullets(BoxCollider_t* self, BoxCollider_t* other)
{
    myCol_RemoveItemFromVectorList(&__activeBullets, self->owner, CompareTwoBullets);
    ReturnBullet(&__bQueue, self->owner);
}

static Sprite_t __getCurrentSprite(int enemyType)
{
    switch(GetFrameCounter() % (sizeof(__sprites[0]) / sizeof(__sprites[0][0])))
    {
        default:
        case 0:
            return __sprites[enemyType][0];
        case 1:
            return __sprites[enemyType][1];
        case 2:
            return __sprites[enemyType][2];
    }
}


static void __CreateEnemy(Enemy_t** outE)
{
    Enemy_t* e = (Enemy_t*)malloc(sizeof(Enemy_t));          // Non tanto cache friendly
    e->position = (Vector2){-100, 0};
    e->sprite = __getCurrentSprite(0);
    e->score = 10;
    e->isInvicible = true;
    e->isInPosition = false;

    // Collider
    e->enemyCollider.offset = e->sprite.pivot;
    e->enemyCollider.collider = (Rectangle){0, 0, e->sprite.width * GetScale().x, e->sprite.height * GetScale().y};
    SET_COLLIDER_POS(e->enemyCollider, e->position);
    e->enemyCollider.layer = LAYER_Enemy;
    e->enemyCollider.mask = LAYER_PlayerBullet;
    e->enemyCollider.owner = e;
    e->enemyCollider.onHit = __OnCollision;

    *outE = e;
}


static void __CreateEnemies(Queue_t* q)
{
    myCol_CreateQueue(sizeof(Enemy_t*), q);
    
    for(int i = 0; i < myCol_QueueCapacity(q); ++i)
    {
        Enemy_t* e;
        __CreateEnemy(&e);
        myCol_Enqueue(q, &e);
    }
}

static void __SpawnGridPattern(Pattern_t* p, float offsetX, int* outNumEnemiesSpawned)
{
    for(int y = 0; y < p->row; ++y) 
    {
        float yOffset = p->startY + p->offset.y * y;

        for(int x = 0; x < p->col; ++x)
        {   
            float xOffset = offsetX + (p->enemyW + p->offset.x) * x;

            Enemy_t* e = NULL;
            if(!myCol_Dequeue(&__eQueue, &e))
            {
                __CreateEnemy(&e);
            }

            e->isInvicible = true;
            e->isInPosition = false;
            e->enemyType = p->enemyType;
            int s = 0;
            if(e->enemyType == 0) s = 50;
            if(e->enemyType == 1) s = 100;
            if(e->enemyType == 2) s = 150;
            e->score = s;
            e->position = (Vector2){xOffset, yOffset};
            SET_COLLIDER_POS(e->enemyCollider, e->position)
            myCol_AddToVectorList(&__activeEnemies, &e);
            AddCollider(&e->enemyCollider);

            ++*(outNumEnemiesSpawned);
        }
    }
}

static void __SpawnPyramidPattern(Pattern_t* p, float offsetX, int* outNumEnemiesSpawned)
{
    float step = p->enemyW + p->offset.x;
    for(int y = 0; y < p->row; ++y) 
    {
        float yOffset = p->startY + p->offset.y * y;
        float rowStartX = offsetX + y * step * 0.5f;
        float rowCount = p->col - y;

        for(int x = 0; x < rowCount; ++x)
        {   
            float xOffset = rowStartX + step * x;

            Enemy_t* e = NULL;
            if(!myCol_Dequeue(&__eQueue, &e))
            {
                __CreateEnemy(&e);
            }

            e->isInvicible = true;
            e->isInPosition = false;

             e->enemyType = p->enemyType;
            int s = 0;
            if(e->enemyType == 0) s = 50;
            if(e->enemyType == 1) s = 100;
            if(e->enemyType == 2) s = 150;
            e->score = s;

            e->position = (Vector2){xOffset, yOffset};
            SET_COLLIDER_POS(e->enemyCollider, e->position)
            myCol_AddToVectorList(&__activeEnemies, &e);
            AddCollider(&e->enemyCollider);

            ++*(outNumEnemiesSpawned);
        }
    }
}



static void __Spawn(int* numEnemiesSpawned)
{
    // Get random number of Patterns to spawn
    SetRandomSeed(GetTime() * GetFrameCounter());
    int numOfPatternToSpawn = GetRandomValue(1, 2);  // 4

    VectorList_t patterns;
    myCol_CreateVectorList(sizeof(Pattern_t*), &patterns);

    float totLenght = 0;
    for(int i = 0; i < numOfPatternToSpawn; ++i)
    {
        // Get a random Patter from the stayPatterns array
        int count = (sizeof(stayPatterns) / sizeof(stayPatterns[0]));
        SetRandomSeed(GetTime());
        int patternI = GetRandomValue(0, 1); // count - 1
        Pattern_t* p = &(stayPatterns[patternI]);

        myCol_AddToVectorList(&patterns, &p);

        float l = p->col * p->enemyW + (p->col - 1) * p->offset.x;
        totLenght += l;

        // To many enemy on screen just cut it down to one pattern
        if(totLenght >= screenWidth)
        {
            // Clear list
            // Add this pattern
            totLenght = l;
            break;
        }
    }

    float emptySpace = screenWidth - totLenght;
    float offsetX = emptySpace / (numOfPatternToSpawn + 1);
    float currentX = offsetX;

    for (int i = 0; i < numOfPatternToSpawn; ++i)
    {
        Pattern_t* p = NULL;
        if (!myCol_GetItemFromVectorList(&patterns, i, &p) || p == NULL)
            continue;

        switch (p->type)
        {
        case PATTERN_GRID:
            __SpawnGridPattern(p, currentX, numEnemiesSpawned);
            break;
        case PATTERN_PYRAMID:
            __SpawnPyramidPattern(p, currentX , numEnemiesSpawned);
            break;
        default:
            break;
        }

        float l = p->col * p->enemyW + (p->col - 1) * p->offset.x;
        currentX += l + offsetX;
    }
}

void InitEnemy()
{


    // sprites

    // Ship_0
    __sprites[0][0] = (Sprite_t){103, 466, 32, 32, CENTERED_PIVOT};
    __sprites[0][1] = (Sprite_t){136, 466, 32, 32, CENTERED_PIVOT};
    __sprites[0][2] = (Sprite_t){169, 466, 32, 32, CENTERED_PIVOT};

    // Ship_1
    __sprites[1][0] = (Sprite_t){202, 466, 32, 32, CENTERED_PIVOT};
    __sprites[1][1] = (Sprite_t){235, 466, 32, 32, CENTERED_PIVOT};
    __sprites[1][2] = (Sprite_t){268, 466, 32, 32, CENTERED_PIVOT};

    // Ship_2
    __sprites[2][0] = (Sprite_t){301, 466, 32, 32, CENTERED_PIVOT};
    __sprites[2][1] = (Sprite_t){334, 466, 32, 32, CENTERED_PIVOT};
    __sprites[2][2] = (Sprite_t){367, 466, 32, 32, CENTERED_PIVOT};



    __spawnRate = 1.5f;
    __elapsedSpawRate = __spawnRate;
    __areEnemiesSpawned = false;
    __fireRate = 0.8f;
    __elapsedfireRate = 0;
    __speed = 100;

    __baseBulletDamage = 15;
    __baseBulleSpeed = 250;

    __yPosToReach = 100;
    
    CreateBullets(&__bQueue, Enemy, __baseBulletDamage, __baseBulleSpeed, __OnCollisionBullets);
    __CreateEnemies(&__eQueue);
    myCol_CreateVectorList(sizeof(Enemy_t*), &__activeEnemies);
    myCol_CreateVectorList(sizeof(Bullet_t*), &__activeBullets);

    UpdateFn_t updateFn = UpdateEnemy;
    myCol_AddToVectorList(&UpdateList, &updateFn);

    UpdateFn_t drawFn = DrawEnemy;
    myCol_AddToVectorList(&DrawList, &drawFn);


    // patterns
    stayPatterns[0] = CREATE_PATTER(32, 2, 5, ((Vector2){100, 70}), PATTERN_GRID, -100, 0)
    stayPatterns[1] = CREATE_PATTER(32, 2, 3, ((Vector2){100, 50}), PATTERN_PYRAMID, -100, 1)
    stayPatterns[2] = CREATE_PATTER(32, 1, 2, ((Vector2){100, 0}), PATTERN_MIRROR, -100, 2)        // NotImplemented

    // Not Implemented
    flyAwayPatterns[0] = CREATE_PATTER(32, 1, 1, ((Vector2){0, 0}), PATTERN_GRID, 300, 1)      
    flyAwayPatterns[1] = CREATE_PATTER(32, 1, 1, ((Vector2){0, 0}), PATTERN_GRID, 300, 1)
    flyAwayPatterns[2] = CREATE_PATTER(32, 2, 2, ((Vector2){300, 15}), PATTERN_MIRROR, 300, 2)
}

void UpdateEnemy()
{
    if(__areEnemiesSpawned)
    {
        if(__numOfDoneWithMovement == __enemiesAlive)
        {
            __elapsedfireRate -= GetFrameTime();

            // Shoot
            if(__elapsedfireRate <= 0)
            {
                __elapsedfireRate = __fireRate;
                for(int i = 0; i < myCol_VectorListCount(&__activeEnemies); ++i)
                {
                    Enemy_t* e;
                    myCol_GetItemFromVectorList(&__activeEnemies, i, &e);

                    if(e->isInPosition)
                    {
                        e->color = WHITE;
                        e->isInvicible = false;
                    }

                    Bullet_t* b;
                    if(!GetBullet(&__bQueue, &b))
                    {
                        CreateBullet(&b, Enemy, __baseBulletDamage, __baseBulleSpeed, __OnCollisionBullets);
                        AddCollider(&b->bulletCollider);
                    } 
                    if(b != NULL)
                    {
                        b->position.x = e->position.x;
                        b->position.y = e->position.y + 20;
                        SET_COLLIDER_POS(b->bulletCollider, b->position)
                        b->direction = (Vector2){0, 1};

                        myCol_AddToVectorList(&__activeBullets, &b);
                    }
                }
            }
        }
        else
        {
            // Move
            for(int i = 0; i < myCol_VectorListCount(&__activeEnemies); ++i)
            {
                Enemy_t* e;
                myCol_GetItemFromVectorList(&__activeEnemies, i, &e);
                e->position.y += __speed * GetFrameTime();
                SET_COLLIDER_POS(e->enemyCollider, e->position)

                float a = sinf(GetTime() * 1000 * GetFrameTime()) * 80 + 125;
                e->color = (Color){ 255, 255, 255, (uint8_t)a};

                if(!e->isInPosition && e->position.y > __yPosToReach)
                {
                    ++__numOfDoneWithMovement;
                    e->isInPosition = true;
                }
            }
        }
    }
    else
    {
        
        // Spawn

        __elapsedfireRate = 0;
        int numEnemiesSpawned = 0;
        __Spawn(&numEnemiesSpawned);

        __areEnemiesSpawned = true;
        __enemiesAlive = numEnemiesSpawned;
        __numOfDoneWithMovement = 0;
    }   

    UpdateBullets(&__activeBullets, &__bQueue);
}

void DrawEnemy()
{
    for(int i = 0; i < myCol_VectorListCount(&__activeEnemies); ++i)
    {
        Enemy_t* e;
        myCol_GetItemFromVectorList(&__activeEnemies, i, &e);
        DrawSprite(__getCurrentSprite(e->enemyType), e->position, 0, e->color);
        DrawEnemyCollider(e);
    } 

    DrawBullets(&__activeBullets);
}

void DrawEnemyCollider(Enemy_t* e)
{
        DrawRectangleLines( e->enemyCollider.collider.x,
                            e->enemyCollider.collider.y,
                            e->enemyCollider.collider.width,
                            e->enemyCollider.collider.height,
                            GREEN);
}

void DestroyEnemy()
{
    myCol_DestroyVectorList(&__activeEnemies);
    myCol_DestroyVectorList(&__activeBullets);
    DestroyBullets(&__bQueue);

    Enemy_t* e;
    while(myCol_Dequeue(&__eQueue, &e))
    {
        free(e);
    }

    myCol_DestroyQueue(&__eQueue);
}
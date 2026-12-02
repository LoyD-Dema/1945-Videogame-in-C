#include "enemy.h"
#include "stddef.h"
#include "bullet.h"
#include "spriteHandler.h"
#include "game.h"
#include "stdlib.h"


/* Un tot numero di nemici deve spawnare in riga fuori dallo schermo
 * Scendo piano e appena superano lo 0(y) iniziano a sparare (Bullets from pool)
 * Quando muoino devono segnalare la morte al player e ritornare nella pool
 * Finche non muoino tutte i nemici non ne possono spawnare altri
 * POSSIBILE IMPLEMENTAZIONE: 
 * finche' non muino tutti, solo i nemici volanti (entrano, sparano ed escono) possono spawnare
*/

// Collections
static Queue_t __eQueue;
static Queue_t __bQueue; 
static VectorList_t __activeEnemies;
static VectorList_t __activeBullets;

// Enemy params
static float __yPos;
static float __speed;
static float __spawnRate;
static float __elapsedSpawRate;
static float __fireRate;
static float __elapsedfireRate;

// Bullets
static float __baseBulletDamage;
static float __baseBulleSpeed;

// Enemies Group
static int __numEnemiesGroup;
static bool __areEnemiesSpawn;


static void __OnCollisionBullets(BoxCollider_t* self, BoxCollider_t* other)
{
    RemoveCollider(self);
    ReturnBullet(&__bQueue, self->owner);
}


static void __CreateEnemy(Enemy_t** outE)
{
    Enemy_t* e = (Enemy_t*)malloc(sizeof(Enemy_t));          // Non tanto cache friendly
    e->position = (Vector2){-100, 0};
    e->sprite = (Sprite_t){4, 37, 32, 32, CENTERED_PIVOT(32, 32)};
    e->enemyCollider.collider = (Rectangle){e->position.x, 
                                e->position.y,
                                e->sprite.width * GetScale().x,
                                e->sprite.height * GetScale().y};
    e->isActive = false;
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




void InitEnemy()
{
    __spawnRate = 1.5f;
    __elapsedSpawRate = __spawnRate;
    __areEnemiesSpawn = false;
    __fireRate = 0.8f;
    __elapsedfireRate = __fireRate;
    __yPos = -100;
    __speed = 100;


    __baseBulletDamage = 2;
    __baseBulleSpeed = 150;



    __numEnemiesGroup = 5;
    
    CreateBullets(&__bQueue, Enemy, __baseBulletDamage, __baseBulleSpeed, __OnCollisionBullets);
    __CreateEnemies(&__eQueue);
    myCol_CreateVectorList(sizeof(Enemy_t*), &__activeEnemies);
    myCol_CreateVectorList(sizeof(Bullet_t*), &__activeBullets);

    UpdateFn_t updateFn = UpdateEnemy;
    myCol_AddToVectorList(&UpdateList, &updateFn);

    UpdateFn_t drawFn = DrawEnemy;
    myCol_AddToVectorList(&DrawList, &drawFn);
}

void UpdateEnemy()
{
    if(__areEnemiesSpawn)
    {
        if(__yPos > 100)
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
                    Bullet_t* b;
                    if(!GetBullet(&__bQueue, &b))
                    {
                        CreateBullet(&b, Enemy, __baseBulletDamage, __baseBulleSpeed, __OnCollisionBullets);
                        b->isActive = true;
                    } 
                    if(b != NULL)
                    {
                        b->position.x = e->position.x;
                        b->position.y = e->position.y + 20;
                        b->bulletCollider.collider.x = b->position.x;
                        b->bulletCollider.collider.y = b->position.y;
                        b->direction = (Vector2){0, 1};

                        myCol_AddToVectorList(&__activeBullets, &b);
                    }
                }
            }
        }
        else
        {
            // Move
            __yPos += __speed * GetFrameTime();
            for(int i = 0; i < myCol_VectorListCount(&__activeEnemies); ++i)
            {
                Enemy_t* e;
                myCol_GetItemFromVectorList(&__activeEnemies, i, &e);
                e->position.y = __yPos;
                e->enemyCollider.collider.y = e->position.y;
            }
        }
    }
    else
    {

        //float startXPos = screenWidth * 0.5f - 32 * GetScale().x *

        // Spawn
        for (int i = 0; i < __numEnemiesGroup; ++i)
        {
            Enemy_t* e;
            if(!myCol_Dequeue(&__eQueue, &e))
            {
                TraceLog(LOG_ERROR, "%s: No enemy do take", __FUNCTION__, __FILE__, __LINE__);
                exit(-1);
            }

            e->isActive = true;
            e->position = (Vector2){200 + i * 100, __yPos};
            e->enemyCollider.collider.x = e->position.x;
            e->enemyCollider.collider.y = e->position.y;
            myCol_AddToVectorList(&__activeEnemies, &e);
            
        }

        __areEnemiesSpawn = true;
    }

    UpdateBullets(&__activeBullets, &__bQueue);
}

void DrawEnemy()
{
    for(int i = 0; i < myCol_VectorListCount(&__activeEnemies); ++i)
    {
        Enemy_t* e;
        myCol_GetItemFromVectorList(&__activeEnemies, i, &e);
        if(!e->isActive)
            continue;

        DrawSprite(e->sprite, e->position, 0, WHITE);
        DrawEnemyCollider(e);
    } 

    DrawBullets(&__activeBullets);
}

void DrawEnemyCollider(Enemy_t* e)
{
        float x = e->enemyCollider.collider.x - e->enemyCollider.collider.width *  0.5f;
        float y = e->enemyCollider.collider.y - e->enemyCollider.collider.height * 0.5f;

        DrawRectangleLines(x,
                           y,
                            e->enemyCollider.collider.width,
                            e->enemyCollider.collider.height,
                            GREEN);
}

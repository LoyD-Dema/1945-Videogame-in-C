#include "enemy.h"
#include <stddef.h>
#include "bullet.h"
#include "spriteHandler.h"
#include "game.h"
#include <stdlib.h>
#include <math.h>
#include "audio.h"
#include "raymath.h"
#include "boss.h"


static Sprite_t __sprites[3][3];
static Sprite_t __explosionSprites[7];

// Patterns
static Pattern_t patterns[4];

// Collections
static Queue_t __eQueue;
static Queue_t __bQueue; 
static VectorList_t __activeEnemies;
static VectorList_t __activeBullets;

// Enemy params
static float __speed;
static float __fireRate;
static float __elapsedfireRate;
static Sound __deathSound;
// Passive 
static float __spawnRate;
static float __elapsedSpawRate;

// Bullets
static float __baseBulletDamage;
static float __baseBulleSpeed;

// Enemies Group Pattern
static int __enemiesReady;
static int __enemiesAlive;
static float __yTreshold;

// Boss
bool __canBossSpawn;
bool __isBossSpawning;
int __minScore;
int __bulletsShot;

#pragma region Private Functions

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

    OnEnemyDie(e->score);
    RemoveCollider(self);
    e->direction = Vector2Zero();
    e->planeAnim.isFinished = true;
    PlaySound(__deathSound);
    
    if(e->enemyType == ENEMYTYPE_Active)
    {
        --__enemiesReady;
        --__enemiesAlive;
    }

    if(__enemiesAlive == 0 && GetPlayerScore() > __minScore)
    {
        __canBossSpawn = true;
        TraceLog(LOG_INFO, "SPAWNING BOSS");
    }
    e->enemyType = ENEMYTYPE_Dead;
}
static void __OnCollisionBullets(BoxCollider_t* self, BoxCollider_t* other)
{
    myCol_RemoveItemFromVectorList(&__activeBullets, self->owner, CompareTwoBullets);
    ReturnBullet(&__bQueue, self->owner);
}

static void __GetRandomPatterns(VectorList_t* outPatterns, float* outGroupLenght)
{
    // Get random number of Patterns to spawn
    int numOfPatternToSpawn = GetRandomValue(1, 2);
    float totLenght = 0;

    for(int i = 0; i < numOfPatternToSpawn; ++i)
    {
        // Get a random Patter from the patterns array
        int count = (sizeof(patterns) / sizeof(patterns[0]));
        int patternI = GetRandomValue(0, count - 1);
        Pattern_t* p = &(patterns[patternI]);
        
        float l = p->col * p->enemySize.x + (p->col - 1) * (p->offset.x);
        p->lenght = l;
        totLenght += l;
        
        // To many enemy on screen just cut it down to one pattern
        if(totLenght >= screenWidth)
        {
            if(i == 0)
            {
                TraceLog(LOG_ERROR, "%s: Pattern to big, lenght: %f", __FUNCTION__, l);
                exit(-1);
            }

            break;
        }
        myCol_AddToVectorList(outPatterns, p);
    }

    *outGroupLenght = totLenght;
}

static Sprite_t __GetCurrentSprite(Enemy_t* e)
{
    if(e->enemyType == ENEMYTYPE_Dead)
    {
        return __explosionSprites[e->explosionAnim.frame];
    }
    else
    {
        return __sprites[e->classType][e->planeAnim.frame];
    }
}

static void __Die(void* owner)
{
    Enemy_t* e = (Enemy_t*)owner;

    myCol_RemoveItemFromVectorList(&__activeEnemies, e, __CompareTwoEnemy);
    myCol_Enqueue(&__eQueue, &e);

    
}

static void __CreateEnemy(Enemy_t** outE)
{
    Enemy_t* e = (Enemy_t*)malloc(sizeof(Enemy_t));          // Non tanto cache friendly


    // Animations
    InitAnimation(  &e->planeAnim, 
                    true, 
                    (sizeof(__sprites[0]) / sizeof(__sprites[0][0])),  
                    0.2f,
                    NULL, 
                    e);
    InitAnimation(  &e->explosionAnim, 
                    false, 
                    (sizeof(__explosionSprites) / sizeof(__explosionSprites[0])),  
                    0.05f,
                    __Die, 
                    e);

    e->isInvicible = false;
    e->isInPosition = false;

    e->position = (Vector2){-100, -100};
    e->direction = (Vector2){0, 0};
    e->enemyType = ENEMYTYPE_Active;
    e->classType = CLASSTYPE_Easy;
    e->score = 0;
    e->sprite = __GetCurrentSprite(e);
    e->color = WHITE;

    e->rotation = DirectionToAngle(e->direction, 90);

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

// Spawning and Movement

void __MoveEnemy(Enemy_t* e)
{
    e->position.x += e->direction.x * __speed * GetFrameTime();
    e->position.y += e->direction.y * __speed * GetFrameTime();
    SET_COLLIDER_POS(e->enemyCollider, e->position)
}

void __SetInvicibleColor(Enemy_t* e)
{
    float a = sinf(GetTime() * 1000 * GetFrameTime()) * 80 + 125;
    e->color = (Color){ 255, 255, 255, (uint8_t)a};
}

static void __Shoot(Enemy_t* e)
{
    // Pooling
    Bullet_t* b = NULL;
    if(!GetBullet(&__bQueue, &b))
    {
        CreateBullet(&b, BULLET_TYPE_Enemy, __baseBulletDamage, __baseBulleSpeed, __OnCollisionBullets);
        AddCollider(&b->bulletCollider);
    }
    
    if(b != NULL)
    {
        Vector2 startPos = e->position;
        startPos.x += e->direction.x * 50;
        startPos.y += e->direction.y * 50;
        b->position = startPos;
        SET_COLLIDER_POS(b->bulletCollider, b->position)
        b->direction = e->direction;
        myCol_AddToVectorList(&__activeBullets, &b);

        // TODO - PlaySound
    }
}

static uint32_t __GetScore(ClassType_t t)
{
    switch (t)
    {
    case CLASSTYPE_Easy:
        return 50;
    case CLASSTYPE_Normal:
        return 100;
    case CLASSTYPE_Hard:
        return 150;        
    default:
        return 0;
    }
}

static void __SpawnEnemy(Vector2 position, Vector2 dir, ClassType_t classType, EnemyType_t enemyType)
{
    // Get an Enemy
    Enemy_t* e = NULL;
    if(!myCol_Dequeue(&__eQueue, &e))
    {
        __CreateEnemy(&e);
    }

    e->isInvicible = true;
    e->isInPosition = false;
    
    e->enemyType = enemyType;
    e->classType = classType;
    e->score = __GetScore(classType);
    
    e->position = position;        
    SET_COLLIDER_POS(e->enemyCollider, e->position);
    e->direction = dir;
    e->rotation = DirectionToAngle(e->direction, 90);
    e->color = WHITE;
    e->planeAnim.isFinished = false;
    e->explosionAnim.isFinished = false;

    myCol_AddToVectorList(&__activeEnemies, &e);
    AddCollider(&e->enemyCollider);
}

static Vector2 __GetPatternStep(const Pattern_t* p)
{
    Vector2 s = GetScale();
    return (Vector2){ (p->enemySize.x + p->offset.x) * s.x,
                      (p->enemySize.y + p->offset.y) * s.y };
}

static void __SpawnWithGridPattern(const Pattern_t* p)
{
    const Vector2 step  = __GetPatternStep(p);
    const Vector2 pivot = { p->enemySize.x * p->enemyPivot.x * GetScale().x,
                            p->enemySize.y * p->enemyPivot.y * GetScale().y };

    for (int y = 0; y < p->row; ++y)
        for (int x = 0; x < p->col; ++x)
        {
            Vector2 pos = { p->startPos.x + step.x * x + pivot.x,
                            p->startPos.y + step.y * y + pivot.y };
            __SpawnEnemy(pos, (Vector2){0, 1}, p->classType, ENEMYTYPE_Active);
            __enemiesAlive++;
        }
}

static void __SpawnWithPyramidPattern(const Pattern_t* p)
{
    const Vector2 step  = __GetPatternStep(p);
    const Vector2 pivot = { p->enemySize.x * p->enemyPivot.x * GetScale().x,
                            p->enemySize.y * p->enemyPivot.y * GetScale().y };

    for (int y = 0; y < p->row; ++y)
    {
        int cols = p->col - y;
        float rowShift = y * step.x * 0.5f;

        for (int x = 0; x < cols; ++x)
        {
            Vector2 pos = { p->startPos.x + rowShift + step.x * x + pivot.x,
                            p->startPos.y + step.y * y + pivot.y };
            __SpawnEnemy(pos, (Vector2){0, 1}, p->classType, ENEMYTYPE_Active);
            __enemiesAlive++;
        }
    }
}

static void __SpawnPattern(const Pattern_t* p)
{
    switch (p->type)
    {
        case PATTERN_GRID:
            __SpawnWithGridPattern(p);
            break;
        case PATTERN_PYRAMID:
            __SpawnWithPyramidPattern(p);
            break;
        default:
            break;
    }
}

static void __BossDead()
{
    GM_ResumeScrolling();
    __isBossSpawning = false;
}

#pragma endregion // Private Functions

void InitEnemy()
{
    int size = 32;

    // sprites
    // Ship_0
    __sprites[0][0] = (Sprite_t){103, 466, size, size, CENTERED_PIVOT};
    __sprites[0][1] = (Sprite_t){136, 466, size, size, CENTERED_PIVOT};
    __sprites[0][2] = (Sprite_t){169, 466, size, size, CENTERED_PIVOT};
    
    // Ship_1
    __sprites[1][0] = (Sprite_t){202, 466, size, size, CENTERED_PIVOT};
    __sprites[1][1] = (Sprite_t){235, 466, size, size, CENTERED_PIVOT};
    __sprites[1][2] = (Sprite_t){268, 466, size, size, CENTERED_PIVOT};
    
    // Ship_2
    __sprites[2][0] = (Sprite_t){301, 466, size, size, CENTERED_PIVOT};
    __sprites[2][1] = (Sprite_t){334, 466, size, size, CENTERED_PIVOT};
    __sprites[2][2] = (Sprite_t){367, 466, size, size, CENTERED_PIVOT};

    __explosionSprites[0] = (Sprite_t){70, 169, 32, 32, CENTERED_PIVOT};
    __explosionSprites[1] = (Sprite_t){103, 169, 32, 32, CENTERED_PIVOT};
    __explosionSprites[2] = (Sprite_t){136, 169, 32, 32, CENTERED_PIVOT};
    __explosionSprites[3] = (Sprite_t){169, 169, 32, 32, CENTERED_PIVOT};
    __explosionSprites[4] = (Sprite_t){202, 169, 32, 32, CENTERED_PIVOT};
    __explosionSprites[5] = (Sprite_t){235, 169, 32, 32, CENTERED_PIVOT};
    __explosionSprites[6] = (Sprite_t){235, 169, 32, 32, CENTERED_PIVOT};

    // Params
    __speed = 200;
    __fireRate = 0.8f;
    __elapsedfireRate = 0;
    __deathSound = LoadAudioSound("snd_explosion1");

    __spawnRate = 2.5f;
    __elapsedSpawRate = __spawnRate;

    // Bullets params
    __baseBulletDamage = 15;
    __baseBulleSpeed = 350;
    
    __enemiesReady = 0;
    __enemiesAlive = 0;
    __yTreshold = 100;

    CreateBullets(&__bQueue, BULLET_TYPE_Enemy, __baseBulletDamage, __baseBulleSpeed, __OnCollisionBullets);
    __CreateEnemies(&__eQueue);
    myCol_CreateVectorList(sizeof(Enemy_t*), &__activeEnemies);
    myCol_CreateVectorList(sizeof(Bullet_t*), &__activeBullets);

    UpdateFn_t updateFn = UpdateEnemy;
    myCol_AddToVectorList(&UpdateList, &updateFn);

    UpdateFn_t drawFn = DrawEnemy;
    myCol_AddToVectorList(&DrawList, &drawFn);


    // patterns
    patterns[0] = (Pattern_t){  2,
                                3,
                                (Vector2){size, size},
                                CENTERED_PIVOT,
                                (Vector2){20, 20},
                                (Vector2){-100, -100},
                                PATTERN_GRID,
                                CLASSTYPE_Easy,
                                0 };
                                
    patterns[1] = (Pattern_t){  3,
                                3,
                                (Vector2){size, size},
                                CENTERED_PIVOT,
                                (Vector2){20, 10},
                                (Vector2){-100, -100},
                                PATTERN_PYRAMID,
                                CLASSTYPE_Normal,
                                0 };      

    patterns[2] = (Pattern_t){  2,
                                3,
                                (Vector2){size, size},
                                CENTERED_PIVOT,
                                (Vector2){30, 8},
                                (Vector2){-100, -100},
                                PATTERN_PYRAMID,
                                CLASSTYPE_Hard,
                                0 };        
                                
    patterns[3] = (Pattern_t){  1,
                                3,
                                (Vector2){size, size},
                                CENTERED_PIVOT,
                                (Vector2){50, 0},
                                (Vector2){-100, -100},
                                PATTERN_GRID,
                                CLASSTYPE_Normal,
                                0 }; 

    // Boss
    __canBossSpawn = false;
    __isBossSpawning = false;
    __minScore = 1450;

    InitBoss(__BossDead);
}

void UpdateEnemy()
{
    if(IsBossAlive())
    {
        UpdateBoss();

        if(__bulletsShot == 45)
        {
            elapsedTiredTime -= GetFrameTime();
            if(elapsedTiredTime <= 0)
            {
                elapsedTiredTime = tiredTime;
                __bulletsShot = 0;
            }
        }
        else
        {
            elapsedFireRateBoss -= GetFrameTime();
            if(elapsedFireRateBoss <= 0)
            {
                // Shoot
                Bullet_t* b;
                if(!GetBullet(&__bQueue, &b))
                {
                    CreateBullet(&b, BULLET_TYPE_Enemy, 10, 350, __OnCollisionBullets);
                    AddCollider(&b->bulletCollider);
                }

                b->position = GetShootingPos();
                Vector2 enemeyToPlayer = Vector2Subtract(GM_GetPlayerPos(), GetShootingPos());
                SET_COLLIDER_POS(b->bulletCollider, b->position);
                b->direction = Vector2Normalize(enemeyToPlayer);

                myCol_AddToVectorList(&__activeBullets, &b);
                elapsedFireRateBoss = fireRateBoss;

                ++__bulletsShot;
            }
        }
    }
    else if(__isBossSpawning)
    {
        UpdateBoss();
    }
    else
    {
        __elapsedfireRate -= GetFrameTime();

        for(int i = 0; i < myCol_VectorListCount(&__activeEnemies); ++i)
        {

            Enemy_t* e = NULL;
            if(!myCol_GetItemFromVectorList(&__activeEnemies, i, &e))
            {   
                TraceLog(LOG_ERROR, "%s: Trying to get an Enemy that isn't in the list", __FUNCTION__);
                exit(-1);
            }

            // Update Animations
            if(!e->planeAnim.isFinished)
            {
                UpdateAnimation(&e->planeAnim);
            }
            else
            {
                UpdateAnimation(&e->explosionAnim);
            }

            if(e->enemyType == ENEMYTYPE_Active)
            {
                
                if(__enemiesReady < __enemiesAlive)
                {
                    // Move
                    __MoveEnemy(e);
                    __SetInvicibleColor(e);

                    if(!e->isInPosition && e->position.y > __yTreshold)
                    {
                        ++__enemiesReady;
                        e->isInPosition = true;
                    }
                }
                else
                {
                    if(e->isInPosition)
                    {
                        e->isInvicible = false;
                        e->color = WHITE;
                        e->isInPosition = false;
                    }

                    // Shoot
                    if(__elapsedfireRate <= 0)
                    {
                        __Shoot(e);
                    }
                }
            }
            else if(e->enemyType == ENEMYTYPE_Passive)
            {
                __MoveEnemy(e);

                if(!e->isInPosition)
                {
                    __SetInvicibleColor(e);

                    if( (e->position.x > 0 || e->position.x < GetScreenWidth()) && 
                        (e->position.y > 0 || e->position.y < GetScreenHeight()))
                        {
                            e->isInPosition = true;
                            e->isInvicible = false;
                            e->color = WHITE;   
                        }
                }
                else
                {

                    // Shoot
                    if(__elapsedfireRate <= 0)
                    {
                        __Shoot(e);
                    }
                }
            }
            else if(e->enemyType == ENEMYTYPE_Dead)
            {
                
            }
        }

        if(__elapsedfireRate <= 0)
        {
            __elapsedfireRate = __fireRate;
        }


        // Spawn

        if(__canBossSpawn)
        {
            GM_StopScrolling();
            __minScore *= 2.5f;
            __canBossSpawn = false;
            __isBossSpawning = true;
        }
        else
        {
             // Spawn a new Pattern
            if(__enemiesAlive == 0 && !__canBossSpawn)
            {
                __enemiesReady = 0;

                float groupLenght = 0; 
                VectorList_t pList;
                myCol_CreateVectorList(sizeof(Pattern_t), &pList);
                __GetRandomPatterns(&pList, &groupLenght);

                float emptySpace = GetScreenWidth() - groupLenght;
                float groupXOffset = emptySpace / (myCol_VectorListCount(&pList) + 1);
                float currentPatternLenght = 0;

                for(size_t i = 0; i < myCol_VectorListCount(&pList); ++i)
                {
                    Pattern_t p;
                    myCol_GetItemFromVectorList(&pList, i, &p);
                    p.startPos.x = groupXOffset + currentPatternLenght + groupXOffset * i;

                    __SpawnPattern(&p);

                    currentPatternLenght += p.lenght;
                }

                myCol_DestroyVectorList(&pList);
            }

            // Spawn passive enemy
            __elapsedSpawRate -= GetFrameTime();
            if(__elapsedSpawRate <= 0)
            {
                int xPos = GetRandomValue(-50, screenWidth + 50);
                int yPos = GetRandomValue(-70, 0);

                Vector2 pos = (Vector2){xPos, yPos};
                Vector2 enemeyToPlayer = Vector2Subtract(GM_GetPlayerPos(), pos);
                Vector2 dir = Vector2Normalize(enemeyToPlayer);
                __SpawnEnemy(pos, dir, CLASSTYPE_Easy, ENEMYTYPE_Passive);

                __elapsedSpawRate = __spawnRate;
            }
        }
    }

    UpdateBullets(&__activeBullets, &__bQueue);
}

void DrawEnemy()
{

    if(IsBossAlive() || __isBossSpawning)
    {
        DrawBoss();
    }

    if(!IsBossAlive())
    {
        for(int i = 0; i < myCol_VectorListCount(&__activeEnemies); ++i)
        {
            Enemy_t* e;
            myCol_GetItemFromVectorList(&__activeEnemies, i, &e);
            DrawSprite(__GetCurrentSprite(e), e->position, e->rotation, e->color);
            //DrawEnemyCollider(e);
        } 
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
#include "player.h"
#include <math.h>
#include "bullet.h"
#include <stdlib.h>
#include "game.h"
#include "UI.h"
#include "audio.h"
#include "animation.h"

static char __currentSprite = 0;
static Vector2 __confiens;
static Vector2 __startPos;
static Vector2 __velocity;
static Vector2 __playerPos;
static Anim_t planeAnim;

static float __baseBulletDamage;
static float __baseBulletSpeed;

static float __health;
static char __life;
static float __playerSpeed;
static float __currentHealth;
static float __currentLife;
static float __fireRate;
static float __elapsedFireRateTime;
static uint32_t __playerScore;
static Color __color;
static float __invicibleTime;
static float __elapsedInvicibleTimer;
static bool __isInvicible;

static Queue_t __bQueue;
static VectorList_t __activeBullets;

Sprite_t playerSprites[3];
BoxCollider_t playerBoxCollider;
unsigned int playerScore = 0;

static Sound __bulletSound;

#pragma region Private Functions
static void __HandleMovement()
{
    Vector2 dir = (Vector2){0, 0};

    if (IsKeyDown(KEY_A))
    {
        dir.x -= 1;
    }
    if(IsKeyDown(KEY_D))
    {
        dir.x += 1;                   
    }
    if(IsKeyDown(KEY_W))
    {
        dir.y -= 1;
    }
    if(IsKeyDown(KEY_S))
    {
        dir.y += 1;   
    }


    float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
    if (len > 0.0f)
    {
        float sum = 1.0f / len;
        dir.x *= sum;
        dir.y *= sum;
    }

    float dt = GetFrameTime();
    __velocity = (Vector2){dir.x * __playerSpeed * dt, dir.y * __playerSpeed * dt};
}

static void __OnCollisionBullets(BoxCollider_t* self, BoxCollider_t* other)
{
    myCol_RemoveItemFromVectorList(&__activeBullets, self->owner, CompareTwoBullets);
    ReturnBullet(&__bQueue, self->owner);
}


static void __Shoot()
{
    // Pooling
    Bullet_t* b = NULL;
    if(!GetBullet(&__bQueue, &b))
    {
        CreateBullet(&b, BULLET_TYPE_Player, __baseBulletDamage, __baseBulletSpeed, __OnCollisionBullets);
        AddCollider(&b->bulletCollider);
    }
    
    if(b != NULL)
    {
        b->position = (Vector2){__playerPos.x, __playerPos.y - 50};
        SET_COLLIDER_POS(b->bulletCollider, b->position)
        b->direction = (Vector2){0, -1};
        myCol_AddToVectorList(&__activeBullets, &b);
        PlaySound(__bulletSound);
    }
}

static void __HandleShoot()
{
    if(IsKeyDown(KEY_SPACE))
    {
        if(__elapsedFireRateTime <= 0)
        {
            __elapsedFireRateTime = __fireRate;
            
            // Can shoot
            __Shoot();
        }
    }
}

static void __ConfinePlayer()
{
    __playerPos.x += __velocity.x;
    float minX = __startPos.x - __confiens.x;
    float maxX = __startPos.x + __confiens.x;

    if (__playerPos.x < minX) __playerPos.x = minX;
    if (__playerPos.x > maxX) __playerPos.x = maxX; 


    __playerPos.y += __velocity.y;

    float minY = __startPos.y - __confiens.y;
    float maxY = __startPos.y + __confiens.y;

    if (__playerPos.y < minY) __playerPos.y = minY;
    if (__playerPos.y > maxY) __playerPos.y = maxY; 
    
}

Sprite_t __GetCurrentPlayerSprite()
{
    return playerSprites[planeAnim.frame];
}

void __OnCollision(BoxCollider_t* self, BoxCollider_t* other)
{

    if(__isInvicible)
        return;

    if(other->layer == LAYER_EnemyBullet)
    {
        Bullet_t* b = (Bullet_t*)other->owner;
        __currentHealth -= b->baseDamage;

        if(__currentHealth < 0)
        {
            __currentLife -= 1;
            UpdateUIPlayerLife(__currentLife);
            __currentHealth = __health;
            __isInvicible = true;

            if(__currentLife == 0)
            {
                OnPlayerDie();
            }
        }

        UpdateUIPlayerHealth(__currentHealth);
    }
}




#pragma endregion

void InitPlayer(Vector2 startPos, float speed, Vector2 confiens)
{

    __bulletSound = LoadAudioSound("Laser_Shoot7");

    // Params
    __health = 100;
    __currentHealth = __health;
    __life = 3;
    __currentLife = __life;
    __fireRate = 0.15f;
    __baseBulletDamage = 10;
    __baseBulletSpeed = 200;
    __color = WHITE;
    __isInvicible = false;
    __invicibleTime = 3;
    __elapsedInvicibleTimer = __invicibleTime;
    __playerScore = 0;

    __startPos = startPos;
    __playerPos = startPos;
    __playerSpeed = speed;    
    __confiens = confiens;

    float width = 65;
    float height = 65;

    __elapsedFireRateTime = 0;

    playerSprites[0] =  (Sprite_t){ 301, 103, width, height, CENTERED_PIVOT};
    playerSprites[1] =  (Sprite_t){ 301, 169, width, height, CENTERED_PIVOT};
    playerSprites[2] =  (Sprite_t){ 301, 235, width, height, CENTERED_PIVOT};   

    InitAnimation(  &planeAnim, 
                    true,
                    3,
                    0.15f,
                    NULL,
                    NULL);

    // Collider
    playerBoxCollider.offset = (Vector2){__GetCurrentPlayerSprite().pivot.x, 0.9};
    playerBoxCollider.collider = (Rectangle){0, 0, (width - 35) * GetScale().x, (height - 45) * GetScale().y};
    SET_COLLIDER_POS(playerBoxCollider, __playerPos)
    playerBoxCollider.layer = LAYER_Player;
    playerBoxCollider.mask = LAYER_EnemyBullet;
    playerBoxCollider.onHit = __OnCollision;
    playerBoxCollider.owner = NULL;
    playerBoxCollider.isActive = true;

    float x = playerBoxCollider.collider.x - playerBoxCollider.collider.width; //* __GetCurrentPlayerSprite().pivot.x; 
    float y = playerBoxCollider.collider.y - playerBoxCollider.collider.height; //* __GetCurrentPlayerSprite().pivot.y; 

    AddCollider(&playerBoxCollider);


    Bullet_t b;
    b.baseDamage = 10;
    b.speed = 450;

    CreateBullets(&__bQueue, BULLET_TYPE_Player, __baseBulletDamage, __baseBulletSpeed, __OnCollisionBullets);

    myCol_CreateVectorList(sizeof(Bullet_t*),&__activeBullets);
    UpdateFn_t updateFn = UpdatePlayer;
    myCol_AddToVectorList(&UpdateList, &updateFn);

    UpdateFn_t drawFn = DrawPlayer;
    myCol_AddToVectorList(&DrawList, &drawFn);


    // UI
    InitUI(__health, __life);
}

void HandlePlayerInput()
{   
    if(__isInvicible)
    {
        __velocity.x = 0;
        __velocity.y = 0;
        return;
    }

    __HandleMovement();
    __HandleShoot();
}


void UpdatePlayer()
{
    __ConfinePlayer();

    // Update boxCollider
    SET_COLLIDER_POS(playerBoxCollider, __playerPos);

    __elapsedFireRateTime -= GetFrameTime();
    UpdateBullets(&__activeBullets, &__bQueue);

    if(__isInvicible)
    {
        __elapsedInvicibleTimer -= GetFrameTime();
        float a = sinf(GetTime() * 1000 * GetFrameTime()) * 80 + 125;
        __color = (Color){255, 255, 255, (uint8_t)a};

        if(__elapsedInvicibleTimer <= 0)
        {
            __elapsedInvicibleTimer = __invicibleTime;
            __isInvicible = 0;
            __color = WHITE;
        }
    }

    UpdateAnimation(&planeAnim);
}



void DrawPlayer()
{
    DrawSprite(__GetCurrentPlayerSprite(), __playerPos, 0, __color);
    DrawBullets(&__activeBullets);
    //DrawPlayerCollider();
}

void DrawPlayerCollider()
{
    DrawRectangleLines( playerBoxCollider.collider.x, 
                        playerBoxCollider.collider.y, 
                       playerBoxCollider.collider.width, 
                       playerBoxCollider.collider.height, 
                       GREEN);
}

Vector2 GetPlayerPos()
{
    return __playerPos;
}

void UpdatePlayerScore(uint32_t scoreToAdd)
{
    __playerScore += scoreToAdd;
    UpdateUIPlayerScore(__playerScore);
}

void DestroyPlayer()
{
    myCol_DestroyVectorList(&__activeBullets);
    DestroyBullets(&__bQueue);
    RemoveCollider(&playerBoxCollider);
}

uint32_t GetPlayerScore()
{
    return __playerScore;
}
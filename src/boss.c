#include "boss.h"
#include "animation.h"
#include  <stdint.h>
#include "spriteHandler.h"
#include "bullet.h"
#include "game.h"
#include "UI.h"

static Vector2  __position;
static uint32_t __score;
static Vector2  __shootingPos;
static Sprite_t __enterSprites[6];
static Sprite_t __idleSprites[4];
static Anim_t   __enterAnimation;
static Anim_t   __idleAnimation;
static BoxCollider_t __bossCollider;

static float __maxHealth;
static float __currentHealth;

static bool __isAlive;

float tiredTime;
float elapsedTiredTime;

float fireRateBoss;
float elapsedFireRateBoss;

OnBossDie_t OnBossDie;


static void __OnCollision(BoxCollider_t* self, BoxCollider_t* other)
{
    Bullet_t* b = (Bullet_t*)other->owner;
    __currentHealth -= b->baseDamage;
    
    if(__currentHealth <= 0)
    {
        OnBossDie();
        __enterAnimation.frame = 0;
        __enterAnimation.isFinished = false;
        
        __idleAnimation.frame = 0;
        __isAlive = false;
        elapsedFireRateBoss = fireRateBoss;
        elapsedTiredTime = tiredTime;
        
        RemoveCollider(&__bossCollider);
        HideBossUI();

        OnEnemyDie(__score);
    }
}

static Sprite_t __GetSprite()
{
    if(!__enterAnimation.isFinished)
    {
        return __enterSprites[__enterAnimation.frame];
    }
    else
    {
        return __idleSprites[__idleAnimation.frame];
    }
}

static void __OnSpawDone(void* owner)
{
    AddCollider(&__bossCollider);
    __currentHealth = __maxHealth;
    ShowBossUI(__maxHealth);
    __isAlive = true;
}


void InitBoss(OnBossDie_t f)
{
    float w = 32;
    float h = 98;

    // Sprites
    __enterSprites[0] = (Sprite_t){532, 103, w, h, CENTERED_PIVOT};
    __enterSprites[1] = (Sprite_t){499, 103, w, h, CENTERED_PIVOT};
    __enterSprites[2] = (Sprite_t){466, 103, w, h, CENTERED_PIVOT};
    __enterSprites[3] = (Sprite_t){433, 103, w, h, CENTERED_PIVOT};
    __enterSprites[4] = (Sprite_t){400, 103, w, h, CENTERED_PIVOT};
    __enterSprites[5] = (Sprite_t){367, 103, w, h, CENTERED_PIVOT};
    
    __idleSprites[0] = (Sprite_t){367, 103, w, h, CENTERED_PIVOT};
    __idleSprites[1] = (Sprite_t){400, 103, w, h, CENTERED_PIVOT};
    __idleSprites[2] = (Sprite_t){433, 103, w, h, CENTERED_PIVOT};
    __idleSprites[3] = (Sprite_t){400, 103, w, h, CENTERED_PIVOT};
    
    // Animations
    InitAnimation(&__enterAnimation, false, 6, 0.4f, __OnSpawDone, NULL);
    InitAnimation(&__idleAnimation, true, 4, 0.35f, NULL, NULL);

    // Params
    __maxHealth = 300;
    __currentHealth = __maxHealth;
    __isAlive = false;

    tiredTime = 7;       
    elapsedTiredTime = tiredTime;

    __position = (Vector2){GetScreenWidth() * 0.5f, 470};
    __score = 5000;
    __shootingPos = (Vector2){__position.x, __position.y + 30};

    // Bullets
    fireRateBoss = 0.085f;
    elapsedFireRateBoss = fireRateBoss;

    // __bossCollider
    __bossCollider.isActive = true;
    __bossCollider.collider = (Rectangle){0, 0, __GetSprite().width, __GetSprite().height};
    __bossCollider.layer = LAYER_Enemy;
    __bossCollider.mask = LAYER_PlayerBullet;
    __bossCollider.offset = CENTERED_PIVOT;
    __bossCollider.onHit = __OnCollision;
    __bossCollider.owner = NULL;
    SET_COLLIDER_POS(__bossCollider, __position);

    OnBossDie = f;

}

void UpdateBoss()
{
    if(!__enterAnimation.isFinished)
    {
        UpdateAnimation(&__enterAnimation);
    }
    else
    {
        UpdateAnimation(&__idleAnimation);
    }

    UpdateUIBossHealth(__currentHealth);
}

void DrawBoss()
{
    DrawSprite(__GetSprite(), __position, 0, WHITE);
    // DrawRectangleLines( __bossCollider.collider.x, 
    //                     __bossCollider.collider.y,
    //                     __bossCollider.collider.width,
    //                     __bossCollider.collider.height,
    //                     GREEN);
}

Vector2 GetShootingPos()
{
    return __shootingPos;
}

bool IsBossAlive()
{
    return __isAlive;
}



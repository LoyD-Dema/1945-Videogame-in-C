#include "background.h"
#include "stdlib.h"

static Vector2 __startPos;
static Vector2 __currenPos;
static float __speed;
static float __elapsedTimeSpawnIsland;

typedef struct Island{
    Vector2 position;
    float rotation;
    int spriteIndex;
    bool isActive;
} Island_t;

Sprite_t waterSprites[2];
Sprite_t islandsprites[3];

static Island_t __islands[10];
static int __currentIslandIndex;

// Private funcions
Sprite_t __GetCurrentBgSprite()
{
    switch(GetFrameCounter() % (sizeof(waterSprites) / sizeof(waterSprites[0])))
    {
        default:
        case 0:
            return waterSprites[0];
        case 1:
            return waterSprites[1];
    }
}

Sprite_t __GetRandomIslandSprite()
{
    srand(GetTime());
    int i = rand() % 2;
    return islandsprites[i];
}

float __GetRandomTimerToSpawnInc(float baseTimer, int min, int max)
{
    srand(GetTime());
    return baseTimer + 
           (rand() % (max - min + 1) + min);
}

void __SpawnRandomIsland()
{
    if(__islands[__currentIslandIndex].isActive)
        return;

    __islands[__currentIslandIndex].isActive = true;
    
    SetRandomSeed(GetTime());
    int spritesCountMinOne = (sizeof(islandsprites) / sizeof(islandsprites[0])) - 1;
    int randomSpriteI = GetRandomValue(0, spritesCountMinOne);
    __islands[__currentIslandIndex].spriteIndex = randomSpriteI; 
    
    float xPos =  GetRandomValue(0, GetScreenWidth());
    __islands[__currentIslandIndex].position = (Vector2){xPos, -100};

    float randomRot = GetRandomValue(0, 360);
    __islands[__currentIslandIndex].rotation = randomRot;

    ++__currentIslandIndex;
    if(__currentIslandIndex == sizeof(__islands) / sizeof(__islands[0]))
    {
        __currentIslandIndex = 0;
    }
}



void InitBackground()
{
    waterSprites[0] = (Sprite_t){268, 367, 32, 32, TOP_LEFT_PIVOT};
    waterSprites[1] = (Sprite_t){301, 367, 32, 32, TOP_LEFT_PIVOT};

    islandsprites[0] = (Sprite_t){103, 499, 64, 64, CENTERED_PIVOT};
    islandsprites[1] = (Sprite_t){168, 499, 64, 64, CENTERED_PIVOT};
    islandsprites[2] = (Sprite_t){233, 499, 64, 64, CENTERED_PIVOT};

    __startPos = (Vector2){0, -128};
    __currenPos = __startPos;

    __speed = 200.0f;
    __elapsedTimeSpawnIsland = __GetRandomTimerToSpawnInc(2, -1, 1);

    for(int i = 0; i < sizeof(__islands) / sizeof(__islands[0]); ++i)
    {
        __islands[i].isActive = false;
        __islands[i].position = (Vector2){-100, -100};
        __islands[i].spriteIndex = 0;  
    }

    __currentIslandIndex = 0;
}

void UpdateBackground()
{
    if(__currenPos.y <= __startPos.y + 128)
    {
         __currenPos = (Vector2){__currenPos.x, __currenPos.y + __speed * GetFrameTime()};
    }
    else
    {
        __currenPos = __startPos;
    }

    __elapsedTimeSpawnIsland -= GetFrameTime();

    if(__elapsedTimeSpawnIsland <= 0)
    {
        __elapsedTimeSpawnIsland = __GetRandomTimerToSpawnInc(2, -1, 2);
        __SpawnRandomIsland();
    }


    for(int i = 0; i < sizeof(__islands) / sizeof(__islands[0]); ++i)
    {
        if(!__islands[i].isActive)
            continue;

        if( __islands[i].position.y > GetScreenHeight() + 100)
        {
            __islands[i].isActive = false;
            continue;
        }

        __islands[i].position.y += __speed * GetFrameTime();
    }
}

void DrawBackground()
{
    DrawSpriteTiled(__GetCurrentBgSprite(), __currenPos, 0, 20, 20, WHITE);

    for(int i = 0; i < sizeof(__islands) / sizeof(__islands[0]); ++i)
    {
        if(!__islands[i].isActive)
            continue;

        DrawSprite(islandsprites[__islands[i].spriteIndex], __islands[i].position, __islands[i].rotation, WHITE);
    }
}


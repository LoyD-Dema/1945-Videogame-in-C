#include "UI.h"
#include "spriteHandler.h"
#include "stdbool.h"

// Player
static float __maxPlayerHealth;
static float __playerHealth;        // normalized: 0-1
static char __maxPlayerLife;
static char __playerLife;
static unsigned int __playerScore;

static Sprite_t __backgroudSprite;
static Sprite_t __splashImageSprite;
static Sprite_t __healthBarOutlineSprite;
static Sprite_t __lifeSprite;

static Color __healthBarColor;

// Boss
static bool __isBossAlive;
static float __maxBossHealth;
static float __bossHealth;

static Sprite_t __healthBarOutlineSpriteBoss;
static Sprite_t __backgroudSpriteBoss;

static void __DrawLife(float wHeight)
{
    int xStart = 50;
    int xOffset = 70;
    for(int i = 0; i < __maxPlayerLife; ++i)
    {
        if(i < __playerLife)
            DrawSprite(__lifeSprite,  (Vector2){xStart + xOffset * i, wHeight - 100}, 0, WHITE);
        else
            DrawSprite(__lifeSprite,  (Vector2){xStart + xOffset * i, wHeight - 100}, 0, (Color){255, 255, 255, 80});
    }
}

static Vector3 __VectorLerp(Vector3 a, Vector3 b, float t)
{
    return (Vector3)
    {
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t,
        a.z + (b.z - a.z) * t,
    };
}

void DrawUI(float wWidth, float wHeight)
{
    // bg
    DrawSpriteScaled(__backgroudSprite, (Vector2){0, wHeight}, (Vector2){20, 3}, 0, DARKGRAY);

    // splash image
    DrawSprite(__splashImageSprite, (Vector2){wWidth - 25, wHeight - 25}, 0, BLACK);    // Shadow for the splashImage
    DrawSprite(__splashImageSprite, (Vector2){wWidth - 30, wHeight - 30}, 0, WHITE);
   
   // lifes
    __DrawLife(wHeight);

    // health bar
    DrawSpriteScaled(__backgroudSprite, (Vector2){20, wHeight - 30}, (Vector2){4, 0.4f} , 0, BLACK);
    DrawSpriteScaled(__backgroudSprite, (Vector2){20, wHeight - 30}, (Vector2){4 * __playerHealth, 0.4f} , 0, __healthBarColor);
    DrawSprite(__healthBarOutlineSprite, (Vector2){20, wHeight - 30}, 0, WHITE);

    // score
    DrawText(TextFormat("Score:\n%d", __playerScore), 400, wHeight - 150, 25, YELLOW);

    // boss
    if(__isBossAlive) 
    {
        DrawText(TextFormat("BOSS"), 690, wHeight - 100, 40, RED);
        DrawSpriteScaled(__backgroudSpriteBoss, (Vector2){wWidth - 400, wHeight - 30}, (Vector2){4, 0.4f} , 0, BLACK);
        DrawSpriteScaled(__backgroudSpriteBoss, (Vector2){wWidth - 400, wHeight - 30}, (Vector2){4 * __bossHealth, 0.4f} , 0, RED);
        DrawSprite(__healthBarOutlineSpriteBoss, (Vector2){wWidth - 400, wHeight - 30}, 0, WHITE);
    }
}

void InitUI(float maxPlayerHealth, char maxLife)
{
    // Sprites
    __backgroudSprite = (Sprite_t){433, 367, 32, 32, BOTTOM_LEFT_PIVOT};
    __splashImageSprite = (Sprite_t){703, 404, 115, 58, BOTTOM_RIGHT_PIVOT};
    __healthBarOutlineSprite = (Sprite_t){372, 211, 130, 14, BOTTOM_LEFT_PIVOT};
    __lifeSprite = (Sprite_t){136, 202, 32, 32, BOTTOM_LEFT_PIVOT};

    __healthBarOutlineSpriteBoss = (Sprite_t){372, 211, 130, 14, BOTTOM_RIGHT_PIVOT};
    __backgroudSpriteBoss = (Sprite_t){433, 367, 32, 32, BOTTOM_RIGHT_PIVOT};

    __maxPlayerHealth = maxPlayerHealth;
    __maxPlayerLife = maxLife;
    UpdateUIPlayerHealth(maxPlayerHealth);
    UpdateUIPlayerLife(maxLife);
    UpdateUIPlayerScore(0);
}

void UpdateUIPlayerHealth(float newHealth)
{
    __playerHealth = newHealth / __maxPlayerHealth;

    // Change color from Green to Red
    Vector3 green = ColorToHSV(GREEN);
    Vector3 red = ColorToHSV((Color){230, 41, 41, 255});    // Red
    Vector3 finalColor = __VectorLerp(red, green, __playerHealth);
    __healthBarColor = ColorFromHSV(finalColor.x, finalColor.y, finalColor.z);
}

void UpdateUIPlayerLife(char numCurrentLife)
{
    __playerLife = numCurrentLife;
}

void UpdateUIPlayerScore(unsigned int newScore)
{
    __playerScore = newScore;
}

void ShowBossUI(float maxHealth)
{
    __maxBossHealth = maxHealth;
    __isBossAlive = true;
}

void UpdateUIBossHealth(float newHealth)
{
    __bossHealth = newHealth / __maxBossHealth;
}

void HideBossUI()
{
    __isBossAlive = false;
}
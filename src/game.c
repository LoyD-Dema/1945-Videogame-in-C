#include "game.h"
#include "spriteHandler.h"
#include "player.h"
#include "UI.h"
#include "background.h"
#include "bullet.h"
#include "enemy.h"
#include "stdint.h"
#include "audio.h"
#include "math.h"

const int screenWidth = 1280; //640
const int screenHeight =  960; //480

VectorList_t UpdateList;
VectorList_t DrawList;

static bool __isMuted;

// MainMenu - GameOver
static bool __mainMenu;

static bool __gameOver;
static int __selectedButton;
Sprite_t __splashImageSprite;
Sprite_t __arrowSprite;
Sprite_t __playGameSprite;
Sprite_t __quitSprite;
Sprite_t __scoreSprite;

Music __backgroudMusic;


static void __InitScene()
{
    myCol_CreateVectorList(sizeof(UpdateFn_t), &UpdateList);
    myCol_CreateVectorList(sizeof(UpdateFn_t), &DrawList);      // la signature per DrawList e UpdateList e' uguale

    
    PlayMusicStream(__backgroudMusic);

    InitPhysic();

    // SpriteHandler
    InitSpriteHandler();
    ChangeScale((Vector2){2.0f, 2.0f});

    // Bullet
    InitBullet();
    
    // Enemy
    InitEnemy();

    // Player
    InitPlayer((Vector2){screenWidth * 0.5f, screenHeight * 0.5f}, 250.0f, 
                (Vector2){screenWidth * 0.5f - 50, 200});

    // Background
    InitBackground();
}


// Private functions
static void __Input()
{
    // Player
    HandlePlayerInput();
    if(IsKeyPressed(KEY_P))
    {
        if(__isMuted) 
        {
            __isMuted = false;
            UnMute();
        }
        else
        {
            __isMuted = true;
            Mute();
        }
    }
}

static void __Update()
{
    
    for(size_t i = 0; i < myCol_VectorListCount(&UpdateList); ++i)
    {
        UpdateFn_t fn;
        if(myCol_GetItemFromVectorList(&UpdateList, i, &fn))
        {
            fn();
        }
    } 
    
    // Background
    UpdateBackground();
    
    CheckCollision();
}

static void __Draw()
{
    ClearBackground(BLUE);
    
    // Background
    DrawBackground();

    for(size_t i = 0; i < myCol_VectorListCount(&DrawList); ++i)
    {
        UpdateFn_t fn; 
        if(myCol_GetItemFromVectorList(&DrawList, i, &fn))
        {
            fn();
        }
    } 
    
    // UI
    DrawUI(screenWidth, screenHeight);
}

static void __DestroyScene()
{
    myCol_DestroyVectorList(&UpdateList);
    myCol_DestroyVectorList(&DrawList);

    DestroyPlayer();
    DestroyEnemy();

}




void Init()
{
    InitWindow(screenWidth, screenHeight, "1945");
    
    Image icon = LoadImage("resources/icon.png");   
    SetWindowIcon(icon);

    __splashImageSprite = (Sprite_t){703, 404, 115, 58, CENTERED_PIVOT};
    __arrowSprite = (Sprite_t){570, 391, 6, 11, CENTERED_PIVOT};
    __playGameSprite = (Sprite_t){582, 390, 93, 13, MIDDLE_LEFT_PIVOT};
    __quitSprite = (Sprite_t){581, 462, 41, 13, MIDDLE_LEFT_PIVOT};
    __scoreSprite = (Sprite_t){574, 161, 60, 13, MIDDLE_LEFT_PIVOT};
    
    __mainMenu = true;
    __isMuted = false;
    
    InitAudioDevice();
    InitAudio();
    __backgroudMusic = LoadAudioMusic("background");

    __InitScene();
    StopMusicStream(__backgroudMusic);

    SetRandomSeed(GetTime());

    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
}

void Gameloop()
{
    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {

        if(__mainMenu)
        {

            // Input
            if(IsKeyPressed(KEY_S))
            {
                __selectedButton = 1;
            }
            else if(IsKeyPressed(KEY_W))
            {
                __selectedButton = 0;
            }

            if(IsKeyPressed(KEY_ENTER))
            {
                if(__selectedButton == 0)
                {
                    __InitScene();
                    __mainMenu = false;
                }
                else if(__selectedButton == 1)
                {
                    CloseWindow();
                }
                
            }
            

            UpdateBackground();
            float arrowYOffset = 80 * __selectedButton;
            
            // Draw
            BeginDrawing();
                DrawBackground();
                DrawSpriteScaled(__splashImageSprite, (Vector2){(screenWidth) * 0.5f, 150}, (Vector2){2, 2}, 0, WHITE);

                DrawSpriteScaled(__arrowSprite, (Vector2){(screenWidth - 420) * 0.5f, 500 + arrowYOffset}, (Vector2){2, 2}, 0, WHITE);
                DrawSpriteScaled(__playGameSprite, (Vector2){(screenWidth - 350) * 0.5f, 500}, (Vector2){2, 2}, 0, WHITE);
                DrawSpriteScaled(__quitSprite, (Vector2){(screenWidth - 350) * 0.5f, 580,}, (Vector2){2, 2}, 0, WHITE);

                DrawText("MOVE: W/A/S/D  |  SHOOT: SPACE  |  MUTE/UNMUTE AUDIO: P  |  SELECT: ENTER", 100, screenHeight - 200, 25, WHITE);
            EndDrawing();
            continue;
        }


        if(__gameOver)
        {

            // Input
            if(IsKeyPressed(KEY_S))
            {
                __selectedButton = 1;
            }
            else if(IsKeyPressed(KEY_W))
            {
                __selectedButton = 0;
            }

            if(IsKeyPressed(KEY_ENTER))
            {
                if(__selectedButton == 0)
                {
                    __DestroyScene();
                    __InitScene();
                    __gameOver = false;
                }
                else if(__selectedButton == 1)
                {
                    CloseWindow();
                }
                
            }
            
            float arrowYOffset = 80 * __selectedButton;
            
            // Draw
            BeginDrawing();
                ClearBackground(DARKGRAY);
                DrawSpriteScaled(__splashImageSprite, (Vector2){(screenWidth) * 0.5f, 150}, (Vector2){2, 2}, 0, WHITE);
                
                DrawSpriteScaled(__scoreSprite, (Vector2){(screenWidth - 460) * 0.5f, 300}, (Vector2){1.5, 1.5}, 0, WHITE);
                DrawText(TextFormat("%d", GetPlayerScore()), (screenWidth - 460) * 0.5f, 330, 35, YELLOW);

                DrawSpriteScaled(__arrowSprite, (Vector2){(screenWidth - 420) * 0.5f, 500 + arrowYOffset}, (Vector2){2, 2}, 0, WHITE);
                DrawSpriteScaled(__playGameSprite, (Vector2){(screenWidth - 350) * 0.5f, 500}, (Vector2){2, 2}, 0, WHITE);
                DrawSpriteScaled(__quitSprite, (Vector2){(screenWidth - 350) * 0.5f, 580,}, (Vector2){2, 2}, 0, WHITE);
                
                DrawText("GAME OVER", (screenWidth - 460) * 0.5f, 750, 80, RED);
            EndDrawing();
            continue;
        }

        UpdateMusicStream(__backgroudMusic);


        // Input
        __Input();

        // Update
        __Update();

        // Draw
        BeginDrawing();
            __Draw();
        EndDrawing();
    }

    CloseWindow();
}



// GameManeger

void OnEnemyDie(uint32_t score)
{
    UpdatePlayerScore(score);
}

void OnPlayerDie()
{
    __gameOver = true;
    __selectedButton = 0;
    StopMusicStream(__backgroudMusic);
}

float DirectionToAngle(Vector2 dir, float offset)
{
    float angle = atan2f(dir.y, dir.x) * RAD2DEG - offset;
    return fmodf(fmodf(angle, 360.0f) + 360.0f, 360.0f);
}

Vector2 GM_GetPlayerPos()
{
    return GetPlayerPos();
}

uint32_t GM_GetPlayerScore()
{
    return GetPlayerScore();
}

void GM_StopScrolling()
{
    PauseBackgroundScrolling();
}

void GM_ResumeScrolling()
{
    ResumeBackgroundScrolling();
}

    
    
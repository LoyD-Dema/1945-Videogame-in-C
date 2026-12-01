#include "raylib.h"
#include "game.h"
#include "spriteHandler.h"
#include "player.h"
#include "UI.h"
#include "background.h"
#include "bullet.h"
#include "enemy.h"
#include "stdint.h"

const int screenWidth = 1280; //640
const int screenHeight =  960; //480

VectorList_t UpdateList;
VectorList_t DrawList;

// Private functions
static void __Input()
{
    // Player
    HandlePlayerInput();
}

static void __Update()
{
    // SpriteHandler
    UpdateFrameCounter();

    for(size_t i = 0; i < myCol_VectorListCount(&UpdateList); ++i)
    {
        UpdateFn_t fn;
        if(myCol_GetItemFromVectorList(&UpdateList, i, &fn))
        {
            fn();
        }
    } 

    // Enemy
    //UpdateEnemy();

    // Player
    //UpdatePlayer();

    // Background
    UpdateBackground();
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

    // Enemy
    //DrawEnemy();
    
    // UI
    DrawUI(screenWidth, screenHeight);
}




void Init()
{
    InitWindow(screenWidth, screenHeight, "1945");
    
    myCol_CreateVectorList(sizeof(UpdateFn_t), &UpdateList);
    myCol_CreateVectorList(sizeof(UpdateFn_t), &DrawList);      // la signature per DrawList e UpdateList e' uguale

    // SpriteHandler
    InitSpriteHandler(0.15f);
    ChangeScale((Vector2){2.0f, 2.0f});

    // Bullet
    InitBullet();

    // Enemy
    //InitEnemy();

    // Player
    InitPlayer((Vector2){screenWidth * 0.5f, screenHeight - 350}, 250.0f, 
                (Vector2){screenWidth * 0.5f - 100, 75});

    // Background
    InitBackground();

    // UI
    InitUI(playerHealth, playerLife);
    
    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
}

void Gameloop()
{
    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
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



    
    
#ifndef GAME_H
#define GAME_H

#include "my_collection.h"

typedef void (*UpdateFn_t)();
typedef struct Enemy Enemy_t;

// Variables
extern const int screenWidth;
extern const int screenHeight;

extern VectorList_t UpdateList;
extern VectorList_t DrawList;

void Init();
void Gameloop();

// GameManager
void OnEnemyDie(Enemy_t* e);
void OnPlayerDie();


#endif // GAME_H
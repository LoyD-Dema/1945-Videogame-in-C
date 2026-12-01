#ifndef GAME_H
#define GAME_H

#include "my_collection.h"

typedef void (*UpdateFn_t)();

// Variables
extern const int screenWidth;
extern const int screenHeight;

extern VectorList_t UpdateList;
extern VectorList_t DrawList;

void Init();
void Gameloop();

#endif // GAME_H
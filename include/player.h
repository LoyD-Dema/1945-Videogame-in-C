#ifndef PLAYER_H
#define PLAYER_H

#include "spriteHandler.h"
#include "physic.h"

extern Sprite_t playerSprites[];
extern BoxCollider_t playerBoxCollider;

extern unsigned int playerScore;


void InitPlayer(Vector2 startPos, float speed, Vector2 confines);
void HandlePlayerInput();
void UpdatePlayer();
void DrawPlayer();
void DrawPlayerCollider();
Vector2 GetPlayerPos();




#endif // PLAYER_H
#ifndef PLAYER_H
#define PLAYER_H

#include "spriteHandler.h"
#include "physic.h"

extern Sprite_t playerSprites[];
extern BoxCollider_t playerBoxCollider;

void InitPlayer(Vector2 startPos, float speed, Vector2 confines);
void HandlePlayerInput();
void UpdatePlayer();
void DrawPlayer();
void DrawPlayerCollider();
Vector2 GetPlayerPos();
void UpdatePlayerScore(uint32_t scoreToAdd);
void DestroyPlayer();
uint32_t GetPlayerScore();

#endif // PLAYER_H
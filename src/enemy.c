// #include "enemy.h"
// #include "stddef.h"
// #include "bullet.h"
// #include "spriteHandler.h"


// /* Un tot numero di nemici deve spawnare in riga fuori dallo schermo
//  * Scendo piano e appena superano lo 0(y) iniziano a sparare (Bullets from pool)
//  * Quando muoino devono segnalare la morte al player e ritornare nella pool
//  * Finche non muoino tutte i nemici non ne possono spawnare altri
//  * POSSIBILE IMPLEMENTAZIONE: 
//  * finche' non muino tutti, solo i nemici volanti (entrano, sparano ed escono) possono spawnare
// */

// static BulletQueue_t __bQueue; 
// static EnemyQueue_t __eQueue;
// static Enemy_t* __enemies[5];
// static bool __areEnemiesSpawn;
// static float __spawnRate;
// static float __elapsedSpawRate;
// static float __yPos;
// static float __speed;
// static float __fireRate;
// static float __elapsedfireRate;

// void InitEnemy()
// {

//     __spawnRate = 1.5f;
//     __elapsedSpawRate = __spawnRate;
//     __areEnemiesSpawn = false;
//     __fireRate = 0.8f;
//     __elapsedfireRate = __fireRate;
//     __yPos = -100;
//     __speed = 100;

//     Bullet_t b;
//     b.baseDamage = 2;
//     b.speed = -300;
//     InitQueue(&__bQueue, Enemy, b);
//     InitEnemyQueue(&__eQueue);
// }

// void UpdateEnemy()
// {
//     if(__areEnemiesSpawn)
//     {
//         if(__yPos > 100)
//         {
//             __elapsedfireRate -= GetFrameTime();

//             // Shoot
//             if(__elapsedfireRate <= 0)
//             {
//                 __elapsedfireRate = __fireRate;
//                 for(int i = 0; i < 5; ++i)
//                 {
//                     Bullet_t* b = Dequeue(&__bQueue); 
//                     if(b != NULL)
//                     {

//                         b->position.x = __enemies[i]->position.x;
//                         b->position.y = __enemies[i]->position.y + 20;
//                         b->boxCollider.x = b->position.x;
//                         b->boxCollider.y = b->position.y;
//                         b->isActive = true;
//                     }
//                 }
//             }
//         }
//         else
//         {
//             // Move
//             __yPos += __speed * GetFrameTime();
//             for(int i = 0; i < 5; ++i)
//             {
//                 __enemies[i]->position.y = __yPos;
//                 __enemies[i]->boxCollider.y = __enemies[i]->position.y;
//             }
//         }
//     }
//     else
//     {
//         // Spawn
//         for (int i = 0; i < 5; ++i)
//         {
//             __enemies[i] = DequeueEnemy(&__eQueue);
//             __enemies[i]->isActive = true;
//             __enemies[i]->position = (Vector2){200 + i * 100, __yPos};
//             __enemies[i]->boxCollider.x = __enemies[i]->position.x;
//             __enemies[i]->boxCollider.y = __enemies[i]->position.y;
//         }

//         __areEnemiesSpawn = true;
//     }

//     UpdateBullets(&__bQueue);
// }

// void DrawEnemy()
// {
//     for(int i = 0; i < __eQueue.size; ++i)
//     {
//         Enemy_t e = __eQueue.enemies[i];
//         if(!e.isActive)
//             continue;

                
//         DrawSprite(e.sprite, e.position, 0, WHITE);
//     } 

//     DrawBullets(&__bQueue);
// }

// void DrawEnemyCollider()
// {
//     for(int i = 0; i < __eQueue.size; ++i)
//     {
//         Enemy_t e = __eQueue.enemies[i];
//         if(!e.isActive)
//             continue;
        
//         float x = e.boxCollider.x - e.sprite.pivot.x;
//         float y = e.boxCollider.y - e.sprite.pivot.y;

//         DrawRectangleLines(e.boxCollider.x - e.sprite.pivot.x, 
//                             e.boxCollider.y - e.sprite.pivot.y, 
//                             e.boxCollider.width, 
//                             e.boxCollider.height, 
//                             GREEN);
//     }

//     DrawBulletsCollisionRect(&__bQueue);
// }

// // Queue
// void InitEnemyQueue(EnemyQueue_t* q)
// {
//     q->head = 0;
//     q->tail = 0;
//     q->size = 0;

//     for (int i = 0; i < MAX_SIZE; ++i)
//     {
//         Enemy_t e;
//         e.sprite = (Sprite_t){4, 37, 32, 32, CENTERED_PIVOT(32, 32)};
//         e.position = (Vector2){-100, 0};
//         e.boxCollider = (Rectangle){e.position.x, 
//                                     e.position.y, 
//                                     (e.sprite.width) * GetScale().x,
//                                     (e.sprite.height) * GetScale().y};
//         e.isActive = false;
//         q->enemies[i] = e;
//         EnqueueEnemy(q, &q->enemies[i]);
//     }
// }

// bool IsQueueEmpty(const EnemyQueue_t* q) 
// {
//     return q->size == 0;
// }

// bool IsQueueFull(const EnemyQueue_t* q) 
// {
//     return q->size == MAX_SIZE;
// }

// void EnqueueEnemy(EnemyQueue_t* q, Enemy_t* slot) 
// {
    
//     if (IsQueueFull(q)) {
//         return;
//     }

//     q->slots[q->tail] = slot;
//     q->tail = (q->tail + 1) % MAX_SIZE;
//     q->size++;
// }

// Enemy_t* DequeueEnemy(EnemyQueue_t* q) 
// {
//     if (IsQueueEmpty(q)) {
//         return NULL;
//     }

//     Enemy_t* slot = &(q->enemies[q->head]);
//     q->head = (q->head + 1) % MAX_SIZE;
//     q->size--;

//     return slot;
// }
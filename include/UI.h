#ifndef UI_H
#define UI_H

void InitUI(float maxPlayerHealth, char maxLife);
void DrawUI(float wWidth, float wHeight);

// Player
void UpdateUIPlayerHealth(float newHealth);
void UpdateUIPlayerLife(char numCurrentLife);
void UpdateUIPlayerScore(unsigned int newScore);

// Enemy
void ShowBossUI(float maxHealth);
void UpdateUIBossHealth(float newHealth);
void HideBossUI();


#endif // UI_H
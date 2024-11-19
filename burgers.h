#pragma once
#ifndef BURGERS_H
#define BURGERS_H

#define MAX_BURGERS 9 //5 bad, 9 good
#define EXIST_TIME 15.0f
#define ROT_TIME 9.0f
#define DECOMPOSE_TIME 6.0f

typedef struct {
    float x, y;  // Position of the burger
    int exists;  // 1 if present, 0 if collected
    int type;   // -1 for rotten, 0 for good, 1 for golden
    //float hunger; //increase or decrease hunger bar (may just implement on game.c due to bar speed)
    //int mana;
    //int R, G, B, O;
    float colourRatio, fadeRatio;
} burger;

extern burger burgers[MAX_BURGERS+6];

void initBurgers(void);
void burgerSpawn(int index, float x, float y, int type);
void spawnBurgersAroundCube(float hungryCubeX, float hungryCubeY, int abilityActivated);
void spawnBurgersAutomatically(void);
void spawnGoldenBurger(void);
int burgerEaten(float playerx, float playery, float playerr);
void burgerRot(void);
void decompose(void);
void updateBurgers(void);
void drawBurgers(void);

#endif
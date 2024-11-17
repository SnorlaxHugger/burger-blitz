#include "burgers.h"
#include <stdlib.h>  // For rand()
#include <math.h>    // For distance calculations
#include <time.h>    // For timing functions
#include "cprocessing.h"

#define burgerRadius 50.0f
burger burgers[MAX_BURGERS]; 
float timeSinceSpawn[MAX_BURGERS] = { 0 };
float decomposeTimers[MAX_BURGERS] = { 0.0f };
float timeSinceLastGoldenSpawn = 0.0f;
static const float goldenSpawnInterval = 10.0f;

void initBurgers(void) {
    for (int i = 0; i < MAX_BURGERS; i++) {
        burgers[i].exists = 0;
        burgers[i].type = 0;
        timeSinceSpawn[i] = 0;
    }
    timeSinceLastGoldenSpawn = 0.0f;
}

void burgerSpawn(int index) {
    burgers[index].type = 0;
    burgers[index].x = (float)(rand() % CP_System_GetWindowWidth());
    burgers[index].y = (float)(rand() % CP_System_GetWindowHeight());
    burgers[index].exists = 1;

    if (burgers[index].type == 1) {  // Golden
        burgers[index].R = 254;
        burgers[index].G = 241;
        burgers[index].B = 2;
    }
    if (burgers[index].type == 0) { //good
        burgers[index].R = 255;
        burgers[index].G = 173;
        burgers[index].B = 1;
    }
    burgers[index].O = 255;

    timeSinceSpawn[index] = 0;  // reset spawn time
    decomposeTimers[index] = 0.0f;
}


void spawnBurgersAutomatically(void) {
    int burgerCount = 0;
    for (int i = 0; i < MAX_BURGERS; i++) {
        if (burgers[i].exists) {
            burgerCount++;
        }
    }

    for (int i = 0; burgerCount < MAX_BURGERS && i < MAX_BURGERS; i++) {
        if (!burgers[i].exists) {
            burgerSpawn(i);
            burgerCount++;
        }
    }
}

void spawnGoldenBurger(void) {
    timeSinceLastGoldenSpawn += CP_System_GetDt(); // time for spawning golden burger
    if (timeSinceLastGoldenSpawn >= goldenSpawnInterval) {
        for (int i = 0; i < MAX_BURGERS; i++) {
            if (!burgers[i].exists) {
                burgers[i].x = (float)(rand() % CP_System_GetWindowWidth());
                burgers[i].y = (float)(rand() % CP_System_GetWindowHeight());
                burgers[i].exists = 1;
                burgers[i].type = 1;  // 1 for golden burger
                timeSinceLastGoldenSpawn = 0.0f;
                break;
            }
        }
    }
}

int burgerEaten(float playerx, float playery, float playerr) {
    for (int i = 0; i < MAX_BURGERS; i++) {
        if (burgers[i].exists) {
            float dx = playerx - burgers[i].x;
            float dy = playery - burgers[i].y;
            float distance = sqrt(dx * dx + dy * dy);

            if (distance <= playerr + burgerRadius) {
                burgers[i].exists = 0;  //"eaten"
                return burgers[i].type; //changes effect on h/m bar in game.c
            }
        }
    }
    return 2; //does nothing
}

void drawBurgers(void) {
    for (int i = 0; i < MAX_BURGERS; i++) {
        if (burgers[i].exists) {
            CP_Settings_Stroke(CP_Color_Create(burgers[i].R, burgers[i].G, burgers[i].B, burgers[i].O));
            CP_Settings_Fill(CP_Color_Create(burgers[i].R, burgers[i].G, burgers[i].B, burgers[i].O));
            CP_Graphics_DrawCircle(burgers[i].x, burgers[i].y, 2 * burgerRadius);
        }
    }
}

void burgerRot(void) {
    for (int i = 0; i < MAX_BURGERS; i++) {
        if (burgers[i].exists && burgers[i].type == 0) {
            timeSinceSpawn[i] += CP_System_GetDt();
            float ratio = timeSinceSpawn[i] / ROT_TIME;

            burgers[i].R = (int)(255 * (1 - ratio));
            burgers[i].G = (int)(173 * (1 - ratio) + 128 * ratio); //change the 128 for rotten burg colour
            burgers[i].B = 1;

            if (timeSinceSpawn[i] >= ROT_TIME) {
                burgers[i].type = -1;  // set as rotten
            }
        }
    }
}


void decompose(void) {
    for (int i = 0; i < MAX_BURGERS; i++) {
        if (burgers[i].exists && burgers[i].type == -1) {
            decomposeTimers[i] += CP_System_GetDt();
            float ratio = decomposeTimers[i] / DECOMPOSE_TIME;

            burgers[i].O = (int)(255 * (1 - ratio));

            if (decomposeTimers[i] >= DECOMPOSE_TIME) {
                burgers[i].exists = 0;  // Burger decomposes
                decomposeTimers[i] = 0.0f;
            }
        }
    }
}

void updateBurgers(void) {
    for (int i = 0; i < MAX_BURGERS; i++) {
        if (burgers[i].exists) {
            timeSinceSpawn[i] += CP_System_GetDt();
        }
    }

    spawnBurgersAutomatically();
    spawnGoldenBurger();
    burgerRot();
    decompose();
}

void resetScore(void) {
    for (int i = 0; i < PlayerSize; i++) {
        Score[i].RegularBurgerCount = 0; //update if there are more members
        Score[i].RottenBurgerCount = 0;
        Score[i].GoldenBurgerCount = 0;
        Score[i].playerTotalScore = 0;
    }
}

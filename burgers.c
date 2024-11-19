#include "burgers.h"
#include <stdlib.h>  // For rand()
#include <math.h>    // For distance calculations
#include <time.h>    // For timing functions
#include "cprocessing.h"
#include <stdio.h>

#define burgerRadius 50.0f
#define BURGER_SPAWN_COUNT 6  // Number of burgers to spawn during ability activation

#define TOTAL_BURGERS (MAX_BURGERS + BURGER_SPAWN_COUNT)

burger burgers[TOTAL_BURGERS];

float timeSinceSpawn[MAX_BURGERS] = { 0 };
float decomposeTimers[MAX_BURGERS] = { 0.0f };
float timeSinceLastGoldenSpawn = 0.0f;
float fadeRatio = 0.0f;
static const float goldenSpawnInterval = 10.0f;
int currentBurgerCount = 0;
int abilityActivated = 0;  // Only to detect for Hungry Cube
CP_Image REGBURGER;
CP_Image ROTBURGER;


void initBurgers(void) {
    for (int i = 0; i < MAX_BURGERS; i++) {
        burgers[i].exists = 0;
        burgers[i].type = 0;
        timeSinceSpawn[i] = 0;
    }
    timeSinceLastGoldenSpawn = 0.0f;
    currentBurgerCount = 0;  // Reset burger count at initialization
}



void burgerSpawn(int index, float x, float y, int type) {
    // Ensure the coordinates are within window bounds
    burgers[index].x = fmod(x, CP_System_GetWindowWidth());  // Ensuring x is within bounds
    burgers[index].y = fmod(y, CP_System_GetWindowHeight());  // Ensuring y is within bounds

    burgers[index].type = type;
    burgers[index].exists = 1;

    if (burgers[index].type == 1) {  // Golden Burger
        burgers[index].R = 254;
        burgers[index].G = 241;
        burgers[index].B = 2;
    }
    else {  // Normal Burger
        burgers[index].R = 255;
        burgers[index].G = 173;
        burgers[index].B = 1;
    }

    burgers[index].O = 255;  // Set full opacity
    timeSinceSpawn[index] = 0;  // Reset spawn time
    decomposeTimers[index] = 0.0f;  // Reset decomposition timer
}




void spawnBurgersAutomatically(void) {
    int maxBurgers = abilityActivated ? 15 : 9;  // Allow 15 when ability is active, 9 otherwise

    for (int i = 0; i < maxBurgers; i++) {
        if (!burgers[i].exists && currentBurgerCount < maxBurgers) {
            // Spawn a normal burger at a random position
            float burgerX = rand() % CP_System_GetWindowWidth();
            float burgerY = rand() % CP_System_GetWindowHeight();
            burgerSpawn(i, burgerX, burgerY, 0);  // Type 0 for normal burgers
            currentBurgerCount++;  // Increase burger count
        }
    }
}


void spawnBurgersAroundCube(float hungryCubeX, float hungryCubeY, int abilityActivated) {
    // Ensure we have enough room for 6 additional burgers
    int maxBurgers = abilityActivated ? 15 : 9;
    if (currentBurgerCount < BURGER_SPAWN_COUNT + MAX_BURGERS) {
        printf("Spawning 6 burgers around Hungry Cube.\n");

        for (int i = 0; i < BURGER_SPAWN_COUNT; i++) {
            float angle = (rand() % 360) * (3.14159f / 180.0f);  // Random angle
            float distance = 200.0f;  // Fixed distance from Hungry Cube

            // Calculate the position of the burger
            float burgerX = hungryCubeX + distance * cos(angle);
            float burgerY = hungryCubeY + distance * sin(angle);

            // Ensure the burger is within bounds
            burgerX = fmod(burgerX, CP_System_GetWindowWidth());
            burgerY = fmod(burgerY, CP_System_GetWindowHeight());

            // Find an available index and spawn the burger
            for (int j = 0; j < TOTAL_BURGERS; j++) {
                if (!burgers[j].exists) {
                    burgerSpawn(j, burgerX, burgerY, 0);  // Spawn a normal burger (type 0)
                    currentBurgerCount++;  // Increase burger count
                    break;  // Exit once a burger is spawned
                }
            }
        }

        // After spawning, reset the abilityActivated flag to 0 to go back to 9 burgers
        abilityActivated = 0;
    }
    else {
        printf("Not enough space for burgers.\n");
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
    for (int i = 0; i < TOTAL_BURGERS; i++) {
        if (burgers[i].exists) {
            float dx = playerx - burgers[i].x;
            float dy = playery - burgers[i].y;
            float distance = sqrt(dx * dx + dy * dy);

            // Ensure the player eats the burger if within range
            if (distance <= playerr + burgerRadius) {
                burgers[i].exists = 0;  // "Eaten" by the player
                currentBurgerCount--;  // Decrease burger count
                printf("Burger eaten! Type: %d\n", burgers[i].type);  // For Debug purposes RAWR

                if (burgers[i].type == -1) {
                    // Handle rotten burger logic (could be a health penalty or different effect)
                    printf("Rotten burger eaten!\n");
                    return -1;  // Returning a different value for rotten burger
                }

                return burgers[i].type; // For normal and golden burgers
            }
        }
    }
    return 2; // Does nothing if no burger is eaten
}



void drawBurgers(void) {
    REGBURGER = CP_Image_Load("Assets/REGBURGER.png");
    ROTBURGER = CP_Image_Load("Assets/RBURGER.png");

    for (int i = 0; i < TOTAL_BURGERS; i++) {
        if (burgers[i].exists) {
            float alphaNormal = 255 * (1.0f - burgers[i].fadeRatio); // Normal burger fades out
            float alphaRotten = 255 * burgers[i].fadeRatio;          // Rotten burger fades in

            // Draw normal burger with decreasing opacity
            CP_Image_Draw(REGBURGER, burgers[i].x, burgers[i].y, 100, 100, (int)alphaNormal);

            // Draw rotten burger with increasing opacity
            CP_Image_Draw(ROTBURGER, burgers[i].x, burgers[i].y, 170, 145, (int)alphaRotten);
        }
    }
}

void burgerRot(void) {
    for (int i = 0; i < MAX_BURGERS; i++) {
        if (burgers[i].exists && burgers[i].type == 0) { // Normal burger
            timeSinceSpawn[i] += CP_System_GetDt();
            float ratio = timeSinceSpawn[i] / ROT_TIME;
            burgers[i].fadeRatio = ratio; 

            // Update color based on time
            burgers[i].R = (int)(255 * (1 - ratio));
            burgers[i].G = (int)(173 * (1 - ratio) + 128 * ratio);
            burgers[i].B = 1;

            if (timeSinceSpawn[i] >= ROT_TIME) {
                burgers[i].type = -1; // Fully rotten
                burgers[i].fadeRatio = 1.0f; // Ensure fade ratio is 1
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
                currentBurgerCount--;  // Decrease burger count when decomposed
                decomposeTimers[i] = 0.0f;
            }
        }
    }
}


void updateBurgers(void) {
    // Update burger count to reflect the number of active burgers
    currentBurgerCount = 0;
    for (int i = 0; i < TOTAL_BURGERS; i++) {
        if (burgers[i].exists) {
            currentBurgerCount++;
        }
    }

    // If there are fewer than 9 burgers, spawn new ones automatically
    if (currentBurgerCount < MAX_BURGERS) {
        spawnBurgersAutomatically();
    }

    // Other burger update logic
    spawnGoldenBurger();
    burgerRot();
    decompose();
}





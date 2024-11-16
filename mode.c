#include "cprocessing.h"
#include "game.h"
#include "utils.h"
#include "characterSelect_1p.h"
#include "characterSelect_2p.h"
#include <windows.h>

CP_Font myFont;
float textSize;
float mouseX;
float mouseY;
float startButtonX;
float startButtonY;
float exitButtonX;
float exitButtonY;




void Mode_Init(void)
{
    myFont = CP_Font_Load("Assets/Exo2-Regular.ttf");
    textSize = 100.0f;
    CP_Settings_TextSize(textSize);
}

void Mode_Update(void)
{
    CP_Graphics_ClearBackground(CP_Color_Create(118, 208, 245, 255));

    // Other UI elements from the main menu
    CP_Settings_RectMode(CP_POSITION_CENTER);

    // Detects Mouse Positioning
    mouseX = CP_Input_GetMouseX();
    mouseY = CP_Input_GetMouseY();
    CP_Color buttonColor = CP_Color_Create(255, 125, 125, 255); // Button color
    CP_Settings_Fill(buttonColor);

    // Draw "Play" button
    float buttonWidth = 600;
    float buttonHeight = 700;
    float singlePlayerButtonX = CP_System_GetWindowWidth() / 2 - buttonWidth / 2;
    float singlePlayerButtonY = CP_System_GetWindowHeight() / 2;

    float multiPlayerButtonX = CP_System_GetWindowWidth() / 2 + buttonWidth / 2 + 100;
    float multiPlayerButtonY = CP_System_GetWindowHeight() / 2;

    // Draw buttons
    CP_Settings_Fill(CP_Color_Create(255, 200, 200, 255));
    CP_Graphics_DrawRect(singlePlayerButtonX, singlePlayerButtonY, buttonWidth, buttonHeight);
    CP_Graphics_DrawRect(multiPlayerButtonX, multiPlayerButtonY, buttonWidth, buttonHeight);

    // Draw text on buttons
    CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
    CP_Font_DrawText("Single Player", singlePlayerButtonX - buttonWidth / 2 + 65, singlePlayerButtonY);
    CP_Font_DrawText("Multiplayer", multiPlayerButtonX - buttonWidth / 2 + 95, multiPlayerButtonY);

    // Handle "Singeplayer" button click
    if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
        if (IsAreaClicked(singlePlayerButtonX, singlePlayerButtonY, buttonWidth, buttonHeight, mouseX, mouseY) == 1) {
            // Transition to new state with translucent effect
            CP_Engine_SetNextGameState(Character1_Init, Character1_Update, Character1_Exit);
        }
    }

    // Handle "Multiplayer" button click
    if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
        if (IsAreaClicked(multiPlayerButtonX, multiPlayerButtonY, buttonWidth, buttonHeight, mouseX, mouseY) == 1) {
            CP_Engine_SetNextGameState(Character2_Init, Character2_Update, Character2_Exit);
        }
    }
}



void Mode_Exit(void)
{

}
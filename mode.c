#include "cprocessing.h"
#include "game.h"
#include "utils.h"
#include "characterSelect_1p.h"
#include "characterSelect_2p.h"
#include <windows.h>
#include <stdbool.h>


CP_Font myFont;
float textSize;
float mouseX;
float mouseY;
float startButtonX;
float startButtonY;
float exitButtonX;
float exitButtonY;
CP_Sound hoverSound;
CP_Sound clickSound;
bool isHoveringSingle = false;
bool isHoveringMulti = false;




void Mode_Init(void)
{
    myFont = CP_Font_Load("Assets/Exo2-Regular.ttf");
    hoverSound = CP_Sound_Load("Assets/Bite.mp3");
    textSize = 100.0f;
    CP_Settings_TextSize(textSize);
}

void Mode_Update(void)
{
    // Clear the background
    CP_Graphics_ClearBackground(CP_Color_Create(118, 208, 245, 255));

    // Set the rectangle drawing mode to CENTER
    CP_Settings_RectMode(CP_POSITION_CENTER);

    // Detect mouse position
    mouseX = CP_Input_GetMouseX();
    mouseY = CP_Input_GetMouseY();

    // Define button colors
    CP_Color buttonColor = CP_Color_Create(255, 200, 200, 255);  // Button fill color
    CP_Color defaultBorderColor = CP_Color_Create(0, 0, 0, 255); // Default black border
    CP_Color hoverBorderColor = CP_Color_Create(255, 0, 0, 255); // Red border on hover

    // Set fixed button dimensions
    float buttonWidth = 600;
    float buttonHeight = 700;

    // Calculate positions for a centered layout
    float windowWidth = CP_System_GetWindowWidth();
    float windowHeight = CP_System_GetWindowHeight();

    // Position buttons to keep them centered with fixed spacing
    float centerX = windowWidth / 2;
    float centerY = windowHeight / 2;

    // Position single-player button to the left of center
    float singlePlayerButtonX = centerX - buttonWidth * 0.75f;
    float singlePlayerButtonY = centerY;

    // Position multiplayer button to the right of center
    float multiPlayerButtonX = centerX + buttonWidth * 0.75f;
    float multiPlayerButtonY = centerY;

    // Check if the mouse is over the "Single Player" button
    bool currentlyHoveringSinglePlayer =
        mouseX > singlePlayerButtonX - buttonWidth / 2 &&
        mouseX < singlePlayerButtonX + buttonWidth / 2 &&
        mouseY > singlePlayerButtonY - buttonHeight / 2 &&
        mouseY < singlePlayerButtonY + buttonHeight / 2;

    // Handle "Single Player" button hover sound and border color
    if (currentlyHoveringSinglePlayer && !isHoveringSingle) {
        CP_Sound_Play(hoverSound);  // Play hover sound once on entry
        isHoveringSingle = true;
    }
    else if (!currentlyHoveringSinglePlayer) {
        isHoveringSingle = false; // Reset when exiting hover area
    }

    // Draw "Single Player" button with hover effect on border
    if (IsAreaClicked(singlePlayerButtonX, singlePlayerButtonY, buttonWidth, buttonHeight, mouseX, mouseY) == 1) {
        CP_Settings_Stroke(hoverBorderColor);  // Set border to red on hover

        if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
            CP_Engine_SetNextGameState(Character1_Init, Character1_Update, Character1_Exit);
        }
    }
    else {
        CP_Settings_Stroke(defaultBorderColor);  // Default black border
    }
    CP_Settings_Fill(buttonColor);  // Button fill color remains the same
    CP_Graphics_DrawRect(singlePlayerButtonX, singlePlayerButtonY, buttonWidth, buttonHeight);


    // Whether Hovering "Multiplayer" button
    bool currentlyHoveringMultiplayer =
        mouseX > multiPlayerButtonX - buttonWidth / 2 &&
        mouseX < multiPlayerButtonX + buttonWidth / 2 &&
        mouseY > multiPlayerButtonY - buttonHeight / 2 &&
        mouseY < multiPlayerButtonY + buttonHeight / 2;

    if (currentlyHoveringMultiplayer && !isHoveringMulti) {
        CP_Sound_Play(hoverSound);
        isHoveringMulti = true;
    }
    else if (!currentlyHoveringMultiplayer) {
        isHoveringMulti = false;
    }
    // Draw "Multiplayer" button with hover effect on border
    if (IsAreaClicked(multiPlayerButtonX, multiPlayerButtonY, buttonWidth, buttonHeight, mouseX, mouseY) == 1) {
        CP_Settings_Stroke(hoverBorderColor);  // Set border to red on hover
        if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
            CP_Engine_SetNextGameState(Character2_Init, Character2_Update, Character2_Exit);
        }
    }
    else {
        CP_Settings_Stroke(defaultBorderColor);  // Default black border
    }
    CP_Settings_Fill(buttonColor);  // Button fill color remains the same
    CP_Graphics_DrawRect(multiPlayerButtonX, multiPlayerButtonY, buttonWidth, buttonHeight);

    // Draw button labels
    CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));  // Text color
    CP_Font_DrawText("Single Player", singlePlayerButtonX - 250, singlePlayerButtonY);
    CP_Font_DrawText("Multiplayer", multiPlayerButtonX - 200, multiPlayerButtonY);
}



void Mode_Exit(void)
{

}
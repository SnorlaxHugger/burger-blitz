#include "cprocessing.h"
#include <windows.h>
#include <stdbool.h>
#include "game.h"
#include "utils.h"
#include "characterSelect_1p.h"
#include "characterSelect_2p.h"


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




void Countdown_Init(void)
{
    myFont = CP_Font_Load("Assets/Exo2-Regular.ttf");
    hoverSound = CP_Sound_Load("Assets/Bite.mp3");
    textSize = 100.0f;
    CP_Settings_TextSize(textSize);
}

void Countdown_Update(void)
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

}



void Countdown_Exit(void)
{

}

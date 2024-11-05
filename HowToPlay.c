#include "game.h"
#include <cprocessing.h>
#include "mainmenu.h"
#include <stdio.h>
#include "utils.h"
#include "HowToPlay.h"
#include "HowToPlayGamePlay.h"

#define LightUpColor CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255)) //edit this to change lightup color of text
#define HoverColor CP_Settings_Fill(CP_Color_Create(255, 160, 20, 200)) //edit to change hover color of buttons

float BackX = 100.0f;
float BackY = 60.0f;
float MainMenuX = 1500.0f;
float MainMenuY = 60.0f;

float Width = 250.0f;
float Height = 80.0f;

float WidthM = 400.0f;
float xcoord;
float ycoord;
 
CP_Font myFont;
CP_Image WASD;
CP_Image ARROW;
CP_Image EKEY;
CP_Image RSHIFT;
float textSize;


void HowToPlay_Init(void) {
	CP_System_SetWindowSize(1600, 900);
	
	
	CP_Settings_ImageMode(CP_POSITION_CORNER);
	CP_Settings_ImageWrapMode(CP_IMAGE_WRAP_CLAMP);
	myFont = CP_Font_Load("Assets/Exo2-Regular.ttf");
	WASD = CP_Image_Load("Assets/WASD.png");
	ARROW = CP_Image_Load("Assets/ARROW.png");
	EKEY = CP_Image_Load("Assets/EKEY.png");
	RSHIFT = CP_Image_Load("Assets/SHIFT.png");
	
}

void HowToPlay_Update(void) {

	CP_Graphics_ClearBackground(CP_Color_Create(74, 74, 74, 255)); //change to set background color



	CP_Settings_RectMode(CP_POSITION_CENTER);
	
	CP_Settings_NoStroke(); //remove outlines

	//Design of Back and Menu buttons
	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Graphics_DrawTriangleAdvanced(50.0f, 20.0f, 20.0f, 80.0f, 80.0f, 80.0f, 270.0f);
	CP_Graphics_DrawTriangleAdvanced(1550.0f, 20.0f, 1580.0f, 80.0f, 1520.0f, 80.0f, 90.0f);

	CP_Settings_TextSize(80.0f);
	CP_Font_DrawText("Back", 80.0f, 85.0f);
	CP_Font_DrawText("Menu", 1350.0f, 85.0f);

	CP_Settings_TextSize(100.0f);
	CP_Font_DrawText("Controls", 625.0f, 120.0f);



	//Loading of image of movement and special ability keys
	CP_Image_Draw(WASD, 100.0f, 300.0f, 250.0f, 250.0f, 255);
	CP_Image_Draw(ARROW, 850.0f, 300.0f, 250.0f, 250.0f, 255);
	CP_Image_Draw(EKEY, 140.0f, 700.0f, 150.0f, 150.0f, 255);
	CP_Image_Draw(RSHIFT, 900.0f, 700.0f, 150.0f, 150.0f, 255);


	//formatting of Movement 
	CP_Settings_TextSize(50.0f); //set text size
	CP_Settings_Stroke(CP_Color_Create(255, 160, 20, 200));
	CP_Graphics_DrawLine(25.0f, 240.0f, 650.0f, 240.0f);
	CP_Font_DrawText("Movement", 675.0f, 250.0f);
	CP_Graphics_DrawLine(900.0f, 240.0f, 1575.0f, 240.0f); // draw the lines before and after text

	//formatting of Special Ability
	CP_Settings_Stroke(CP_Color_Create(255, 160, 20, 200));
	CP_Graphics_DrawLine(25.0f, 640.0f, 625.0f, 640.0f);
	CP_Font_DrawText("Special Ability", 650.0f, 650.0f);
	CP_Graphics_DrawLine(940.0f, 640.0f, 1575.0f, 640.0f);
	
	CP_Settings_TextSize(30.0f);
	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255)); //set Text color
	CP_Font_DrawText("Player 1", 175.0f, 550.0f);
	CP_Font_DrawText("Player 2", 925.0f, 550.0f);



	//blocks of texts
	CP_Settings_TextSize(35.0f);
	CP_Font_DrawTextBox("W to move up\n\n A to move left\n\n S to move down\n\n D to move right", 450.0f, 350.0f, 250.0f);
	CP_Font_DrawTextBox("Up Key to move up\n\n Left Key to move left\n\n Down Key to move down\n\n Right Key to move right", 1150.0f, 350.0f, 350.0f);
	CP_Font_DrawTextBox("Press E key to unleash character's unique ability, once the mana bar has been fully filled up", 350.0f, 730.0f, 350.0f);
	CP_Font_DrawTextBox("Press Right Shift key to unleash character's unique ability, once the mana bar has been fully filled up", 1150.0f, 730.0f, 400.0f);


	xcoord = CP_Input_GetMouseX();
	ycoord = CP_Input_GetMouseY();


	//when u hover over WASD image, text lights up 
	if (IsAreaClicked(225.0f, 450.0f, 200.0f, 200.0f, xcoord, ycoord) == 1) {
		LightUpColor;
		CP_Font_DrawTextBox("W to move up\n\n A to move left\n\n S to move down\n\n D to move right", 450.0f, 350.0f, 250.0f);
	}

	//when u hover over arrows image, text lights up 
	if (IsAreaClicked(975.0f, 450.0f, 250.0f, 200.0f, xcoord, ycoord) == 1) {
		LightUpColor;
		CP_Font_DrawTextBox("Up Key to move up\n\n Left Key to move left\n\n Down Key to move down\n\n Right Key to move right", 1150.0f, 350.0f, 350.0f);
	}

	//if u hover over E image, text lights up
	if (IsAreaClicked(210.0f, 775.0f, 120.0f, 120.0f, xcoord, ycoord) == 1) {
		LightUpColor; //text color that lights up
		CP_Font_DrawTextBox("Press E key to unleash character's unique ability, once the mana bar has been fully filled up", 350.0f, 730.0f, 350.0f);
	}

	//if u hover over shift image, text lights up
	if (IsAreaClicked(975.0f, 775.0f, 150.0f, 100.0f, xcoord, ycoord) == 1) {
		LightUpColor; //text color that lights up
		CP_Font_DrawTextBox("Press Right Shift key to unleash character's unique ability, once the mana bar has been fully filled up", 1150.0f, 730.0f, 400.0f);
	}




	//if hover over back button, lights up
	if (IsAreaClicked(BackX, BackY, Width, Height, xcoord, ycoord) == 1) // if within area of back and arrow button, go back to main menu.
	{
		CP_Settings_TextSize(80.0f);
		HoverColor;
		CP_Graphics_DrawTriangleAdvanced(50.0f, 20.0f, 20.0f, 80.0f, 80.0f, 80.0f, 270.0f);
		CP_Font_DrawText("Back", 80.0f, 85.0f);
	}

	//if hover over menu button, lights up
	if (IsAreaClicked(MainMenuX, MainMenuY, WidthM, Height, xcoord, ycoord) == 1) // if within area of back and arrow button, go back to main menu.
	{
		CP_Settings_TextSize(80.0f);
		HoverColor;
		CP_Graphics_DrawTriangleAdvanced(1550.0f, 20.0f, 1580.0f, 80.0f, 1520.0f, 80.0f, 90.0f);
		CP_Font_DrawText("Menu", 1350.0f, 85.0f);
	}



	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT))
	{
		if (IsAreaClicked(BackX, BackY, Width, Height, xcoord, ycoord) == 1) // if within area of back and arrow button, go back to main menu.
		{
			CP_Engine_SetNextGameState(HowToPlayGamePlay_Init, HowToPlayGamePlay_Update, HowToPlayGamePlay_Exit); //returns to GamePlay Page
		}

		if (IsAreaClicked(MainMenuX, MainMenuY, WidthM, Height, xcoord, ycoord) == 1) // if within area of back and arrow button, go back to main menu.
		{
			CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255)); //reset no stroke to the next game state
			CP_Settings_StrokeWeight(3.0f);
			CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit); //Back to menu
		}

	}

	
}

void HowToPlay_Exit(void) {
	CP_Image_Free(&WASD);
	CP_Image_Free(&ARROW);
	CP_Image_Free(&EKEY);
	CP_Image_Free(&RSHIFT);
}

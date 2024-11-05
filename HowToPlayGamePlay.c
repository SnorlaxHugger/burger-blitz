#include "game.h"
#include <cprocessing.h>
#include "mainmenu.h"
#include <stdio.h>
#include "utils.h"
#include "HowToPlay.h"
#include "HowToPlayGamePlay.h"

#define HoverColor CP_Settings_Fill(CP_Color_Create(255, 160, 20, 200)) //edit to change hover color of buttons

float NextX = 1500.0f;
float NextY = 60.0f;
float HeightN = 80.0f;

float WidthN = 400.0f;
float Widths = 250.0f;

float XBack = 100.0f;
float YBack = 60.0f;
CP_Image CHARSELECT;
CP_Image REGBURGER;
CP_Image GBURGER;
CP_Image RBURGER;


float xcoord;
float ycoord;

void HowToPlayGamePlay_Init(void) {
	CP_System_SetWindowSize(1600, 900);


	CP_Settings_ImageMode(CP_POSITION_CORNER);
	CP_Settings_ImageWrapMode(CP_IMAGE_WRAP_CLAMP);
	CHARSELECT = CP_Image_Load("Assets/CHARSELECT.png");
	REGBURGER = CP_Image_Load("Assets/REGBURGER.png");
	GBURGER = CP_Image_Load("Assets/GBURGER.png");
	RBURGER = CP_Image_Load("Assets/RBURGER.png");
}

void HowToPlayGamePlay_Update(void) {

	CP_Graphics_ClearBackground(CP_Color_Create(74, 74, 74, 255)); //change to set background color



	CP_Settings_RectMode(CP_POSITION_CENTER);

	CP_Settings_NoStroke(); //remove outlines

	//Design Back and Next buttons
	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Graphics_DrawTriangleAdvanced(50.0f, 20.0f, 20.0f, 80.0f, 80.0f, 80.0f, 270.0f);
	CP_Graphics_DrawTriangleAdvanced(1550.0f, 20.0f, 1580.0f, 80.0f, 1520.0f, 80.0f, 90.0f);

	CP_Settings_TextSize(80.0f);
	CP_Font_DrawText("Back", 80.0f, 85.0f);
	CP_Font_DrawText("Next", 1375.0f, 85.0f);

	CP_Settings_TextSize(100.0f);
	CP_Font_DrawText("Gameplay", 600.0f, 120.0f);



	//drawing images and shape
	CP_Image_Draw(CHARSELECT, 50.0f, 100.0f, 450.0f, 450.0f, 255);
	CP_Image_Draw(REGBURGER, 40.0f, 720.0f, 160.0f, 160.0f, 255);
	CP_Image_Draw(GBURGER, 175.0f, 695.0f, 225.0f, 200.0f, 255);
	CP_Image_Draw(RBURGER, 315.0f, 695.0f, 275.0f, 225.0f, 255);

	//rectangle for hunger bar and mana bar
	CP_Settings_Fill(CP_Color_Create(255, 160, 20, 255));
	CP_Graphics_DrawRect(275.0f, 600.0f, 450.0f, 40.0f);

	CP_Settings_Fill(CP_Color_Create(0, 0, 255, 255));
	CP_Graphics_DrawRect(225.0f, 640.0f, 350.0f, 40.0f);



	//formatting and border for "characters"
	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255)); // set color of text
	CP_Settings_TextSize(50.0f); //set text size

	CP_Settings_Stroke(CP_Color_Create(255, 160, 20, 200));
	CP_Graphics_DrawLine(25.0f, 190.0f, 650.0f, 190.0f);
	CP_Font_DrawText("Characters", 675.0f, 200.0f);
	CP_Graphics_DrawLine(900.0f, 190.0f, 1575.0f, 190.0f);

	//formatting and border for "Objective"
	CP_Settings_Stroke(CP_Color_Create(255, 160, 20, 200));
	CP_Graphics_DrawLine(25.0f, 490.0f, 675.0f, 490.0f);
	CP_Font_DrawText("Objective", 700.0f, 500.0f);
	CP_Graphics_DrawLine(900.0f, 490.0f, 1575.0f, 490.0f);



	//Text
	CP_Settings_TextSize(35.0f);
	CP_Font_DrawTextBox("Select from a variety of characters. Each character has their own backstory. Choose wisely as each of them is equipped with a unique ability which will give u an advantage against your opponent!", 600.0f, 300.0f, 950.0f);
	CP_Font_DrawTextBox("Fill up your hunger bar by eating burgers before it drops completely! Charge up your mana bar by eating burgers, once its fully filled, you can unleash your character's unique ability! ", 600.0f, 600.0f, 950.0f);
	CP_Font_DrawTextBox("Eat as much burgers as you can to stay alive! keep an eye out for Golden Burgers as eating them gives you buffs, but beware of Rotten Burgers as consuming them hit you with debuffs! ", 600.0f, 775.0f, 950.0f);
	

	xcoord = CP_Input_GetMouseX();
	ycoord = CP_Input_GetMouseY();



	//if hover over back button, lights up
	if (IsAreaClicked(XBack, YBack, Widths, HeightN, xcoord, ycoord) == 1) // if within area of back and arrow button, go back to main menu.
	{
		CP_Settings_TextSize(80.0f);
		HoverColor;
		CP_Graphics_DrawTriangleAdvanced(50.0f, 20.0f, 20.0f, 80.0f, 80.0f, 80.0f, 270.0f);
		CP_Font_DrawText("Back", 80.0f, 85.0f);
	}

	//if hover over Next button, lights up
	if (IsAreaClicked(NextX, NextY, WidthN, HeightN, xcoord, ycoord) == 1) // if within area of back and arrow button, go back to main menu.
	{
		CP_Settings_TextSize(80.0f);
		HoverColor;
		CP_Graphics_DrawTriangleAdvanced(1550.0f, 20.0f, 1580.0f, 80.0f, 1520.0f, 80.0f, 90.0f);
		CP_Font_DrawText("Next", 1375.0f, 85.0f);
	}

	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT))
	{
		if (IsAreaClicked(XBack, YBack, Widths, HeightN, xcoord, ycoord) == 1) // if within area of back and arrow button, go back to main menu.
		{
			CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255)); //reset no stroke to the next game state
			CP_Settings_StrokeWeight(3.0f);
			CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
		}

		if (IsAreaClicked(NextX, NextY, WidthN, HeightN, xcoord, ycoord) == 1) // if within area of back and arrow button, go back to main menu.
		{
			CP_Engine_SetNextGameState(HowToPlay_Init, HowToPlay_Update, HowToPlay_Exit);
		}

	}
}

void HowToPlayGamePlay_Exit(void) {
	CP_Image_Free(&CHARSELECT);
	CP_Image_Free(&REGBURGER);
	CP_Image_Free(&GBURGER);
	CP_Image_Free(&RBURGER);
}

#include "game.h"
#include <cprocessing.h>
#include "mainmenu.h"
#include <stdio.h>
#include "utils.h"
#include "HowToPlay.h"
#include "HowToPlayGamePlay.h"


float NextX = 1500.0f;
float NextY = 60.0f;
float HeightN = 80.0f;

float WidthN = 400.0f;
float Widths = 250.0f;

float XBack = 100.0f;
float YBack = 60.0f;

float xcoord;
float ycoord;
H2PImageAssets Images;
ColorType currentColor;
CP_Color ColorChosen;

CP_Color GetColorFromType(ColorType color) { //color picker function
	switch (color) {
	case COLOR_ORANGE:
		return CP_Color_Create(255, 160, 20, 200);
	case COLOR_WHITE:
		return CP_Color_Create(255, 255, 255, 255);
	case COLOR_BLUE:
		return CP_Color_Create(0, 0, 255, 255);
	case COLOR_BLACK:
		return CP_Color_Create(0, 0, 0, 255);
	}
}



void HowToPlayGamePlay_Init(void) {
	CP_System_SetWindowSize(1600, 900);


	CP_Settings_ImageMode(CP_POSITION_CORNER);
	CP_Settings_ImageWrapMode(CP_IMAGE_WRAP_CLAMP);
	Images.CHARSELECT = CP_Image_Load("Assets/CHARSELECT.png");
	Images.REGBURGER = CP_Image_Load("Assets/REGBURGER.png");
	Images.GBURGER = CP_Image_Load("Assets/GBURGER.png");
	Images.RBURGER = CP_Image_Load("Assets/RBURGER.png");
}

void HowToPlayGamePlay_Update(void) {

	CP_Graphics_ClearBackground(CP_Color_Create(91, 160, 236, 255)); //change to set background color



	CP_Settings_RectMode(CP_POSITION_CENTER);

	CP_Settings_NoStroke(); //remove outlines

	//Design Back and Next buttons
	currentColor = COLOR_WHITE;
	ColorChosen = GetColorFromType(currentColor);
	CP_Settings_Fill(ColorChosen);
	CP_Graphics_DrawTriangleAdvanced(50.0f, 20.0f, 20.0f, 80.0f, 80.0f, 80.0f, 270.0f);
	CP_Graphics_DrawTriangleAdvanced(1550.0f, 20.0f, 1580.0f, 80.0f, 1520.0f, 80.0f, 90.0f);

	CP_Settings_TextSize(80.0f);
	CP_Font_DrawText("Back", 80.0f, 85.0f);
	CP_Font_DrawText("Next", 1375.0f, 85.0f);

	CP_Settings_TextSize(100.0f);
	CP_Font_DrawText("Gameplay", 600.0f, 120.0f);



	//drawing images and shape
	CP_Image_Draw(Images.CHARSELECT, 50.0f, 100.0f, 450.0f, 450.0f, 255);
	CP_Image_Draw(Images.REGBURGER, 40.0f, 720.0f, 160.0f, 160.0f, 255);
	CP_Image_Draw(Images.GBURGER, 180.0f, 720.0f, 160.0f, 160.0f, 255);
	CP_Image_Draw(Images.RBURGER, 320.0f, 720.0f, 160.0f, 160.0f, 255);

	//rectangle for hunger bar and mana bar
	currentColor = COLOR_ORANGE;
	ColorChosen = GetColorFromType(currentColor);
	CP_Settings_Fill(ColorChosen);
	CP_Graphics_DrawRect(275.0f, 600.0f, 450.0f, 40.0f);


	currentColor = COLOR_BLUE;
	ColorChosen = GetColorFromType(currentColor);
	CP_Settings_Fill(ColorChosen);
	CP_Graphics_DrawRect(225.0f, 640.0f, 350.0f, 40.0f);



	//formatting and border for "characters"
	currentColor = COLOR_WHITE;
	ColorChosen = GetColorFromType(currentColor);
	CP_Settings_Fill(ColorChosen);	 // set color of text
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
		currentColor = COLOR_ORANGE;
		ColorChosen = GetColorFromType(currentColor);
		CP_Settings_Fill(ColorChosen);
		CP_Graphics_DrawTriangleAdvanced(50.0f, 20.0f, 20.0f, 80.0f, 80.0f, 80.0f, 270.0f);
		CP_Font_DrawText("Back", 80.0f, 85.0f);
	}

	//if hover over Next button, lights up
	if (IsAreaClicked(NextX, NextY, WidthN, HeightN, xcoord, ycoord) == 1) // if within area of back and arrow button, go back to main menu.
	{
		CP_Settings_TextSize(80.0f);
		currentColor = COLOR_ORANGE;
		ColorChosen = GetColorFromType(currentColor);
		CP_Settings_Fill(ColorChosen);
		CP_Graphics_DrawTriangleAdvanced(1550.0f, 20.0f, 1580.0f, 80.0f, 1520.0f, 80.0f, 90.0f);
		CP_Font_DrawText("Next", 1375.0f, 85.0f);
	}

	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT))
	{
		if (IsAreaClicked(XBack, YBack, Widths, HeightN, xcoord, ycoord) == 1) // if within area of back and arrow button, go back to main menu.
		{
			CP_Settings_Stroke(GetColorFromType(COLOR_BLACK)); //reset no stroke to the next game state
			CP_Settings_StrokeWeight(3.0f);
			CP_Settings_ImageMode(CP_POSITION_CENTER); //change back to default mode, or else other images in other game state will become buggy
			CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
		}

		if (IsAreaClicked(NextX, NextY, WidthN, HeightN, xcoord, ycoord) == 1) // if within area of back and arrow button, go back to main menu.
		{
			CP_Engine_SetNextGameState(HowToPlay_Init, HowToPlay_Update, HowToPlay_Exit);
		}

	}
}

void HowToPlayGamePlay_Exit(void) {
	CP_Image_Free(&Images.CHARSELECT);
	CP_Image_Free(&Images.REGBURGER);
	CP_Image_Free(&Images.GBURGER);
	CP_Image_Free(&Images.RBURGER);
}
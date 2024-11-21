#include<cprocessing.h>
#include"mainmenu.h"
#include"burgers.h"
#include"soloExit.h"
#include "utils.h"
#include "characterSelect_1p.h"
#include "characterSelect_2p.h"
#include <stdbool.h>
#include <math.h>
#include <stdio.h>
#include "game.h"
#include"shared.h"
#include"stats.h"


CP_Image flee, labu, cube, racoon, honey;
CP_Image chains, wind, regburger, nightcap, angry1, angry2, activate, tornado,sparkles;
CP_Vector player1, bar, speed;
CP_Color blue, BGblue, orange, BGorange, green, red, yellow, grey, black, clear, trans, white;
CP_Image background;

//blue n orange for mana n hunger
//orange n green for edible and rotten burger
//red n yellow for p1 n p2
//monochrome for admin stuff

CP_Sound GameMusic;
float time;
int charges1, regScore, rotScore, goldScore, aScore;;

void Solo_Init(void)
{
	CP_Settings_RectMode(CP_POSITION_CORNER);
	player1.x = (float)CP_System_GetWindowWidth() / 2; //might change this to spawn charaters randomly
	player1.y = (float)CP_System_GetWindowHeight() / 2;
	bar.x = (float)CP_System_GetWindowWidth() * 80 / 100; //hunger bar
	bar.y = 0.0f; //mana bar
	speed.x = 10.0f; //hungerbar decrease speed (for p1) or hspeed
	speed.y = 10.0f; //player speed
	charges1 = 0;
	regScore = 0;
	rotScore = 0;
	goldScore = 0; 
	aScore = 0;
	time = 0.0f;

	//colours
	blue = CP_Color_Create(0, 100, 255, 160); //11, 0, 195, 180
	BGblue = CP_Color_Create(0, 0, 100, 140); //69, 128, 254, 225
	orange = CP_Color_Create(255, 116, 23, 150);
	BGorange = CP_Color_Create(139, 64, 0, 140);
	green = CP_Color_Create(0, 300, 50, 255);
	red = CP_Color_Create(300, 0, 20, 255);
	yellow = CP_Color_Create(255, 237, 41, 255);
	grey = CP_Color_Create(200, 200, 200, 255);
	black = CP_Color_Create(0, 0, 0, 255);
	clear = CP_Color_Create(0, 0, 0, 0);
	trans = CP_Color_Create(100, 100, 100, 100);
	white = CP_Color_Create(255, 255, 255, 255);

	//load the charaters
	flee = CP_Image_Load("Assets/MrFlee.png");
	labu = CP_Image_Load("Assets/LABUMEOW.png");
	cube = CP_Image_Load("Assets/HungryCube.png");
	racoon = CP_Image_Load("Assets/Racoon.png");
	honey = CP_Image_Load("Assets/HoneyBear.png");
	chains = CP_Image_Load("Assets/chains.png");
	wind = CP_Image_Load("Assets/wind.png");
	regburger = CP_Image_Load("Assets/REGBURGER.png");
	nightcap = CP_Image_Load("Assets/nightcap.png");
	background = CP_Image_Load("./Assets/background.png");
	angry1 = CP_Image_Load("./Assets/angry1.png");
	angry2 = CP_Image_Load("./Assets/angry2.png");
	tornado = CP_Image_Load("./Assets/tornado.png");
	activate = CP_Image_Load("./Assets/activate.png");
	sparkles = CP_Image_Load("./Assets/sparkles.png");

	GameMusic = CP_Sound_Load("./Assets/possibleMusic.mp3");
	songPlayed = 0;


	initBurgers();
}




void Solo_Update(void)
{

	if (!songPlayed) {
		CP_Sound_PlayAdvanced(GameMusic, 1.0f, 1.0f, TRUE, CP_SOUND_GROUP_4);
		songPlayed = true;
	}


	float x = (float)CP_System_GetWindowWidth();
	float y = (float)CP_System_GetWindowHeight();
	CP_Image_Draw(background, x / 2, y / 2, 1600.0f, 900.0f, 100);
	CP_Graphics_ClearBackground(CP_Color_Create(255, 255, 255, 50));
	float manabar_width = x*8/10;
	float chargeWidth = manabar_width / 6; //players can hold up to 6 charges
	float manawidth = chargeWidth / 5; //5 burgers give 1 charge


	//speed and time things
	float telapsed = CP_System_GetDt();
	time += CP_System_GetDt();
	Stats_SetTime(time);
	speed.x += 5.0f * telapsed;  // increase speed as game progresses
	bar.x -= speed.x * telapsed;

	//burger dynamics
	updateBurgers();
	drawBurgers();


	if (player2Immobile) {
		immobilizationTimer += telapsed; // Increase the timer
		if (immobilizationTimer >= immobilizationDuration) {
			player2Immobile = false; // Release Player 2
			immobilizationTimer = 0.0f; // Reset timer
		}
	}
	if (player1Immobile) {
		immobilizationTimer += telapsed; // Increase the timer
		if (immobilizationTimer >= immobilizationDuration) {
			player1Immobile = false; // Release Player 2
			immobilizationTimer = 0.0f; // Reset timer
		}
	}

	if (player2hunger) {
		immobilizationTimer1 += telapsed; // Increase the timer
		CP_Image_Draw(nightcap, player1.x + 13, player1.y - 30, 120, 120, 255);
		CP_Image_Draw(regburger, player1.x + 20, player1.y + 25, 25, 25, 255);
		CP_Image_Draw(regburger, player1.x - 40, player1.y + 25, 25, 25, 255);
		if (immobilizationTimer1 >= immobilizationDuration) {
			player2hunger = false; // Release Player 2
			immobilizationTimer1 = 0.0f; // Reset timer
			speed.x += 5.0f * telapsed;
		}
	}

	if (player1SpeedDbl) { //Mr Flee Ability
		speedModTimer += telapsed;
		CP_Image_Draw(tornado, player1.x, player1.y, 150, 150, 255);//sprite
		if (speedModTimer >= abilityDuration) {
			player1SpeedDbl = false;
			speed.y = 10.0f;
			speedModTimer = 0.0f;
		}
	}

	if (player1eat) { 
		eatTimer += telapsed;
		if (eatTimer >= eatduration) {
			player1eat = false;
			eatTimer = 0.0f;
		}
	}

	if (player2eat) {
		eatTimer += telapsed;
		if (eatTimer >= eatduration) {
			player2eat = false;
			eatTimer = 0.0f;
		}
	}

	if (player1cubeA) { //cube sprite
		cubetimer += telapsed;
		if (cubetimer >= abilityDuration2) {
			player1cubeA = false;
			cubetimer = 0.0f;
		}
	}
	if (player2cubeA) { //cube sprite
		cubetimer += telapsed;
		if (cubetimer >= abilityDuration2) {
			player2cubeA = false;
			cubetimer = 0.0f;
		}
	}


	//circle around player 1
	CP_Settings_Stroke(red);
	CP_Settings_Fill(clear);
	CP_Graphics_DrawCircle(player1.x, player1.y, pDiameter);
	//circle around player 1, around bars
	CP_Settings_Fill(clear);
	CP_Graphics_DrawCircle(100.0f, 80.0f, pDiameter);
	if (characterSelectedPlayer1 == 1) {
		CP_Image_Draw(flee, 100.0f, 80.0f, 100, 100, 230);

	}
	else if (characterSelectedPlayer1 == 2) {
		CP_Image_Draw(labu, 100.0f, 80.0f, 100, 100, 230);
	}

	else if (characterSelectedPlayer1 == 3) {
		CP_Image_Draw(cube, 100.0f, 80.0f, 100, 100, 230);
	}
	else if (characterSelectedPlayer1 == 4) {
		CP_Image_Draw(racoon, 100.0f, 80.0f, 100, 100, 230);
	}
	else if (characterSelectedPlayer1 == 5) {
		CP_Image_Draw(honey, 100.0f, 80.0f, 100, 100, 230);
	}

	if (characterSelectedPlayer1 == 1) {
		CP_Image_Draw(flee, player1.x, player1.y, 100, 100, 255);
		if (CP_Input_KeyTriggered(KEY_E) && charges1 > 0) {
			speed.y = pSpeed * 2.0;
			player1SpeedDbl = true;
			speedModTimer = 0.0f;
			player2Immobile = false;
		}

	}
	else if (characterSelectedPlayer1 == 2) {
		CP_Image_Draw(labu, player1.x, player1.y, 100, 100, 255);
		if (CP_Input_KeyTriggered(KEY_E) && charges1 > 0) {
			player1SaboHunger = true;
			hungerSabotageTimer = 0.0f;
			player2Immobile = false;
		}
	}
	else if (characterSelectedPlayer1 == 3) {
		CP_Image_Draw(cube, player1.x, player1.y, 100, 100, 255);
		if (CP_Input_KeyTriggered(KEY_E) && charges1 > 0) {
			HungryCubeAbility = 1;  // Activate the ability
			spawnBurgersAroundCube(player1.x, player1.y, HungryCubeAbility);  // Spawn 6 burgers around the cube
			HungryCubeAbility = 0;
			player1cubeA = true;
			cubetimer = 0.0f;
			/*player2Immobile = false;*/
		}
	}
	else if (characterSelectedPlayer1 == 4) {
		CP_Image_Draw(racoon, player1.x, player1.y, 100, 100, 255);
		if (CP_Input_KeyTriggered(KEY_E) && charges1 > 0) {
			player2Immobile = true; // Immobilize Player 2
			immobilizationTimer = 0.0f;
		}
	}
	else if (characterSelectedPlayer1 == 5) {
		CP_Image_Draw(honey, player1.x, player1.y, 100, 100, 255);
		if (CP_Input_KeyTriggered(KEY_E) && charges1 > 0) {
			speed.x /= 3;
			player2hunger = true;
			immobilizationTimer1 = 0.0f;
			player2Immobile = false;
		}
	}

	// for labu ability sprite
	if (player1SaboHunger)
	{
		CP_Image_Draw(angry1, player1.x, player1.y - 20, 75, 75, 255);
	}

	if (player1cubeA)
	{
		CP_Image_Draw(activate, player1.x, player1.y, 100, 100, 255);//sprite
	}

	// for raccoons ability sprite
	if (player1Immobile)
	{
		CP_Image_Draw(chains, player1.x, player1.y, 100, 100, 255);
	}

	if (player1eat)
	{
		CP_Image_Draw(sparkles, player1.x+35, player1.y-50, 50, 50, 255);
	}

	if (!player1Immobile) {
		//player1 code
		if (CP_Input_KeyDown(KEY_W) && (player1.y > pRadius)) {
			player1.y -= speed.y;
		}
		if (CP_Input_KeyDown(KEY_A) && (player1.x > pRadius)) {
			player1.x -= speed.y;
		}
		if (CP_Input_KeyDown(KEY_S) && (player1.y < y - pRadius)) {
			player1.y += speed.y;
		}
		if (CP_Input_KeyDown(KEY_D) && (player1.x < x - pRadius)) {
			player1.x += speed.y;
		}
	}

	// Burger eating checking effects and stuff
	for (int i = 0; i < MAX_BURGERS; i++) {
		if (burgers[i].exists) {
			int result1 = burgerEaten(player1.x, player1.y, pRadius);
			if (result1 == 0) {
				if (bar.x < x * 80 / 100) {
					bar.x += x / 40;
					if (bar.x + x / 40 > x * 80 / 100) {
						bar.x = x * 80 / 100;
					}
				}
				regScore++;
				player1eat = true;
				if (bar.y < manabar_width) {
					bar.y = bar.y + manawidth;
					charges1 = (int)(bar.y / chargeWidth);
				}
				else {
					bar.y = manabar_width;
				}
			}
			else if (result1 == -1) {
				bar.x -= x/60;
				rotScore++;
			}
			else if (result1 == 1) {
				speed.x /= 2;
				goldScore++;
			}
		}
	}



	//HUNGER BAR THINGS, issue the bar can exceed the limit

	CP_Settings_Stroke(BGorange);
	CP_Settings_Fill(BGorange);
	CP_Graphics_DrawRect(x * 5 / 50, y / 20, x * 80 / 100, y / 20);
	CP_Settings_Fill(orange);//dynamic
	CP_Graphics_DrawRect(x * 5 / 50, y / 20, bar.x, y / 20);


	//mana bar things
	CP_Settings_Fill(BGblue);
	for (int i = 0; i < 6; i++) {
		CP_Graphics_DrawRect(x * 5 / 50 + i * chargeWidth, y * 2 / 20, chargeWidth, y / 40);
	}
	CP_Settings_Fill(blue); //dynamic
	CP_Graphics_DrawRect(x * 5 / 50, y*2 / 20, bar.y-manawidth, y / 40);

	//ability use things
	if (CP_Input_KeyTriggered(KEY_E) && charges1 > 0) {
		charges1--; // Use up one mana section
		bar.y -= chargeWidth;
		aScore++;
	}

	//mana maintenence
	if (bar.y < 0.1f) {
		bar.y = 0.0f;
	}

	//game ending condition
	if (bar.x < 0) {
		CP_Sound_StopGroup(CP_SOUND_GROUP_4);
		CP_Engine_SetNextGameState(soloExit_Init, soloExit_Update, soloExit_Exit);
		charges1 = 0;
	}

	//dont touch
	if (CP_Input_KeyDown(KEY_Q)) // allows a key to be an input 
	{
		CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit); //go back to main menu
		charges1 = 0;
	}

}

void Solo_Exit(void)
{
}
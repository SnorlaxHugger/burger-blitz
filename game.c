#include<cprocessing.h>
#include"mainmenu.h"
#include"burgers.h"
#include"exit.h"
#include "utils.h"
#include "characterSelect_1p.h"
#include "characterSelect_2p.h"
#include <stdbool.h>
#include <math.h>
#include <stdio.h>


CP_Image flee, labu, cube, racoon, honey;
CP_Image chains, wind, regburger, nightcap, angry1, angry2, activate, tornado,sparkles;
CP_Vector player1, player2, hbar, mbar, hspeed;
CP_Color blue, BGblue, orange, BGorange, green, red, yellow, grey, black, clear, white;
CP_Image background;

//blue n orange for mana n hunger
//orange n green for edible and rotten burger
//red n yellow for p1 n p2
//monochrome for admin stuff

//circle diameter, radius, and speed
float pDiameter = 140.0f, pRadius = 70.0f, pSpeed = 10.0f; //player

int charges1 = 0;
int charges2 = 0;
bool player2Immobile = false; // Indicates if Player 2 is immobilized
bool player1Immobile = false;

bool player2hunger = false; // Indicates if Player 2 is immobilized
bool player1hunger = false;

bool player1SpeedDbl = false; //for Mr Flee Ability
bool player2SpeedDbl = false;

bool player1SaboHunger = false; //for Labu Ability
bool player2SaboHunger = false;

bool player1cubeA = false; // for cube sprite
bool player2cubeA = false;

bool player1eat = false; // sprite for burger eaten
bool player2eat = false;

bool songPlayed = false;

int HungryCubeAbility = 0;

float speedModTimer = 0.0f;
float hungerSabotageTimer = 0.0f;
float cubetimer = 0.0f;
float immobilizationTimer = 0.0f; // Timer for immobilization duration
float immobilizationTimer1 = 0.0f;
float eatTimer = 0.0f;
const float immobilizationDuration = 2.0f;
const float abilityDuration = 5.0f;
const float abilityDuration2 = 2.0f;
const float eatduration = 0.5f;
int player1Score = 0;
int player2Score = 0;
float player1Speed;
float player2Speed;

CP_Sound GameMusic;

void Game_Init(void)
{
	CP_Settings_RectMode(CP_POSITION_CORNER);
	player1.x = (float)CP_System_GetWindowWidth() / 3; //might change this to spawn charaters randomly
	player1.y = (float)CP_System_GetWindowHeight() / 2;
	player2.x = (float)CP_System_GetWindowWidth() * 2 / 3;
	player2.y = (float)CP_System_GetWindowHeight() / 2;
	hbar.x = (float)CP_System_GetWindowWidth() * 39 / 100; //p1 hunger bar
	hbar.y = (float)CP_System_GetWindowWidth() * 39 / 100;
	hspeed.x = 10.0f; //hungerbar decrease speed (for p1)
	hspeed.y = 10.0f;
	mbar.x = 0; //p1 mana bar
	mbar.y = 0;
	player1Score = 0;
	player2Score = 0;
	player1Speed = pSpeed;
	player2Speed = pSpeed;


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


	initBurgers();
}




void Game_Update(void)
{

	if (!songPlayed) {
		CP_Sound_PlayAdvanced(GameMusic, 1.0f, 1.0f, TRUE, CP_SOUND_GROUP_4);
		songPlayed = true;
	}


	float x = (float)CP_System_GetWindowWidth();
	float y = (float)CP_System_GetWindowHeight();
	CP_Image_Draw(background, x / 2, y / 2, 1600.0f, 900.0f, 100);
	CP_Graphics_ClearBackground(CP_Color_Create(255, 255, 255, 50));
	float manabar_width = x * 18 / 50;
	float chargeWidth = manabar_width / 3;
	float manawidth = chargeWidth / 3;


	//speed and time things
	float telapsed = CP_System_GetDt();
	hspeed.x += 5.0f * telapsed;  // increase speed as game progresses
	hspeed.y += 5.0f * telapsed;
	hbar.x -= hspeed.x * telapsed;
	hbar.y -= hspeed.y * telapsed;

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
			hspeed.x = hspeed.y;
		}
	}
	if (player1hunger) {
		immobilizationTimer1 += telapsed; // Increase the timer
		CP_Image_Draw(nightcap, player2.x + 13, player2.y - 30, 120, 120, 255);
		CP_Image_Draw(regburger, player2.x + 20, player2.y + 25, 25, 25, 255);
		CP_Image_Draw(regburger, player2.x - 40, player2.y + 25, 25, 25, 255);
		if (immobilizationTimer1 >= immobilizationDuration) {
			player1hunger = false; // Release Player 2
			immobilizationTimer1 = 0.0f; // Reset timer
			hspeed.y = hspeed.x;
		}
	}

	if (player1SpeedDbl) { //Mr Flee Ability
		speedModTimer += telapsed;
		CP_Image_Draw(tornado, player1.x, player1.y, 150, 150, 255);//sprite
		if (speedModTimer >= abilityDuration) {
			player1SpeedDbl = false;
			player1Speed = false;
			speedModTimer = 0.0f;
			player1Speed = pSpeed;
		}
	}

	if (player2SpeedDbl) { //Mr Flee Ability
		speedModTimer += telapsed;
		CP_Image_Draw(tornado, player2.x, player2.y, 150, 150, 255); // sprite
		if (speedModTimer >= abilityDuration) {
			player2SpeedDbl = false;
			player2Speed = false;
			speedModTimer = 0.0f;
			player2Speed = pSpeed;
		}
	}

	if (player1SaboHunger) { //Labu Ability
		hungerSabotageTimer += telapsed;
		if (hungerSabotageTimer >= abilityDuration) {
			player1SaboHunger = false;
			player1hunger = false;
			hungerSabotageTimer = 0.0f;
			hspeed.y = hspeed.x;
		}
	}

	if (player2SaboHunger) { //Labu Ability
		hungerSabotageTimer += telapsed;
		if (hungerSabotageTimer >= abilityDuration) {
			player2SaboHunger = false;
			player2hunger = false;
			hungerSabotageTimer = 0.0f;
			hspeed.x = hspeed.y;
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


	if (!player1Immobile) {
		//player1 code
		if (CP_Input_KeyDown(KEY_W) && (player1.y > pRadius)) {
			player1.y -= player1Speed;
			if (AreCirclesIntersecting(player1.x, player1.y, pRadius, player2.x, player2.y, pRadius))
			{
				player1.y += player1Speed;
			}
		}
		if (CP_Input_KeyDown(KEY_A) && (player1.x > pRadius)) {
			player1.x -= player1Speed;
			if (AreCirclesIntersecting(player1.x, player1.y, pRadius, player2.x, player2.y, pRadius))
			{
				player1.x += player1Speed;
			}
		}
		if (CP_Input_KeyDown(KEY_S) && (player1.y < y - pRadius)) {
			player1.y += player1Speed;
			if (AreCirclesIntersecting(player1.x, player1.y, pRadius, player2.x, player2.y, pRadius))
			{
				player1.y -= player1Speed;
			}
		}
		if (CP_Input_KeyDown(KEY_D) && (player1.x < x - pRadius)) {
			player1.x += player1Speed;
			if (AreCirclesIntersecting(player1.x, player1.y, pRadius, player2.x, player2.y, pRadius))
			{
				player1.x -= player1Speed;
			}
		}
		if (CP_Input_KeyDown(KEY_E) && mbar.x >= x * 18 / 50) {
			mbar.x = 0;
			//ability(character[i]);
		}
	}

	//circle around player 1
	CP_Settings_Stroke(red);
	CP_Settings_Fill(clear);
	CP_Graphics_DrawCircle(player1.x, player1.y, pDiameter);

	if (characterSelectedPlayer1 == 1) {
		CP_Image_Draw(flee, player1.x, player1.y, 100, 100, 255);
		if (CP_Input_KeyTriggered(KEY_E) && charges1 > 0) {
			player1Speed = pSpeed * 2.0;
			player1SpeedDbl = true;
			speedModTimer = 0.0f;
			player2Immobile = false;
		}

	}
	else if (characterSelectedPlayer1 == 2) {
		CP_Image_Draw(labu, player1.x, player1.y, 100, 100, 255);
		if (CP_Input_KeyTriggered(KEY_E) && charges1 > 0) {
			hspeed.y *= 2;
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
			hspeed.x /= 3;
			player2hunger = true;
			immobilizationTimer1 = 0.0f;
			player2Immobile = false;
		}
	}

	if (characterSelectedPlayer2 == 1) {
		CP_Image_Draw(flee, player2.x, player2.y, 100, 100, 255);
		if (CP_Input_KeyTriggered(KEY_RIGHT_SHIFT) && charges2 > 0) {
			player2Speed = pSpeed * 2.0;
			player2SpeedDbl = true;
			speedModTimer = 0.0f;
			player1Immobile = false;
		}
	}
	else if (characterSelectedPlayer2 == 2) {
		CP_Image_Draw(labu, player2.x, player2.y, 100, 100, 255);
		if (CP_Input_KeyTriggered(KEY_RIGHT_SHIFT) && charges2 > 0) {
			hspeed.x *= 2;
			player2SaboHunger = true;
			hungerSabotageTimer = 0.0f;
			player1Immobile = false;
		}
	}
	else if (characterSelectedPlayer2 == 3) {
		CP_Image_Draw(cube, player2.x, player2.y, 100, 100, 255);
		if (CP_Input_KeyTriggered(KEY_RIGHT_SHIFT) && charges2 > 0) {
			HungryCubeAbility = 1;  // Activate the ability
			spawnBurgersAroundCube(player2.x, player2.y, HungryCubeAbility);  // Spawn 6 burgers around the cube
			HungryCubeAbility = 0;
			player2cubeA = true;
			cubetimer = 0.0f;
			/*player1Immobile = false;*/
		}
	}
	else if (characterSelectedPlayer2 == 4) {
		CP_Image_Draw(racoon, player2.x, player2.y, 100, 100, 255);
		if (CP_Input_KeyTriggered(KEY_RIGHT_SHIFT) && charges2 > 0) {
			player1Immobile = true; // Immobilize Player 2
			immobilizationTimer = 0.0f;
		}
	}
	else if (characterSelectedPlayer2 == 5) {
		CP_Image_Draw(honey, player2.x, player2.y, 100, 100, 255);
		if (CP_Input_KeyTriggered(KEY_RIGHT_SHIFT) && charges2 > 0) {
			hspeed.y /= 3;
			player1hunger = true;
			immobilizationTimer1 = 0.0f;
			player1Immobile = false;
		}
	}

	//circle around player 2
	CP_Settings_Stroke(yellow);
	CP_Settings_Fill(clear);
	CP_Graphics_DrawCircle(player2.x, player2.y, pDiameter);



	//player2 code
	if (!player2Immobile) {
		if (CP_Input_KeyDown(KEY_UP) && (player2.y > pRadius)) {
			player2.y -= player2Speed;
			if (AreCirclesIntersecting(player1.x, player1.y, pRadius, player2.x, player2.y, pRadius))
			{
				player2.y += player2Speed;
			}
		}
		if (CP_Input_KeyDown(KEY_LEFT) && (player2.x > pRadius)) {
			player2.x -= player2Speed;
			if (AreCirclesIntersecting(player1.x, player1.y, pRadius, player2.x, player2.y, pRadius))
			{
				player2.x += player2Speed;
			}
		}
		if (CP_Input_KeyDown(KEY_DOWN) && (player2.y < y - pRadius)) {
			player2.y += player2Speed;
			if (AreCirclesIntersecting(player1.x, player1.y, pRadius, player2.x, player2.y, pRadius))
			{
				player2.y -= player2Speed;
			}
		}
		if (CP_Input_KeyDown(KEY_RIGHT) && (player2.x < x - pRadius)) {
			player2.x += player2Speed;
			if (AreCirclesIntersecting(player1.x, player1.y, pRadius, player2.x, player2.y, pRadius))
			{
				player2.x -= player2Speed;
			}
		}
		if (CP_Input_KeyDown(KEY_RIGHT_SHIFT) && mbar.y >= x * 18 / 50) {//if mana more than or equal to 1 charge
			mbar.y = 0;
			//ability(character[i]);
		}
	}

	// for labu ability sprite
	if (player1SaboHunger)
	{
		CP_Image_Draw(angry1, player1.x, player1.y - 20, 75, 75, 255);
	}

	if (player2SaboHunger)
	{
		CP_Image_Draw(angry1, player2.x, player2.y - 20, 75, 75, 255);
	}

	if (player1cubeA)
	{
		CP_Image_Draw(activate, player1.x, player1.y, 100, 100, 255);//sprite
	}

	if (player2cubeA)
	{
		CP_Image_Draw(activate, player2.x, player2.y, 100, 100, 255);//sprite
	}

	// for raccoons ability sprite
	if (player1Immobile)
	{
		CP_Image_Draw(chains, player1.x, player1.y, 100, 100, 255);
	}
	if (player2Immobile)
	{
		CP_Image_Draw(chains, player2.x, player2.y, 100, 100, 255);
	}

	if (player1eat)
	{
		CP_Image_Draw(sparkles, player1.x+35, player1.y-50, 50, 50, 255);
	}

	if (player2eat)
	{
		CP_Image_Draw(sparkles, player2.x+35, player2.y-50, 50, 50, 255);
	}


	// Burger eating checking effects and stuff
	for (int i = 0; i < MAX_BURGERS; i++) {
		if (burgers[i].exists) {
			int result1 = burgerEaten(player1.x, player1.y, pRadius);
			if (result1 == 0) {
				if (hbar.x < x * 38 / 100) {
					hbar.x += x / 50;
					if (hbar.x + x / 50 > x * 38 / 100) {
						hbar.x = x * 38 / 100;
					}
				}
				player1Score++;
				player1eat = true;
				if (mbar.x < manabar_width) {
					mbar.x += manawidth;
					if (mbar.x == chargeWidth) {
						charges1++;
					}
				}
			}
			else if (result1 == -1) {
				hbar.x -= 50.0f;
			}
			else if (result1 == 1) {
				hspeed.x /= 2;
			}

			int result2 = burgerEaten(player2.x, player2.y, pRadius);
			if (result2 == 0) {
				if (hbar.y < x * 38 / 100) {
					hbar.y += x / 50;
					if (hbar.y + x / 50 > x * 38 / 100) {
						hbar.y = x * 38 / 100;
					}
				}
				player2Score++;
				player2eat = true;
				if (mbar.y < manabar_width) {
					mbar.y += manawidth;
					if (mbar.y == chargeWidth) {
						charges2++;
					}
				}
			}
			else if (result2 == -1) {
				hbar.y -= 50.0f;
			}
			else if (result2 == 1) {
				hspeed.y /= 2;
			}
		}
	}



	//HUNGER BAR THINGS, issue the bar can exceed the limit

	CP_Settings_Stroke(BGorange);
	CP_Settings_Fill(BGorange);
	CP_Graphics_DrawRect(x * 5 / 50, y / 20, x * 39 / 100, y / 20); //P1
	CP_Graphics_DrawRect(x * 45 / 50, y / 20, -x * 39 / 100, y / 20); //P2
	CP_Settings_Fill(orange);//dynamic
	CP_Graphics_DrawRect(x * 5 / 50, y / 20, hbar.x, y / 20); //P1
	CP_Graphics_DrawRect(x * 45 / 50, y / 20, -hbar.y, y / 20); //P2

	//mana bar things
	CP_Settings_Fill(BGblue);
	CP_Graphics_DrawRect(x * 5 / 50, y*2 / 20, chargeWidth, y / 40); //P1
	CP_Graphics_DrawRect(x * 5 / 50 + chargeWidth, y*2 / 20, chargeWidth, y / 40); //P1
	CP_Graphics_DrawRect(x * 5 / 50 + 2 * chargeWidth, y*2 / 20, chargeWidth, y / 40); //P1
	CP_Graphics_DrawRect(x * 45 / 50, y*2 / 20, -chargeWidth, y / 40); //P2
	CP_Graphics_DrawRect(x * 45 / 50 - chargeWidth, y*2 / 20, -chargeWidth, y / 40); //P2
	CP_Graphics_DrawRect(x * 45 / 50 - 2 * chargeWidth, y*2 / 20, -chargeWidth, y / 40); //P2
	CP_Settings_Fill(blue); //dynamic
	CP_Graphics_DrawRect(x * 5 / 50, y*2 / 20, mbar.x, y / 40);
	CP_Graphics_DrawRect(x * 45 / 50, y*2 / 20, -mbar.y, y / 40);

	


	if (CP_Input_KeyTriggered(KEY_E) && charges1 > 0) {
		charges1--; // Use up one mana section
		mbar.x -= chargeWidth;
	}

	if (CP_Input_KeyTriggered(KEY_RIGHT_SHIFT) && charges2 > 0) {
		charges2--; // Use up one mana section
		mbar.y -= chargeWidth;
	}


	/*
	int manaSections = 6;
	float manaSectionWidth = manabar_width / manaSections;
	float remainingManaWidthP1 = manaUsesP1 * manaSectionWidth / 3; // Remaining width for Player 1
	float remainingManaWidthP2 = manaUsesP2 * manaSectionWidth / 3; // Remaining width for Player 2

	CP_Settings_Fill(CP_Color_Create(69, 128, 254, 225));
	for (int i = 0; i < manaSections; i++) {
		if (i < manaUsesP1) {
			CP_Settings_Fill(CP_Color_Create(11, 0, 195, 180)); // Filled section color
		}
		else {
			CP_Settings_Fill(CP_Color_Create(69, 128, 254, 225)); // Empty section color
		}
		CP_Graphics_DrawRect(hungerbar1.x + i * manaSectionWidth, y / 10, manaSectionWidth - 2, y / 40);
	}

	// Draw mana bar for Player 2
	for (int i = 0; i < manaSections; i++) {
		if (i < manaUsesP2) {
			CP_Settings_Fill(CP_Color_Create(11, 0, 195, 180)); // Filled section color
		}
		else {
			CP_Settings_Fill(CP_Color_Create(69, 128, 254, 225)); // Empty section color
		}
		CP_Graphics_DrawRect(hungerbar2.x - i * manaSectionWidth, y / 10, -manaSectionWidth + 2, y / 40);
	}
	*/
	CP_Settings_Stroke(black);
	CP_Settings_Fill(white);
	CP_Graphics_DrawCircle(100.0f, 80.0f, pDiameter);

	CP_Settings_Stroke(black);
	CP_Settings_Fill(white);
	CP_Graphics_DrawCircle(1500.0f, 80.0f, pDiameter);

	if (characterSelectedPlayer1 == 1) {
		CP_Image_Draw(flee, 100.0f, 80.0f, 100, 100, 255);

	}
	else if (characterSelectedPlayer1 == 2) {
		CP_Image_Draw(labu, 100.0f, 80.0f, 100, 100, 255);
		}
	
	else if (characterSelectedPlayer1 == 3) {
		CP_Image_Draw(cube, 100.0f, 80.0f, 100, 100, 255);
	}
	else if (characterSelectedPlayer1 == 4) {
		CP_Image_Draw(racoon, 100.0f, 80.0f, 100, 100, 255);
	}
	else if (characterSelectedPlayer1 == 5) {
		CP_Image_Draw(honey, 100.0f, 80.0f, 100, 100, 255);
	}

	if (characterSelectedPlayer2 == 1) {
		CP_Image_Draw(flee, 1500.0f, 80.0f, 100, 100, 255);
	}
	else if (characterSelectedPlayer2 == 2) {
		CP_Image_Draw(labu, 1500.0f, 80.0f, 100, 100, 255);
	}
	else if (characterSelectedPlayer2 == 3) {
		CP_Image_Draw(cube, 1500.0f, 80.0f, 100, 100, 255);
	}
	else if (characterSelectedPlayer2 == 4) {
		CP_Image_Draw(racoon, 1500.0f, 80.0f, 100, 100, 255);
	}
	else if (characterSelectedPlayer2 == 5) {
		CP_Image_Draw(honey, 1500.0f, 80.0f, 100, 100, 255);
	}

	//game ending condition
	if (hbar.x < 0 || hbar.y < 0) {
		CP_Sound_StopGroup(CP_SOUND_GROUP_4);
		CP_Engine_SetNextGameState(End_Init, End_Update, End_Exit);
		charges1 = 0;
		charges2 = 0;
	}

	//dont touch
	if (CP_Input_KeyDown(KEY_Q)) // allows a key to be an input 
	{
		CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit); //go back to main menu
		charges1 = 0;
		charges2 = 0;
	}

}

void Game_Exit(void)
{
}
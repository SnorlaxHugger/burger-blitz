#include "cprocessing.h"
#include <windows.h>
#include <stdbool.h>
#include "game.h"
#include "utils.h"
#include "characterSelect_1p.h"
#include "characterSelect_2p.h"
#include "solo.h"


CP_Font myFont;
float textSize;
float mouseX;
float mouseY;
int countdown;
char snum[5];
float last_time = 0;
CP_Image background;
CP_Sound countdownSound;
bool soundPlayed;




void Countdown_Init(void)
{   
    countdown = 4;
    soundPlayed = false;
    myFont = CP_Font_Load("Assets/Exo2-Regular.ttf");
    textSize = 100.0f;
    CP_Settings_TextSize(textSize);
    background = CP_Image_Load("./Assets/background.png");
    countdownSound = CP_Sound_Load("./Assets/Countdown.mp3");
}

void Countdown_Update(void)
{

    float x = (float)CP_System_GetWindowWidth();
    float y = (float)CP_System_GetWindowHeight();
    // Clear the background
    CP_Image_Draw(background, x / 2, y / 2, 1600.0f, 900.0f, 100);
    CP_Graphics_ClearBackground(CP_Color_Create(255, 255, 255, 50));

    // Set the rectangle drawing mode to CENTER
    CP_Settings_RectMode(CP_POSITION_CENTER);


    itoa(countdown, snum, 10);
    if (countdown > 0) {
        CP_Font_DrawText(snum, x / 2, y / 2);
    }
    else {
        CP_Font_DrawText("GO!", x / 2, y / 2);
    }


    if (CP_System_GetSeconds() - last_time >= 1.0f) {
        last_time = CP_System_GetSeconds();
        countdown--;


        //if (countdown < 0) {
        //    countdown = 0;
        //}


        if (countdown == -1 ) {
            if (PlayerSelectedMode == 1) {
                CP_Sound_StopGroup(CP_SOUND_GROUP_3);
                CP_Engine_SetNextGameState(Solo_Init, Solo_Update, Solo_Exit);
            }
            else {
                CP_Sound_StopGroup(CP_SOUND_GROUP_3);
                CP_Engine_SetNextGameState(Game_Init, Game_Update, Game_Exit);
            }
        }

    }

    if (!soundPlayed && countdown > 0) {
        CP_Sound_PlayAdvanced(countdownSound, 0.5f, 1.0f, FALSE, CP_SOUND_GROUP_3);
        soundPlayed = true;
    }



}



void Countdown_Exit(void)
{

}
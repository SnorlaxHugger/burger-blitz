#include "stats.h"
#include"cprocessing.h"
#include"game.h"
#include <stdio.h>
#include"exit.h"

CP_Image paper, p1, p2;
static int mins = 0;
static int secs = 0;
static int ms = 0;

void Stats_SetTime(float elapsed_time)
{
    mins = (int)elapsed_time / 60;
    secs = (int)elapsed_time % 60;
    ms = (int)((elapsed_time - (int)elapsed_time) * 1000);
}

void Stats_GetFormattedTime(char* buffer, size_t buffer_size)
{
    sprintf_s(buffer, buffer_size, "%02dm %02d.%03ds", mins, secs, ms);
}

void Stats_Init(void) {
    paper = CP_Image_Load("Assets/paper.png");
    p1= CP_Image_Load("Assets/Player1_Icon.png");
    p2 = CP_Image_Load("Assets/Player2_Icon.png");
    CP_Settings_ImageMode(CP_POSITION_CENTER);
    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Settings_Fill(CP_Color_Create(255, 255, 255, 240));
    CP_Graphics_DrawRect(800.0f, 350.0f, 1500.0f, 680.0f);
    //CP_Image_Draw(paper, 800.0f, 350.0f, 1500.0f, 680.0f, 240);
    CP_Settings_Fill(CP_Color_Create(0, 0, 0, 230));

    CP_Settings_TextSize(100.0f);
    char scoreText1[100];
    char scoreText1b[100];
    char scoreText1c[100];
    char scoreText1d[100];
    char scoreText1e[100];


    char scoreText2[100];
    char scoreText2b[100];
    char scoreText2c[100];
    char scoreText2d[100];
    char scoreText2e[100];


    char scoreText3[100];
    char scoreText3b[100];
    char scoreText3c[100];
    char scoreText3d[100];
    char scoreText3e[100];


    sprintf_s(scoreText1, sizeof(scoreText1), "%d", Tscore1);
    sprintf_s(scoreText1b, sizeof(scoreText1b), "%d", regScore1 / 2);
    sprintf_s(scoreText1c, sizeof(scoreText1c), "%d", rotScore1);
    sprintf_s(scoreText1d, sizeof(scoreText1d), "%d", goldScore1 / 5);
    sprintf_s(scoreText1e, sizeof(scoreText1e), "%d", aScore1);

    sprintf_s(scoreText2, sizeof(scoreText2), "%d", Tscore2);
    sprintf_s(scoreText2b, sizeof(scoreText2b), "%d", regScore2 / 2);
    sprintf_s(scoreText2c, sizeof(scoreText2c), "%d", rotScore2);
    sprintf_s(scoreText2d, sizeof(scoreText2d), "%d", goldScore2 / 5);
    sprintf_s(scoreText2e, sizeof(scoreText2e), "%d", aScore2);

    sprintf_s(scoreText3, sizeof(scoreText3), "Total Score:");
    sprintf_s(scoreText3b, sizeof(scoreText3b), "Regular Burgers:");
    sprintf_s(scoreText3c, sizeof(scoreText3c), "Rotten Burgers:");
    sprintf_s(scoreText3d, sizeof(scoreText3d), "Golden Burgers:");
    sprintf_s(scoreText3e, sizeof(scoreText3e), "Ability activated:");

    CP_Font_DrawText(scoreText3, 100, 220);
    CP_Font_DrawText(scoreText3b, 100, 320);
    CP_Font_DrawText(scoreText3c, 100, 420);
    CP_Font_DrawText(scoreText3d, 100, 520);
    CP_Font_DrawText(scoreText3e, 100, 620);

    CP_Image_Draw(p1, 1000, 80, 100, 50, 255);
    CP_Image_Draw(p2, 1300, 80, 100, 50, 255);

    CP_Font_DrawText(scoreText1, 980, 220);
    CP_Font_DrawText(scoreText1b, 980, 320);
    CP_Font_DrawText(scoreText1c, 980, 420);
    CP_Font_DrawText(scoreText1d, 980, 520);
    CP_Font_DrawText(scoreText1e, 980, 620);

    CP_Font_DrawText(scoreText2, 1280, 220);
    CP_Font_DrawText(scoreText2b, 1280, 320);
    CP_Font_DrawText(scoreText2c, 1280, 420);
    CP_Font_DrawText(scoreText2d, 1280, 520);
    CP_Font_DrawText(scoreText2e, 1280, 620);

}
void Stats_Update(void) {
    if (CP_Input_MouseReleased(MOUSE_BUTTON_LEFT))
    {
        CP_Engine_SetNextGameState(End_Init, End_Update, End_Exit);
    }
}

void Stats_Exit(void) {

}
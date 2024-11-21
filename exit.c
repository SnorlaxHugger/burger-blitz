#include "cprocessing.h"
#include "utils.h"
#include "mainmenu.h"
#include "game.h"
#include <stdio.h>
#include "characterSelect_1p.h"
#include "countdown.h"

CP_Font myFont;
float textSize;
CP_Image flee, labu, cube, racoon, honey;
CP_Image end, background, replayimage, home;
CP_Vector hbar;

void End_Init(void)
{
    CP_System_SetWindowSize(1600, 900);
    myFont = CP_Font_Load("Assets/Exo2-Regular.ttf");
    textSize = 60.0f;
    CP_Settings_TextSize(textSize);
    CP_Settings_ImageMode(CP_POSITION_CENTER);
    end = CP_Image_Load("./Assets/end.png");
    replayimage = CP_Image_Load("./Assets/replay.png");
    background = CP_Image_Load("./Assets/background.png");
    home = CP_Image_Load("./Assets/home.png");
    //load the charaters
    flee = CP_Image_Load("Assets/MrFlee.png");
    labu = CP_Image_Load("Assets/LABUMEOW.png");
    cube = CP_Image_Load("Assets/HungryCube.png");
    racoon = CP_Image_Load("Assets/Racoon.png");
    honey = CP_Image_Load("Assets/HoneyBear.png");
}

void End_Update(void)
{
    int width = CP_System_GetWindowWidth();
    int height = CP_System_GetWindowHeight();

    CP_Image_Draw(background, width / 2, height / 2, 1600.0f, 900.0f, 100);
    CP_Graphics_ClearBackground(CP_Color_Create(255, 255, 255, 100));


    CP_Image_Draw(end, width / 2, 400, 1200.0f, 800.0f, 255);


    CP_Vector mainmenu, replay, homeloc, replayloc;
    mainmenu = CP_Vector_Set(900.0f, 675.0f);

    CP_Settings_Fill(CP_Color_Create(253, 135, 19, 255));
    CP_Graphics_DrawCircle(mainmenu.x, mainmenu.y, 150.0f);
    CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
    CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255));
    CP_Image_Draw(home, mainmenu.x, mainmenu.y, 100.0f, 100.0f, 255);

    replay = CP_Vector_Set(650.0f, 675.0f);

    CP_Settings_Fill(CP_Color_Create(253, 135, 19, 255));
    CP_Graphics_DrawCircle(replay.x, replay.y, 150.0f);
    CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
    CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255));
    CP_Image_Draw(replayimage, replay.x, replay.y, 100.0f, 100.0f, 255);

    char scoreText1[100];
    char timeText[100];
    CP_Settings_TextSize(60.0f);
    sprintf_s(scoreText1, sizeof(scoreText1), "Time Survived:");
    CP_Settings_TextSize(200.0f);
    sprintf_s(timeText, sizeof(timeText), "%02d:%02d:%03d", mins, secs, ms);

    CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));

    CP_Font_DrawText(scoreText1, 400, 400);
    CP_Font_DrawText(timeText, 400, 600);
    CP_Font_DrawText("WINNER", 910, 300);
    CP_Vector imageloc;
    imageloc = CP_Vector_Set(1000.0f, 450.0f);
    if (hbar.x > hbar.y) {
        if (characterSelectedPlayer1 == 1) {
            CP_Image_Draw(flee, imageloc.x, imageloc.y, 300, 300, 255);
        }
        else if (characterSelectedPlayer1 == 2) {
            CP_Image_Draw(labu, imageloc.x, imageloc.y, 300, 300, 255);
        }
        else if (characterSelectedPlayer1 == 3) {
            CP_Image_Draw(cube, imageloc.x, imageloc.y, 200, 200, 255);
        }
        else if (characterSelectedPlayer1 == 4) {
            CP_Image_Draw(racoon, imageloc.x, imageloc.y, 300, 300, 255);
        }
        else if (characterSelectedPlayer1 == 5) {
            CP_Image_Draw(honey, imageloc.x, imageloc.y, 300, 300, 255);
        }
    }
    else if (hbar.y > hbar.x) {
        if (characterSelectedPlayer2 == 1) {
            CP_Image_Draw(flee, imageloc.x, imageloc.y, 300, 300, 255);
        }
        else if (characterSelectedPlayer2 == 2) {
            CP_Image_Draw(labu, imageloc.x, imageloc.y, 300, 300, 255);
        }
        else if (characterSelectedPlayer2 == 3) {
            CP_Image_Draw(cube, imageloc.x, imageloc.y, 200, 200, 255);
        }
        else if (characterSelectedPlayer2 == 4) {
            CP_Image_Draw(racoon, imageloc.x, imageloc.y, 300, 300, 255);
        }
        else if (characterSelectedPlayer2 == 5) {
            CP_Image_Draw(honey, imageloc.x, imageloc.y, 300, 300, 255);
        }
    }


    float mouseX = CP_Input_GetMouseX();
    float mouseY = CP_Input_GetMouseY();

    /* i wanted to make something where if you hover over the character image, the respective stats show up.
    * the code for that is done alr. j need formatting
    if (IsAreaClicked(honeyButtonX, honeyButtonY, buttonWidth, buttonHeight, mouseX, mouseY) == 1) {
        if (selectedPlayer1 == NotSelected) {
            CP_Settings_Stroke(CP_Color_Create(255, 0, 0, 255));  // Red border for Player 1 hover
            CP_Graphics_DrawRect(honeyButtonX, honeyButtonY, buttonWidth, buttonHeight);
        }
    }
    */
    if (CP_Input_MouseReleased(MOUSE_BUTTON_LEFT))
    {

        if (IsAreaClicked(mainmenu.x, mainmenu.y, 300, 200, mouseX, mouseY))
        {
            CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
        }
        else if (IsAreaClicked(replay.x, replay.y, 300, 200, mouseX, mouseY))
        {
            CP_Engine_SetNextGameState(Countdown_Init, Countdown_Update, Countdown_Exit);
        }
    }
    else
    {
    }
}

void End_Exit(void)
{
    CP_Image_Free(&end);
    CP_Image_Free(&replayimage);
    CP_Image_Free(&background);
    CP_Image_Free(&home);
}
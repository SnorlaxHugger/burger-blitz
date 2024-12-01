#include "cprocessing.h"
#include "utils.h"
#include "mainmenu.h"
#include "game.h"
#include "mode.h"
#include "HowToPlay.h"
#include "HowToPlayGamePlay.h"
#include <stdbool.h>


CP_Font myFont;
float textSize;
CP_Image mainmenu = NULL;
CP_Sound backgroundMusic;
CP_Sound hoverSound;
int soundon = 0;

void Main_Menu_Init(void)
{
    CP_System_SetWindowSize(1600, 900);
    myFont = CP_Font_Load("Assets/Exo2-Regular.ttf");
    textSize = 70.0f;
    CP_Settings_TextSize(textSize);
    mainmenu = CP_Image_Load("./Assets/logo-removebg-preview.png");
    backgroundMusic = CP_Sound_Load("./Assets/Fuzzy_Burger_Place.mp3");
    hoverSound = CP_Sound_Load("Assets/Bite.mp3");
    if (soundon==0)
    {
        CP_Sound_PlayAdvanced(backgroundMusic, 0.5f, 1.0f, TRUE, CP_SOUND_GROUP_2);
    }
}

void Main_Menu_Update(void)
{
    CP_Graphics_ClearBackground(CP_Color_Create(91, 160, 236, 255));
    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Settings_Fill(CP_Color_Create(235, 221, 2, 255));
    CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255));
    CP_Graphics_DrawRectAdvanced(800.0f, 290.0f, 450.0f, 90.0f, 0.0f, 20.0f);

    CP_Graphics_ClearBackground(CP_Color_Create(91, 160, 236, 255));
    int width = CP_System_GetWindowWidth();
    int height = CP_System_GetWindowHeight();
    CP_Image_Draw(mainmenu, width / 2, height / 4, 800.0f, 350.0f, 255);


    CP_Vector playposition, exitposition, howtoplayposition;
    playposition = CP_Vector_Set(800.0f, 410.0f);

    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Settings_Fill(CP_Color_Create(254, 166, 68, 255));
    CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255));
    CP_Graphics_DrawRectAdvanced(playposition.x, playposition.y, 450.0f, 90.0f, 0.0f, 20.0f);
    CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
    CP_Font_DrawText("Start Game", playposition.x-130, playposition.y + 20);

    howtoplayposition = CP_Vector_Set(800.0f, 530.0f);
    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Settings_Fill(CP_Color_Create(124, 103, 209, 255));
    CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255));
    CP_Graphics_DrawRectAdvanced(howtoplayposition.x, howtoplayposition.y, 450.0f, 90.0f, 0.0f, 20.0f);
    CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
    CP_Font_DrawText("How To Play", howtoplayposition.x - 160, howtoplayposition.y + 20);

    exitposition = CP_Vector_Set(800.0f, 650.0f);
    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Settings_Fill(CP_Color_Create(97, 234, 68, 255));
    CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255));
    CP_Graphics_DrawRectAdvanced(exitposition.x, exitposition.y, 450.0f, 90.0f, 0.0f, 20.0f);
    CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
    CP_Font_DrawText("Quit Game", exitposition.x-130, exitposition.y + 20);


    float mouseX = CP_Input_GetMouseX();
    float mouseY = CP_Input_GetMouseY();


    if (IsAreaClicked(playposition.x, playposition.y, 300, 200, mouseX, mouseY))
    {
        CP_Settings_Stroke(CP_Color_Create(218, 59, 190, 255)); //hover
        CP_Settings_Fill(CP_Color_Create(0, 0, 0, 0));
        CP_Graphics_DrawRectAdvanced(playposition.x, playposition.y, 440.0f, 80.0f, 0.0f, 20.0f);
        if (CP_Input_MouseReleased(MOUSE_BUTTON_LEFT)) {
            CP_Sound_Play(hoverSound);
            CP_Engine_SetNextGameState(Mode_Init, Mode_Update, Mode_Exit);
            soundon = 0;
        }
    }

    if (IsAreaClicked(exitposition.x, exitposition.y, 300, 200, mouseX, mouseY))
    {
        CP_Settings_Stroke(CP_Color_Create(218, 59, 190, 255)); //hover
        CP_Settings_Fill(CP_Color_Create(0, 0, 0, 0));
        CP_Graphics_DrawRectAdvanced(exitposition.x, exitposition.y, 440.0f, 80.0f, 0.0f, 20.0f);
        if (CP_Input_MouseReleased(MOUSE_BUTTON_LEFT)) {
            CP_Sound_Play(hoverSound);
            CP_Engine_Terminate();
        }
    }

    if (IsAreaClicked(howtoplayposition.x, howtoplayposition.y, 300, 200, mouseX, mouseY))
    {
        CP_Settings_Stroke(CP_Color_Create(218, 59, 190, 255)); //hover
        CP_Settings_Fill(CP_Color_Create(0, 0, 0, 0));
        CP_Graphics_DrawRectAdvanced(howtoplayposition.x, howtoplayposition.y, 440.0f, 80.0f, 0.0f, 20.0f);
        if (CP_Input_MouseReleased(MOUSE_BUTTON_LEFT)) {
            CP_Sound_Play(hoverSound);
            CP_Engine_SetNextGameState(HowToPlayGamePlay_Init, HowToPlayGamePlay_Update, HowToPlayGamePlay_Exit);
            soundon = 1;
        }
    }
}

void Main_Menu_Exit(void)
{
    CP_Image_Free(&mainmenu);
}
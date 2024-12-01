#include"cprocessing.h"
#include "mainmenu.h"

CP_Image logo;
float time = 0.0f;
float visTime = 5.0f;

void intro_init(void) {
    CP_Graphics_ClearBackground(CP_Color_Create(0, 0, 0, 255));
    logo = CP_Image_Load("./Assets/DigiPen_BLACK.png");
}

void intro_update(void) {
    int width = CP_System_GetWindowWidth();
    int height = CP_System_GetWindowHeight();
    CP_Graphics_ClearBackground(CP_Color_Create(0, 0, 0, 255));

    time += CP_System_GetDt();
    float ratio = time / visTime;
    if (ratio > 1.0f) ratio = 1.0f;

    int alpha = (int)(ratio * 255);
    float scaleX = 1400.0f * ratio;
    float scaleY = 800.0f * ratio;
    CP_Settings_ImageMode(CP_POSITION_CENTER);
    CP_Image_Draw(logo, width / 2, height / 2, scaleX, scaleY, alpha);

    if (time >= visTime) {
        CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
    }
}

void intro_exit(void) {

}
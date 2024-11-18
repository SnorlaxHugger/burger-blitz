#include "cprocessing.h"
#include "game.h"
#include "utils.h"
#include "characterSelect_1p.h"

CP_Font myFont;
CP_Image MrFlee;
CP_Image LabuMeow;
CP_Image HungryCube;
CP_Image Racoon;
CP_Image HoneyBear;
CP_Image MrFleeInfo;
CP_Image LabuInfo;
CP_Image HungryInfo;
CP_Image RacoonInfo;
CP_Image HoneyInfo;
CP_Image Player1;
CP_Image Player2;
float textSize;
float mouseX;
float mouseY;
float FleeButtonX;
float FleeButtonY;
float LabuButtonX;
float LabuButtonY;
float hungryButtonX;
float hungryButtonY;
float racoonButtonX;
float racoonButtonY;
float honeyButtonX;
float honeyButtonY;
int selectedPlayer1;
int selectedPlayer2;
int characterSelectedPlayer1;
int characterSelectedPlayer2;
CP_Sound backgroundMusic;

enum Character_Player {
    MrFlee1 = 1,
    LabuMeow2,
    HungryCube3,
    Racoon4,
    HoneyBear5
};

enum HasPlayerSelected {
    NotSelected,
    Selected
};

void Character1_Init(void)
{
    myFont = CP_Font_Load("Assets/Exo2-Regular.ttf");
    textSize = 80.0f;
    CP_Settings_TextSize(textSize);
    MrFlee = CP_Image_Load("./Assets/MrFlee.png");
    LabuMeow = CP_Image_Load("./Assets/LABUMEOW.png");
    HungryCube = CP_Image_Load("./Assets/HungryCube.png");
    Racoon = CP_Image_Load("./Assets/Racoon.png");
    HoneyBear = CP_Image_Load("./Assets/HoneyBear.png");
    MrFleeInfo = CP_Image_Load("./Assets/MrFleeInfo.png");
    LabuInfo = CP_Image_Load("./Assets/LabuInfo.png");
    HungryInfo = CP_Image_Load("./Assets/HungryCubeInfo.png");
    RacoonInfo = CP_Image_Load("./Assets/RacoonInfo.png");
    HoneyInfo = CP_Image_Load("./Assets/HoneyInfo.png");
    Player1 = CP_Image_Load("./Assets/Player1_Icon.png");
    Player2 = CP_Image_Load("./Assets/Player2_Icon.png");
    selectedPlayer1 = NotSelected;
    selectedPlayer2 = NotSelected;
    backgroundMusic = CP_Sound_Load("./Assets/Fuzzy_Burger_Place.mp3");

}

void drawBorder(void) {

    float buttonWidth = 300;
    float buttonHeight = 205;

    CP_Settings_Stroke(CP_Color_Create(255, 0, 0, 255));  // Red border for Player 1 hover
    CP_Graphics_DrawRect(FleeButtonX, FleeButtonY, buttonWidth, buttonHeight);
    CP_Image_Draw(MrFlee, 1000, 150, 205, 205, 255);  // Redraw image when hovering
    CP_Image_Draw(Player1, 1100, 30, 100, 100, 255);
    CP_Image_Draw(MrFleeInfo, 400, 500, 600, 600, 255);

}

void Character1_Update(void)


{
    {
        // Detects Mouse Positioning
        mouseX = CP_Input_GetMouseX();
        mouseY = CP_Input_GetMouseY();

        CP_Graphics_ClearBackground(CP_Color_Create(118, 208, 245, 255));

        // Set the rectangle drawing mode to CENTER
        CP_Settings_RectMode(CP_POSITION_CENTER);

        // Set default colors
        CP_Color white = CP_Color_Create(255, 255, 255, 255);
        CP_Color black = CP_Color_Create(0, 0, 0, 255);
        CP_Settings_Fill(white);

        // Character button dimensions
        float buttonWidth = 300;
        float buttonHeight = 205;

        // 1. Flee Button
        FleeButtonX = 1000;
        FleeButtonY = 150;

        if (characterSelectedPlayer1 == Selected) {
            CP_Settings_Stroke(CP_Color_Create(255, 0, 0, 255));  // Red border for Player 1's selected character
        }
        else if (characterSelectedPlayer2 == Selected) {
            CP_Settings_Stroke(CP_Color_Create(55, 141, 254, 255));  // Blue border for Player 2's selected character
        }
        else {
            CP_Settings_Stroke(black);  // Default black border for unselected characters
        }

        CP_Graphics_DrawRect(FleeButtonX, FleeButtonY, buttonWidth, buttonHeight);
        CP_Image_Draw(MrFlee, 1000, 150, 205, 205, 255);  // Redraw the image inside the button

        if (IsAreaClicked(FleeButtonX, FleeButtonY, buttonWidth, buttonHeight, mouseX, mouseY) == 1) {
            if (selectedPlayer1 == NotSelected) {
                //CP_Settings_Stroke(CP_Color_Create(255, 0, 0, 255));  // Red border for Player 1 hover
                //CP_Graphics_DrawRect(FleeButtonX, FleeButtonY, buttonWidth, buttonHeight);
                //CP_Image_Draw(MrFlee, 1000, 150, 205, 205, 255);  // Redraw image when hovering
                //CP_Image_Draw(Player1, 1100, 30, 100, 100, 255);
                //CP_Image_Draw(MrFleeInfo, 400, 500, 600, 600, 255);
                drawBorder();
                if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
                    selectedPlayer1 = Selected;
                    characterSelectedPlayer1 = MrFlee1;  // Assign Flee (ID = 1) to Player 1
                }
            }
            else if (selectedPlayer2 == NotSelected && characterSelectedPlayer1 != MrFlee1) {
                CP_Settings_Stroke(CP_Color_Create(55, 141, 254, 255));  // Blue border for Player 2 hover
                CP_Graphics_DrawRect(FleeButtonX, FleeButtonY, buttonWidth, buttonHeight);
                CP_Image_Draw(MrFlee, 1000, 150, 205, 205, 255);  // Redraw image when hovering
                CP_Image_Draw(Player2, 1100, 30, 100, 100, 255);
                CP_Image_Draw(MrFleeInfo, 400, 500, 600, 600, 255);
                if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
                    selectedPlayer2 = Selected;
                    characterSelectedPlayer2 = MrFlee1;  // Assign Flee (ID = 1) to Player 2
                }
            }
        }

        // 2. Labu Button
        LabuButtonX = 1400;
        LabuButtonY = 150;

        if (characterSelectedPlayer1 == LabuMeow2) {
            CP_Settings_Stroke(CP_Color_Create(255, 0, 0, 255));  // Red border for Player 1's selected character
        }
        else if (characterSelectedPlayer2 == LabuMeow2) {
            CP_Settings_Stroke(CP_Color_Create(55, 141, 254, 255));  // Blue border for Player 2's selected character
        }
        else {
            CP_Settings_Stroke(black);  // Default black border
        }

        CP_Graphics_DrawRect(LabuButtonX, LabuButtonY, buttonWidth, buttonHeight);
        CP_Image_Draw(LabuMeow, 1410, 150, 200, 200, 255);  // Redraw the image inside the button

        if (IsAreaClicked(LabuButtonX, LabuButtonY, buttonWidth, buttonHeight, mouseX, mouseY) == 1) {
            if (selectedPlayer1 == NotSelected) {
                CP_Settings_Stroke(CP_Color_Create(255, 0, 0, 255));  // Red border for Player 1 hover
                CP_Graphics_DrawRect(LabuButtonX, LabuButtonY, buttonWidth, buttonHeight);
                CP_Image_Draw(LabuMeow, 1410, 150, 200, 200, 255);  // Redraw image when hovering
                CP_Image_Draw(Player1, 1510, 30, 100, 100, 255);
                CP_Image_Draw(LabuInfo, 400, 500, 600, 600, 255);
                if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
                    selectedPlayer1 = Selected;
                    characterSelectedPlayer1 = LabuMeow2;  // Assign Labu (ID = 2) to Player 1
                }
            }
            else if (selectedPlayer2 == NotSelected && characterSelectedPlayer1 != LabuMeow2) {
                CP_Settings_Stroke(CP_Color_Create(55, 141, 254, 255));  // Blue border for Player 2 hover
                CP_Graphics_DrawRect(LabuButtonX, LabuButtonY, buttonWidth, buttonHeight);
                CP_Image_Draw(LabuMeow, 1410, 150, 200, 200, 255);  // Redraw image when hovering
                CP_Image_Draw(Player2, 1510, 30, 100, 100, 255);
                CP_Image_Draw(LabuInfo, 400, 500, 600, 600, 255);
                if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
                    selectedPlayer2 = Selected;
                    characterSelectedPlayer2 = LabuMeow2;  // Assign Labu (ID = 2) to Player 2
                }
            }
        }

        // 3. HungryCube Button
        hungryButtonX = 1200;
        hungryButtonY = 450;

        if (characterSelectedPlayer1 == HungryCube3) {
            CP_Settings_Stroke(CP_Color_Create(255, 0, 0, 255));  // Red border for Player 1's selected character
        }
        else if (characterSelectedPlayer2 == HungryCube3) {
            CP_Settings_Stroke(CP_Color_Create(55, 141, 254, 255));  // Blue border for Player 2's selected character
        }
        else {
            CP_Settings_Stroke(black);  // Default black border
        }

        CP_Graphics_DrawRect(hungryButtonX, hungryButtonY, buttonWidth, buttonHeight);
        CP_Image_Draw(HungryCube, 1200, 450, 150, 150, 255);  // Redraw the image inside the button

        if (IsAreaClicked(hungryButtonX, hungryButtonY, buttonWidth, buttonHeight, mouseX, mouseY) == 1) {
            if (selectedPlayer1 == NotSelected) {
                CP_Settings_Stroke(CP_Color_Create(255, 0, 0, 255));  // Red border for Player 1 hover
                CP_Graphics_DrawRect(hungryButtonX, hungryButtonY, buttonWidth, buttonHeight);
                CP_Image_Draw(HungryCube, 1200, 450, 150, 150, 255);  // Redraw image when hovering
                CP_Image_Draw(Player1, 1300, 450, 100, 100, 255);
                CP_Image_Draw(HungryInfo, 400, 500, 600, 600, 255);
                if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
                    selectedPlayer1 = Selected;
                    characterSelectedPlayer1 = HungryCube3;  // Assign HungryCube (ID = 3) to Player 1
                }
            }
            else if (selectedPlayer2 == NotSelected && characterSelectedPlayer1 != HungryCube3) {
                CP_Settings_Stroke(CP_Color_Create(55, 141, 254, 255));  // Blue border for Player 2 hover
                CP_Graphics_DrawRect(hungryButtonX, hungryButtonY, buttonWidth, buttonHeight);
                CP_Image_Draw(HungryCube, 1200, 450, 150, 150, 255);  // Redraw image when hovering
                CP_Image_Draw(Player2, 1300, 450, 100, 100, 255);
                CP_Image_Draw(HungryInfo, 400, 500, 600, 600, 255);
                if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
                    selectedPlayer2 = Selected;
                    characterSelectedPlayer2 = HungryCube3;  // Assign HungryCube (ID = 3) to Player 2
                }
            }
        }

        // 4. Racoon Button
        racoonButtonX = 1000;
        racoonButtonY = 750;

        if (characterSelectedPlayer1 == Racoon4) {
            CP_Settings_Stroke(CP_Color_Create(255, 0, 0, 255));  // Red border for Player 1's selected character
        }
        else if (characterSelectedPlayer2 == Racoon4) {
            CP_Settings_Stroke(CP_Color_Create(55, 141, 254, 255));  // Blue border for Player 2's selected character
        }
        else {
            CP_Settings_Stroke(black);  // Default black border
        }

        CP_Graphics_DrawRect(racoonButtonX, racoonButtonY, buttonWidth, buttonHeight);
        CP_Image_Draw(Racoon, 1000, 750, 205, 205, 255);  // Redraw the image inside the button

        if (IsAreaClicked(racoonButtonX, racoonButtonY, buttonWidth, buttonHeight, mouseX, mouseY) == 1) {
            if (selectedPlayer1 == NotSelected) {
                CP_Settings_Stroke(CP_Color_Create(255, 0, 0, 255));  // Red border for Player 1 hover
                CP_Graphics_DrawRect(racoonButtonX, racoonButtonY, buttonWidth, buttonHeight);
                CP_Image_Draw(Racoon, 1000, 750, 205, 205, 255);  // Redraw image when hovering
                CP_Image_Draw(Player1, 1100, 750, 100, 100, 255);
                CP_Image_Draw(RacoonInfo, 400, 500, 600, 600, 255);
                if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
                    selectedPlayer1 = Selected;
                    characterSelectedPlayer1 = Racoon4;  // Assign Racoon (ID = 4) to Player 1
                }
            }
            else if (selectedPlayer2 == NotSelected && characterSelectedPlayer1 != Racoon4) {
                CP_Settings_Stroke(CP_Color_Create(55, 141, 254, 255));  // Blue border for Player 2 hover
                CP_Graphics_DrawRect(racoonButtonX, racoonButtonY, buttonWidth, buttonHeight);
                CP_Image_Draw(Racoon, 1000, 750, 205, 205, 255);  // Redraw image when hovering
                CP_Image_Draw(Player2, 1100, 750, 100, 100, 255);
                CP_Image_Draw(RacoonInfo, 400, 500, 600, 600, 255);
                if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
                    selectedPlayer2 = Selected;
                    characterSelectedPlayer2 = Racoon4;  // Assign Racoon (ID = 4) to Player 2
                }
            }
        }

        // 5. HoneyBear Button
        honeyButtonX = 1400;
        honeyButtonY = 750;

        if (characterSelectedPlayer1 == HoneyBear5) {
            CP_Settings_Stroke(CP_Color_Create(255, 0, 0, 255));  // Red border for Player 1's selected character
        }
        else if (characterSelectedPlayer2 == HoneyBear5) {
            CP_Settings_Stroke(CP_Color_Create(55, 141, 254, 255));  // Blue border for Player 2's selected character
        }
        else {
            CP_Settings_Stroke(black);  // Default black border
        }

        CP_Graphics_DrawRect(honeyButtonX, honeyButtonY, buttonWidth, buttonHeight);
        CP_Image_Draw(HoneyBear, 1400, 750, 205, 205, 255);  // Redraw the image inside the button

        if (IsAreaClicked(honeyButtonX, honeyButtonY, buttonWidth, buttonHeight, mouseX, mouseY) == 1) {
            if (selectedPlayer1 == NotSelected) {
                CP_Settings_Stroke(CP_Color_Create(255, 0, 0, 255));  // Red border for Player 1 hover
                CP_Graphics_DrawRect(honeyButtonX, honeyButtonY, buttonWidth, buttonHeight);
                CP_Image_Draw(HoneyBear, 1400, 750, 205, 205, 255);  // Redraw image when hovering
                CP_Image_Draw(Player1, 1510, 760, 100, 100, 255);
                CP_Image_Draw(HoneyInfo, 400, 500, 600, 600, 255);
                if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
                    selectedPlayer1 = Selected;
                    characterSelectedPlayer1 = HoneyBear5;  // Assign HoneyBear (ID = 5) to Player 1
                }
            }
            else if (selectedPlayer2 == NotSelected && characterSelectedPlayer1 != HoneyBear5) {
                CP_Settings_Stroke(CP_Color_Create(55, 141, 254, 255));  // Blue border for Player 2 hover
                CP_Graphics_DrawRect(honeyButtonX, honeyButtonY, buttonWidth, buttonHeight);
                CP_Image_Draw(HoneyBear, 1400, 750, 205, 205, 255);  // Redraw image when hovering
                CP_Image_Draw(Player2, 1510, 760, 100, 100, 255);
                CP_Image_Draw(HoneyInfo, 400, 500, 600, 600, 255);
                if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
                    selectedPlayer2 = Selected;
                    characterSelectedPlayer2 = HoneyBear5;  // Assign HoneyBear (ID = 5) to Player 2
                }
            }
        }

        // Add text for Player 1 character selection
        CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
        CP_Font_Set(myFont);
        if (selectedPlayer1 == NotSelected) {
            CP_Font_DrawText("Select your Character P1", 50, 100);
        }
        else {
            CP_Font_DrawText("Select your Character P2", 50, 100);
        }


        // Draw Player 1 and Player 2 icons next to selected characters
        if (characterSelectedPlayer1 == MrFlee1) CP_Image_Draw(Player1, 1100, 30, 100, 100, 255);
        if (characterSelectedPlayer1 == LabuMeow2) CP_Image_Draw(Player1, 1510, 30, 100, 100, 255);
        if (characterSelectedPlayer1 == HungryCube3) CP_Image_Draw(Player1, 1300, 450, 100, 100, 255);
        if (characterSelectedPlayer1 == Racoon4) CP_Image_Draw(Player1, 1120, 755, 100, 100, 255);
        if (characterSelectedPlayer1 == HoneyBear5) CP_Image_Draw(Player1, 1510, 760, 100, 100, 255);

        if (characterSelectedPlayer2 == MrFlee1) CP_Image_Draw(Player2, 1100, 30, 100, 100, 255);
        if (characterSelectedPlayer2 == LabuMeow2) CP_Image_Draw(Player2, 1510, 30, 100, 100, 255);
        if (characterSelectedPlayer2 == HungryCube3) CP_Image_Draw(Player2, 1300, 450, 100, 100, 255);
        if (characterSelectedPlayer2 == Racoon4) CP_Image_Draw(Player2, 1120, 755, 100, 100, 255);
        if (characterSelectedPlayer2 == HoneyBear5) CP_Image_Draw(Player2, 1510, 760, 100, 100, 255);

        if (selectedPlayer1 == Selected && selectedPlayer2 == Selected) {
            CP_Engine_SetNextGameState(Game_Init, Game_Update, Game_Exit);
        }
    }
}



void Character1_Exit(void)
{
    CP_Sound_StopAll();
}
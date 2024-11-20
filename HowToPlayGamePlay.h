
#pragma once


typedef struct {

	CP_Image CHARSELECT;
	CP_Image REGBURGER;
	CP_Image GBURGER;
	CP_Image RBURGER;
	CP_Image WASD;
	CP_Image ARROW;
	CP_Image EKEY;
	CP_Image RSHIFT;

} H2PImageAssets;

extern H2PImageAssets Images;

typedef enum {
	COLOR_ORANGE,
	COLOR_WHITE,
	COLOR_BLUE,
	COLOR_BLACK
} ColorType;

CP_Color GetColorFromType(ColorType color); //color picker function


void HowToPlayGamePlay_Init(void);

void HowToPlayGamePlay_Update(void);

void HowToPlayGamePlay_Exit(void);
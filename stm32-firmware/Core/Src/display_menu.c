/*
 * display_menu.c
 *
 *  Created on: Dec 6, 2023
 *      Author: habibalftrh
 */

// File: display_menu.c
#include "display_menu.h"
#include "main.h"

#include "keypad.h"


int menu = 0;
int submenu = 0;
int totpindex = 0;

void updateHomeMenu(int menu){
	switch(menu){
	case 0:
		menu = 1;
		break;
	case 1:
		SSD1306_Clear();
//		SSD1306_GotoXY(11, 5);
//		SSD1306_Puts("Token Generator", &Font_7x10, SSD1306_COLOR_WHITE);
//		SSD1306_GotoXY(10, 25);
//		SSD1306_Puts("> LOGIN", &Font_7x10, SSD1306_COLOR_WHITE);
//		SSD1306_GotoXY(10, 45);
//		SSD1306_Puts("  OFF", &Font_7x10, SSD1306_COLOR_WHITE);
//		SSD1306_GotoXY(30, 45);
//		SSD1306_Puts("Created by Habib", &Font_7x10, SSD1306_COLOR_WHITE);
		SSD1306_DrawBitmap(0, 0, home1, 128, 64, SSD1306_COLOR_WHITE);
		SSD1306_UpdateScreen();

		break;
	case 2:
		SSD1306_Clear();
//		SSD1306_GotoXY(11, 5);
//		SSD1306_Puts("Token Generator", &Font_7x10, SSD1306_COLOR_WHITE);
//		SSD1306_GotoXY(10, 25);
//		SSD1306_Puts("  LOGIN", &Font_7x10, SSD1306_COLOR_WHITE);
//		SSD1306_GotoXY(10, 45);
//		SSD1306_Puts("> OFF", &Font_7x10, SSD1306_COLOR_WHITE);
//		SSD1306_GotoXY(30, 45);
//		SSD1306_Puts("Created by Habib", &Font_7x10, SSD1306_COLOR_WHITE);
		SSD1306_DrawBitmap(0, 0, home2, 128, 64, SSD1306_COLOR_WHITE);
		SSD1306_UpdateScreen();
		break;
}
}

void executeHomeMenu(int menu){
	switch(menu){
	case 1:
		MenuVerifikasi();
		break;
	case 2:
		OFF();
		break;
	}
}


void executeMainMenu(int menu){
	switch(menu){
	case 0:
		menu = 1;
		break;
	case 1:
    	if (storage_size == 0){
    		SSD1306_Clear();
			SSD1306_GotoXY(20, 20);
			SSD1306_Puts("Nothing Acc!", &Font_7x10, 1);
			SSD1306_UpdateScreen();
    	} else {

		SSD1306_Clear();
		updateGenerateTOTP();
		submenu = 3;
    	}
		break;
	case 2:
		SSD1306_Clear();
		SSD1306_GotoXY(25, 4);
		SSD1306_Puts("SafeToken!", &Font_7x10, SSD1306_COLOR_WHITE);
		SSD1306_GotoXY(10, 35);
		SSD1306_Puts("s.id/safetoken", &Font_7x10, SSD1306_COLOR_WHITE);
		SSD1306_GotoXY(25, 18);
		SSD1306_Puts("Check it!", &Font_7x10, SSD1306_COLOR_WHITE);
		SSD1306_GotoXY(15, 49);
		SSD1306_Puts("by habibalftrh", &Font_7x10, SSD1306_COLOR_WHITE);
		SSD1306_UpdateScreen();
		break;
	case 3:
//		SSD1306_Clear();
//		submenu = 0;
//		menu = 1;
//		updateHomeMenu(menu);
		HAL_NVIC_SystemReset();
		break;
	}
}





void updateMainMenu(int menu){
	switch(menu){
		case 0:
			menu = 1;
			break;
		case 1:
			SSD1306_Clear();
	    	SSD1306_DrawBitmap(4, 2, logo_logout, 16, 16, SSD1306_COLOR_WHITE);
	    	SSD1306_DrawBitmap(4, 23, logo_generate, 16, 16, SSD1306_COLOR_WHITE);
	    	SSD1306_DrawBitmap(4, 46, logo_helpp, 16, 16, SSD1306_COLOR_WHITE);
	    	SSD1306_DrawBitmap(0, 20, selected_background, 125, 23, SSD1306_COLOR_WHITE);
	    	SSD1306_DrawBitmap(124, 0, scroll_items, 4, 64, SSD1306_COLOR_WHITE);

	        uint8_t menuHeight = SSD1306_HEIGHT / 3;
	        uint8_t menuIndicatorHeight = menuHeight;
	        uint8_t indicatorPosition = (menu-1) * menuHeight;
	        SSD1306_DrawFilledRectangle(126, indicatorPosition, 2, menuIndicatorHeight, SSD1306_COLOR_WHITE);
	    	SSD1306_GotoXY(25, 4);
	    	SSD1306_Puts("Log Out", &Font_7x10, SSD1306_COLOR_WHITE);
	    	SSD1306_GotoXY(25, 26);
	    	SSD1306_Puts("Generate Code", &Font_7x10, SSD1306_COLOR_WHITE);
	    	SSD1306_GotoXY(25, 48);
	    	SSD1306_Puts("Help & About", &Font_7x10, SSD1306_COLOR_WHITE);
	    	SSD1306_UpdateScreen();
			break;
		case 2:
			SSD1306_Clear();
	    	SSD1306_DrawBitmap(4, 2, logo_generate, 16, 16, SSD1306_COLOR_WHITE);
	    	SSD1306_DrawBitmap(4, 23, logo_helpp, 16, 16, SSD1306_COLOR_WHITE);
	    	SSD1306_DrawBitmap(4, 46, logo_logout, 16, 16, SSD1306_COLOR_WHITE);
	    	SSD1306_DrawBitmap(0, 20, selected_background, 125, 23, SSD1306_COLOR_WHITE);
	    	SSD1306_DrawBitmap(124, 0, scroll_items, 4, 64, SSD1306_COLOR_WHITE);

	        menuHeight = SSD1306_HEIGHT / 3;
	        menuIndicatorHeight = menuHeight;
	        indicatorPosition = (menu-1) * menuHeight;
	        SSD1306_DrawFilledRectangle(126, indicatorPosition, 2, menuIndicatorHeight, SSD1306_COLOR_WHITE);

	    	SSD1306_GotoXY(25, 4);
	    	SSD1306_Puts("Generate Code", &Font_7x10, SSD1306_COLOR_WHITE);
	    	SSD1306_GotoXY(25, 26);
	    	SSD1306_Puts("Help & About", &Font_7x10, SSD1306_COLOR_WHITE);
	    	SSD1306_GotoXY(25, 48);
	    	SSD1306_Puts("Log Out", &Font_7x10, SSD1306_COLOR_WHITE);
	    	SSD1306_UpdateScreen();
			break;
		case 3:
			SSD1306_Clear();
			SSD1306_DrawBitmap(4, 2, logo_helpp, 16, 16, SSD1306_COLOR_WHITE);
			SSD1306_DrawBitmap(4, 23, logo_logout, 16, 16, SSD1306_COLOR_WHITE);
			SSD1306_DrawBitmap(4, 46, logo_generate, 16, 16, SSD1306_COLOR_WHITE);
			SSD1306_DrawBitmap(0, 20, selected_background, 125, 23, SSD1306_COLOR_WHITE);
			SSD1306_DrawBitmap(124, 0, scroll_items, 4, 64, SSD1306_COLOR_WHITE);

			menuHeight = SSD1306_HEIGHT / 3;
			menuIndicatorHeight = menuHeight;
			indicatorPosition = (menu-1) * menuHeight;
			SSD1306_DrawFilledRectangle(126, indicatorPosition, 2, menuIndicatorHeight, SSD1306_COLOR_WHITE);

			SSD1306_GotoXY(25, 4);
			SSD1306_Puts("Help & About", &Font_7x10, SSD1306_COLOR_WHITE);
			SSD1306_GotoXY(25, 26);
			SSD1306_Puts("Log Out", &Font_7x10, SSD1306_COLOR_WHITE);
			SSD1306_GotoXY(25, 48);
			SSD1306_Puts("Generate Code", &Font_7x10, SSD1306_COLOR_WHITE);
			SSD1306_UpdateScreen();

			break;
		}
}

void OFF(){

	 SSD1306_Clear();
	 SSD1306_GotoXY(10, 10);
	 SSD1306_Puts("BYEBYE", &Font_7x10, SSD1306_COLOR_WHITE);
	 SSD1306_UpdateScreen();
	for(;;){

	 SSD1306_Clear();
	  SSD1306_DrawBitmap(0,0,horse1,128,64,1);
	  SSD1306_UpdateScreen();

	  SSD1306_Clear();
	  SSD1306_DrawBitmap(0,0,horse2,128,64,1);
	  SSD1306_UpdateScreen();

	  SSD1306_Clear();
	  SSD1306_DrawBitmap(0,0,horse3,128,64,1);
	  SSD1306_UpdateScreen();

	  SSD1306_Clear();
	  SSD1306_DrawBitmap(0,0,horse4,128,64,1);
	  SSD1306_UpdateScreen();

	  SSD1306_Clear();
	  SSD1306_DrawBitmap(0,0,horse5,128,64,1);
	  SSD1306_UpdateScreen();

	  SSD1306_Clear();
	  SSD1306_DrawBitmap(0,0,horse6,128,64,1);
	  SSD1306_UpdateScreen();


	  SSD1306_Clear();
	  SSD1306_DrawBitmap(0,0,horse7,128,64,1);
	  SSD1306_UpdateScreen();

	  SSD1306_Clear();
	  SSD1306_DrawBitmap(0,0,horse8,128,64,1);
	  SSD1306_UpdateScreen();


	  SSD1306_Clear();
	  SSD1306_DrawBitmap(0,0,horse9,128,64,1);
	  SSD1306_UpdateScreen();


	  SSD1306_Clear();
	  SSD1306_DrawBitmap(0,0,horse10,128,64,1);
	  SSD1306_UpdateScreen();

	  char* pressed_key = keypad_scan(&my_keypad);

	  if (pressed_key != '\0'){
		  break;
//		  free(pressed_key);
	  }

	}
}

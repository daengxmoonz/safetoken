/*
 * display_menu.h
 *
 *  Created on: Dec 6, 2023
 *      Author: habibalftrh
 */

// File: display_menu.h
#ifndef DISPLAY_MENU_H
#define DISPLAY_MENU_H

#include "ssd1306.h"
#include <stdbool.h>
#include "common.h"
#include "bitmap.h"

extern int menu;
void updateHomeMenu(int menu);
void executeHomeMenu(int menu);
void updateMainMenu(int menu);

void OFF(void);

#endif /* DISPLAY_MENU_H */

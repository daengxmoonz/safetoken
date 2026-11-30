/*
 * keypad.h
 *
 *  Created on: Dec 7, 2023
 *      Author: habibalftrh
 */

#ifndef KEYPAD_H
#define KEYPAD_H

#include "stm32f4xx_hal.h"

#define ROW_NUM 4
#define COL_NUM 4

typedef struct {
    GPIO_TypeDef* row_ports[ROW_NUM];
    GPIO_TypeDef* col_ports[COL_NUM];
    uint16_t row_pins[ROW_NUM];
    uint16_t col_pins[COL_NUM];
    uint8_t pad_row;  // Menambahkan variabel untuk menyimpan baris tombol yang ditekan
    uint8_t pad_col;  // Menambahkan variabel untuk menyimpan kolom tombol yang ditekan
} Keypad_TypeDef;

extern Keypad_TypeDef my_keypad;

void keypad_init(Keypad_TypeDef* keypad);
char keypad_scan(Keypad_TypeDef* keypad);
void keypad_reset_pin(char* pin);
#endif /* KEYPAD_H */


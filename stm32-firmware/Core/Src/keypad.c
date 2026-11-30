/*
 * keypad.c
 *
 *  Created on: Dec 7, 2023
 *      Author: habibalftrh
 */


#include "keypad.h"

void keypad_init(Keypad_TypeDef* keypad) {
    for (int i = 0; i < ROW_NUM; i++) {
        GPIO_InitTypeDef GPIO_InitStruct = {0};
        GPIO_InitStruct.Pin = keypad->row_pins[i];
        GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
        GPIO_InitStruct.Pull = GPIO_PULLUP;
        HAL_GPIO_Init(keypad->row_ports[i], &GPIO_InitStruct);
    }

    for (int i = 0; i < COL_NUM; i++) {
        GPIO_InitTypeDef GPIO_InitStruct = {0};
        GPIO_InitStruct.Pin = keypad->col_pins[i];
        GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
        HAL_GPIO_Init(keypad->col_ports[i], &GPIO_InitStruct);
    }
}


char keypad_scan(Keypad_TypeDef* keypad) {
    static char last_pressed_key = '\0';
    static uint32_t last_press_time = 0;

    // Check if the time since the last press is greater than the delay
    if (HAL_GetTick() - last_press_time >= 1000) {
        // Reset the last pressed key and time
        last_pressed_key = '\0';
        last_press_time = 0;
    }

//    char keymap[ROW_NUM][COL_NUM] = {
//        {'R', 'E', '0', 'K'},
//        {'L', '9', '8', '7'},
//        {'B', '6', '5', '4'},
//        {'U', '3', '2', '1'}
//    };

    char keymap[ROW_NUM][COL_NUM] = {
        {'U', '3', '2', '1'},
        {'B', '6', '5', '4'},
        {'L', '9', '8', '7'},
        {'R', 'E', '0', 'K'}
    };

    for (int i = 0; i < COL_NUM; i++) {
        HAL_GPIO_WritePin(keypad->col_ports[i], keypad->col_pins[i], GPIO_PIN_RESET);

        for (int j = 0; j < ROW_NUM; j++) {
            if (HAL_GPIO_ReadPin(keypad->row_ports[j], keypad->row_pins[j]) == GPIO_PIN_RESET) {
                if (last_pressed_key != keymap[j][i]) {
                    // Save the pressed key and time
                    last_pressed_key = keymap[j][i];
                    last_press_time = HAL_GetTick();

                    // Return the pressed key
                    HAL_GPIO_WritePin(keypad->col_ports[i], keypad->col_pins[i], GPIO_PIN_SET);
                    return keymap[j][i];
                }
            }
        }

        HAL_GPIO_WritePin(keypad->col_ports[i], keypad->col_pins[i], GPIO_PIN_SET);
    }

    return '\0';
}


void keypad_reset_pin(char* pin) {
    memset(pin, 0, sizeof(pin));
}

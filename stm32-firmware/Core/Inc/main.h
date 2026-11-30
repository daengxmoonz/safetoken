/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdint.h>

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LED_Pin GPIO_PIN_13
#define LED_GPIO_Port GPIOC
#define CS_Pin GPIO_PIN_4
#define CS_GPIO_Port GPIOA
#define OUTPUT_1_Pin GPIO_PIN_0
#define OUTPUT_1_GPIO_Port GPIOB
#define OUTPUT_2_Pin GPIO_PIN_1
#define OUTPUT_2_GPIO_Port GPIOB
#define OUTPUT_3_Pin GPIO_PIN_2
#define OUTPUT_3_GPIO_Port GPIOB
#define OUTPUT_4_Pin GPIO_PIN_10
#define OUTPUT_4_GPIO_Port GPIOB
#define INPUT_8_Pin GPIO_PIN_12
#define INPUT_8_GPIO_Port GPIOB
#define INPUT_7_Pin GPIO_PIN_13
#define INPUT_7_GPIO_Port GPIOB
#define INPUT_6_Pin GPIO_PIN_14
#define INPUT_6_GPIO_Port GPIOB
#define INPUT_5_Pin GPIO_PIN_15
#define INPUT_5_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */
extern int menu;
extern int submenu;
extern int totpindex;

extern int storage_size;
void GenerateTOTP(int totpindex);
char *hex_to_ascii(const char *hex_input);
char* mergeStrings(const char *plaintext, const char *accountName, const char *accountCode);
void openStorage(const char *inputPIN);
void Set_Time(uint8_t sec, uint8_t min, uint8_t hour, uint8_t dow, uint8_t dom, uint8_t month, uint8_t year);


/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

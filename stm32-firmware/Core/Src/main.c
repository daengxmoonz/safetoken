/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "usb_device.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "usbd_hid.h"
#include "ssd1306.h"
#include "fonts.h"
#include "stdio.h"
#include "stm32f4xx.h"
#include <time.h>
#include <base32.h>
#include <totp.h>
#include "common.h"
#include <storage.h>
#include <string.h>
#include <stdlib.h>
#include <inttypes.h>
#include "display_menu.h"
#include "keypad.h"
#include "W25Qxx.h"
#include "aes.h"
#include "sha2.h"
#include "bitmap.h"

#define AES_BLOCKSZ 16
#define DS3231_ADDRESS 0xD0
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
Keypad_TypeDef my_keypad = {
    .row_ports = {INPUT_5_GPIO_Port, INPUT_6_GPIO_Port, INPUT_7_GPIO_Port, INPUT_8_GPIO_Port},
    .col_ports = {OUTPUT_1_GPIO_Port, OUTPUT_2_GPIO_Port, OUTPUT_3_GPIO_Port, OUTPUT_4_GPIO_Port},
    .row_pins = {INPUT_5_Pin, INPUT_6_Pin, INPUT_7_Pin, INPUT_8_Pin},
    .col_pins = {OUTPUT_1_Pin, OUTPUT_2_Pin, OUTPUT_3_Pin, OUTPUT_4_Pin}};

//// Definisikan variabel storage_data dan storage_size di sini.
// storage_data_t* storage_data;
// int storage_size;

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
char entered_pin[5] = {0};
char *resultHash;
volatile uint8_t keypad_pressed_flag[ROW_NUM][COL_NUM] = {0};
uint8_t RxData[4608];
uint8_t TxData[4608];
int indx = 0;
size_t panjang_data_valid = 0;
uint8_t RandomBytes[32];


const unsigned char enter_pin[] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x01, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x80,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80,
    0x01, 0x00, 0x07, 0xf9, 0x86, 0x7f, 0xe7, 0xf9, 0xf8, 0x07, 0xe1, 0xf9, 0x86, 0x00, 0x00, 0x80,
    0x01, 0x00, 0x07, 0xf9, 0x86, 0x7f, 0xe7, 0xf9, 0xf8, 0x07, 0xe1, 0xf9, 0x86, 0x00, 0x00, 0x80,
    0x01, 0x00, 0x06, 0x01, 0xe6, 0x06, 0x06, 0x01, 0x86, 0x06, 0x18, 0x61, 0xe6, 0x18, 0x00, 0x80,
    0x01, 0x00, 0x06, 0x01, 0xe6, 0x06, 0x06, 0x01, 0x86, 0x06, 0x18, 0x61, 0xe6, 0x18, 0x00, 0x80,
    0x01, 0x00, 0x07, 0xe1, 0x9e, 0x06, 0x07, 0xe1, 0xf8, 0x07, 0xe0, 0x61, 0x9e, 0x00, 0x00, 0x80,
    0x01, 0x00, 0x07, 0xe1, 0x9e, 0x06, 0x07, 0xe1, 0xf8, 0x07, 0xe0, 0x61, 0x9e, 0x00, 0x00, 0x80,
    0x01, 0x00, 0x06, 0x01, 0x86, 0x06, 0x06, 0x01, 0x98, 0x06, 0x00, 0x61, 0x86, 0x18, 0x00, 0x80,
    0x01, 0x00, 0x06, 0x01, 0x86, 0x06, 0x06, 0x01, 0x98, 0x06, 0x00, 0x61, 0x86, 0x18, 0x00, 0x80,
    0x01, 0x00, 0x07, 0xf9, 0x86, 0x06, 0x07, 0xf9, 0x86, 0x06, 0x01, 0xf9, 0x86, 0x00, 0x00, 0x80,
    0x01, 0x00, 0x07, 0xf9, 0x86, 0x06, 0x07, 0xf9, 0x86, 0x06, 0x01, 0xf9, 0x86, 0x00, 0x00, 0x80,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80,
    0x01, 0x0f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xe0, 0x80,
    0x01, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x80,
    0x01, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x80,
    0x01, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x80,
    0x01, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x80,
    0x01, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x80,
    0x01, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x80,
    0x01, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x80,
    0x01, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x80,
    0x01, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x80,
    0x01, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x80,
    0x01, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x80,
    0x01, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x80,
    0x01, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x80,
    0x01, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x80,
    0x01, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x80,
    0x01, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x80,
    0x01, 0x0f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xe0, 0x80,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80,
    0x01, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x80,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x03, 0xcc, 0x97, 0x0e, 0x73, 0x3b, 0xe1, 0x92, 0x84, 0x40, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x02, 0x12, 0x94, 0x89, 0x24, 0x10, 0x82, 0x5a, 0x84, 0x40, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x03, 0x92, 0x97, 0x09, 0x25, 0x90, 0x82, 0x56, 0x83, 0x80, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x02, 0x12, 0x95, 0x09, 0x24, 0x90, 0x82, 0x52, 0x81, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x02, 0x0c, 0x64, 0x8e, 0x73, 0x38, 0x81, 0x92, 0xf1, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

/// UART //
#define MAX_COMMAND_LENGTH 100
#define MAX_PIN_LENGTH 4
#define MAX_ACCOUNT_NAME_LENGTH 20
#define MAX_ACCOUNT_CODE_LENGTH 50

char receivedData[MAX_COMMAND_LENGTH];
uint8_t dataIndex = 0;
uint8_t loginAttempts = 0;
const uint8_t MAX_LOGIN_ATTEMPTS = 10;
int foundSignature = 0;
uint8_t Randombytes[32];
char userPIN[MAX_PIN_LENGTH + 1];
const char *SavedPIN;
int RxCheck = 1;
const char *iv_hex = "000102030405060708090a0b0c0d0e0f";
char accountName[MAX_ACCOUNT_NAME_LENGTH];
char accountCode[MAX_ACCOUNT_CODE_LENGTH];

typedef enum
{
    IDLE,
    WAITING_FOR_PIN,
    AUTHENTICATED,
    REGISTER_PIN,
    CONFIRM_PIN,
    CHANGE_PIN,
    ADD_ACC,
    DELETE_ACC,
    DELETE_ACC_WAIT_INPUT,
    DELETE_ACC_PROCESS_INPUT,
    EDIT_ACC,
    SET_TIME,
    BLOCK
} AuthState;

AuthState authState = IDLE;

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

SPI_HandleTypeDef hspi1;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
extern USBD_HandleTypeDef hUsbDeviceFS;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_I2C1_Init(void);
static void MX_SPI1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

int isPressed = 0;
int isOpened = 0;
int zeroisation = 0;

// void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
//{
//     isPressed = 1;
// }



uint8_t decToBcd(int val)
{
    return (uint8_t)((val / 10 * 16) + (val % 10));
}
// Convert binary coded decimal to normal decimal numbers
int bcdToDec(uint8_t val)
{
    return (int)((val / 16 * 10) + (val % 16));
}

typedef struct
{
    uint8_t seconds;
    uint8_t minutes;
    uint8_t hour;
    uint8_t dayofweek;
    uint8_t dayofmonth;
    uint8_t month;
    uint8_t year;
} TIME;

TIME rtcTime;
time_t rtcToEpochTime(TIME rtcTime);
time_t unixTimestamp;
uint32_t time1;
void Set_Time(uint8_t sec, uint8_t min, uint8_t hour, uint8_t dow, uint8_t dom, uint8_t month, uint8_t year)
{
    uint8_t set_time[7];
    set_time[0] = decToBcd(sec);
    set_time[1] = decToBcd(min);
    set_time[2] = decToBcd(hour);
    set_time[3] = decToBcd(dow);
    set_time[4] = decToBcd(dom);
    set_time[5] = decToBcd(month);
    set_time[6] = decToBcd(year);

    HAL_I2C_Mem_Write(&hi2c1, DS3231_ADDRESS, 0x00, 1, set_time, 7, 1000);
}

void Get_Time(void)
{
    uint8_t get_time[7];
    HAL_I2C_Mem_Read(&hi2c1, DS3231_ADDRESS, 0x00, 1, get_time, 7, 1000);
    rtcTime.seconds = bcdToDec(get_time[0]);
    rtcTime.minutes = bcdToDec(get_time[1]);
    rtcTime.hour = bcdToDec(get_time[2]);
    rtcTime.dayofweek = bcdToDec(get_time[3]);
    rtcTime.dayofmonth = bcdToDec(get_time[4]);
    rtcTime.month = bcdToDec(get_time[5]);
    rtcTime.year = bcdToDec(get_time[6]);
}

time_t rtcToEpochTime(TIME rtcTime)
{
    struct tm timeinfo;
    timeinfo.tm_sec = rtcTime.seconds;
    timeinfo.tm_min = rtcTime.minutes;
    timeinfo.tm_hour = rtcTime.hour;
    timeinfo.tm_mday = rtcTime.dayofmonth;
    // Kurangi satu karena Januari adalah bulan 0
    timeinfo.tm_mon = rtcTime.month - 1;
    // Tambah 100 ke tahun karena DS3231 hanya menyimpan 2 digit terakhir tahun
    timeinfo.tm_year = rtcTime.year + 100;
    // Konversi struct tm ke waktu epoch
    return mktime(&timeinfo);
}

char buffer[15];
char code[TOTP_CODE_LEN + 1];
// int counter = 0; // Inisialisasi counter



void UnixTimestampToTime(time_t timestamp, TIME *rtcTime)
{
    struct tm *timeinfo;
    timeinfo = gmtime(&timestamp);

    rtcTime->seconds = timeinfo->tm_sec;
    rtcTime->minutes = timeinfo->tm_min;
    rtcTime->hour = timeinfo->tm_hour;
    rtcTime->dayofweek = timeinfo->tm_wday;
    rtcTime->dayofmonth = timeinfo->tm_mday;
    rtcTime->month = timeinfo->tm_mon + 1;   // Tambahkan 1 karena Januari dimulai dari 0
    rtcTime->year = timeinfo->tm_year % 100; // Ambil 2 digit terakhir tahun
}

void drawExpirationLine(uint32_t remainingTime)
{
    // Check if the remaining time is zero
    //	printf("Sisa Waktu: %02d detik\n", remainingTime);
    if (remainingTime == 30)
    {
        SSD1306_Fill(0);
    }
    else
    {
        // Calculate the width of the line based on elapsed time (30 - remainingTime) and total time (30 seconds)
        uint16_t lineWidth = (SSD1306_WIDTH * (30 - remainingTime)) / 30;
        // Draw the line at the bottom of the screen
        SSD1306_DrawLine(0, SSD1306_HEIGHT - 1, lineWidth, SSD1306_HEIGHT - 1, 1);
        // Update the screen
        SSD1306_UpdateScreen();
    }
}

void GenerateTOTP(int totpindex)
{

    GPIO_PinState previousState = GPIO_PIN_SET;
    Get_Time();
    storage_data_t *data;
    storage_get(&data, totpindex);
    uint32_t curr_time = rtcToEpochTime(rtcTime); // Convert milliseconds to seconds
    uint32_t remainingTime = 30 - (curr_time % 30);
    drawExpirationLine(remainingTime);
    char code[TOTP_CODE_LEN + 1];
    totp_get_code(code, data->key, data->key_len, curr_time);

    if (isPressed == 1)
    {
        KeyBoardPrint(code, strlen(code));
        HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
        HAL_Delay(200);
    }
    SSD1306_GotoXY(12, 0);
    SSD1306_Puts(data->name, &Font_11x18, 1);
    SSD1306_GotoXY(15, 25);
    SSD1306_Puts(code, &Font_16x24, 1);

    char countdownStr[20];
    sprintf(countdownStr, "Expires in %02d s", remainingTime);
    SSD1306_GotoXY(0, 50);
    SSD1306_Puts(countdownStr, &Font_7x10, 1);
    SSD1306_UpdateScreen();
}

uint8_t selectedStorageIndex = 0;

void updateGenerateTOTP()
{
    submenu = 3;
    SSD1306_Clear();

    // Maksimum item yang akan ditampilkan sekaligus pada layar
    uint8_t maxItemsPerPage = 4;
    if (storage_size < maxItemsPerPage)
    {
        maxItemsPerPage = storage_size;
    }
    // Menentukan indeks awal dan akhir yang akan ditampilkan
    uint8_t startIndex = selectedStorageIndex;
    uint8_t endIndex = startIndex + storage_size - 1;

    if (endIndex >= storage_size)
    {
        endIndex = storage_size - 1;
        startIndex = (endIndex - maxItemsPerPage + 1) % storage_size;
    }

    // Menghitung tinggi setiap menu
    uint8_t menuHeight = SSD1306_HEIGHT / storage_size;
    // Garis samping
    SSD1306_DrawLine(0, 0, 0, SSD1306_HEIGHT - 1, SSD1306_COLOR_WHITE);

    uint8_t menuIndicatorHeight = menuHeight;
    uint8_t indicatorPosition = selectedStorageIndex * menuHeight;
    SSD1306_DrawFilledRectangle(1, indicatorPosition, 2, menuIndicatorHeight, SSD1306_COLOR_WHITE);

    // Iterate through each element in the specified range
    for (uint8_t i = 0; i < maxItemsPerPage; i++)
    {
        uint8_t currentIndex = (startIndex + i) % storage_size; // Menggunakan modulo untuk kembali ke awal jika melewati batas akhir
        // Print the name to the OLED display
        SSD1306_GotoXY(8, ((i * 15) + 5)); // Sesuaikan koordinat sesuai kebutuhan

        // Highlight the selected element
        if (currentIndex == selectedStorageIndex)
        {
            SSD1306_Puts("> ", &Font_7x10, SSD1306_COLOR_WHITE); // Ganti '>' dengan 'V' atau tanda panah lainnya
        }
        else
        {
            SSD1306_Puts("  ", &Font_7x10, SSD1306_COLOR_WHITE);
        }

        // Mengambil isi nama dari storage_data menggunakan pointer
        char *name = storage_data[currentIndex].name;
        SSD1306_Puts(name, &Font_7x10, SSD1306_COLOR_WHITE);
    }

    SSD1306_UpdateScreen();
}

void DisplayStorageName(char* name) {
    // Dapatkan panjang teks
    size_t length = strlen(name);

    // Tentukan font berdasarkan panjang teks
    const FontDef_t* font;
    if (length > 10) {
        font = &Font_7x10;
    } else {
        font = &Font_11x18;
    }

    // Tampilkan teks dengan font yang sesuai
    SSD1306_GotoXY(2, 0);
    SSD1306_Puts(name, font, 1);
}

void executeGenerateTOTP()
{
	SSD1306_Stopscroll();
    submenu = 4;
    int tombol_K_ditekan = 0;
    char pressed_key;
    for (;;)
    {
        Get_Time();
        int key_len = base32_decode(key_ret, (char *)(storage_data[selectedStorageIndex].key), storage_data[selectedStorageIndex].key_len);
        uint32_t curr_time = rtcToEpochTime(rtcTime); // Convert milliseconds to seconds
        uint32_t remainingTime = 30 - (curr_time % 30);
        drawExpirationLine(remainingTime);
        char code[TOTP_CODE_LEN + 1];
        totp_get_code(code, key_ret, key_len, curr_time);
        if (isPressed == 1)
        {

        	char enter = '\n';
        	KeyBoardPrint(code, strlen(code));
        	KeyBoardPrint(&enter, 1);
        	HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
        	HAL_Delay(100);
        	isPressed = 0;

        }

        char* name = storage_data[selectedStorageIndex].name;
        DisplayStorageName(name);
        SSD1306_GotoXY(15, 25);
        SSD1306_Puts(code, &Font_16x24, 1);

        char countdownStr[20];
        sprintf(countdownStr, "%ld", curr_time);
        SSD1306_GotoXY(0, 50);
        SSD1306_Puts(countdownStr, &Font_7x10, 1);
        SSD1306_UpdateScreen();
    	uint32_t time2 = HAL_GetTick();
    	uint32_t elapsedTime = time2 - time1;
    	uint32_t time3 = HAL_GetTick();

        pressed_key = keypad_scan(&my_keypad);
        switch (pressed_key)
        {
        case 'K':
            tombol_K_ditekan = 1;
            break;
        case 'U':
        case 'L':
            SSD1306_Clear();
            selectedStorageIndex--;
            if (selectedStorageIndex == 255)
            {
                selectedStorageIndex = storage_size - 1;
            }
            if (menu < 0)
            {
                menu = storage_size - 1;
            }
            break;
        case 'B':
        case 'R':
            SSD1306_Clear();
            selectedStorageIndex++;
            if (selectedStorageIndex >= storage_size)
            {
                selectedStorageIndex = 0;
            }
            if (menu >= storage_size)
            {
                menu = 0;
            }
            break;
        default:
            // Handle other keys if needed
            break;
        }
        if (tombol_K_ditekan)
        {
            SSD1306_Clear();
            updateGenerateTOTP(); // Panggil fungsi ini dengan tanda kurung
            break;
        }
    }
}

char *concatenateData(const char *enteredPin, const uint8_t randomBytes[32], const char *deviceSerialNumber)
{
    // Mengalokasikan memori untuk string hasil konkatenasi
    char *concatenatedData = (char *)malloc(strlen(enteredPin) + 64 + strlen(deviceSerialNumber) + 1);

    // Mengonkatenasi data ke string
    sprintf(concatenatedData, "%s", enteredPin);

    // Konversi setiap byte dari array RandomBytes menjadi dua karakter hexadecimal
    for (size_t i = 0; i < 8; ++i)
    {
        sprintf(concatenatedData + strlen(concatenatedData), "%08X", randomBytes[i]);
    }

    // Mengonkatenasi device serial number
    sprintf(concatenatedData + strlen(concatenatedData), "%s", deviceSerialNumber);

    return concatenatedData;
}

char *hashSHA256(char *data)
{
    // Inisialisasi konteks SHA-256
    cf_sha256_context sha256_ctx;
    cf_sha256_init(&sha256_ctx);

    // Mengupdate hash dengan data input
    cf_sha256_update(&sha256_ctx, (const uint8_t *)data, strlen(data));

    // Mendapatkan hasil hash
    uint8_t *hash = malloc(CF_SHA256_HASHSZ); // Alokasikan memori untuk hash
    cf_sha256_digest_final(&sha256_ctx, hash);

    // Ubah hash menjadi string heksadesimal
    char *hex_hash = malloc(2 * CF_SHA256_HASHSZ + 1); // Setiap byte hash butuh 2 karakter heksadesimal + 1 karakter null terminator
    for (int i = 0; i < CF_SHA256_HASHSZ; i++)
    {
        sprintf(hex_hash + 2 * i, "%02x", hash[i]);
    }
    hex_hash[2 * CF_SHA256_HASHSZ] = '\0'; // Tambahkan null terminator

    // Jangan lupa untuk membebaskan memori yang dialokasikan untuk hash
    free(hash);

    // Kembalikan string heksadesimal hasil hash
    return hex_hash;
}

char *uint8_to_hex(const uint8_t *data, size_t length)
{
    char *hex_string = malloc(2 * length + 1);
    if (hex_string == NULL)
    {
        // Handle kesalahan alokasi memori jika perlu
        return NULL;
    }

    for (size_t i = 0; i < length; i++)
    {
        sprintf(hex_string + 2 * i, "%02x", data[i]);
    }
    hex_string[2 * length] = '\0';

    return hex_string;
}

void EncryptAES(const char *plaintext_hex, const char *key_hex, const char *iv_hex, char **ciphertext_hex)
{
    size_t byte_length_plaintext = strlen(plaintext_hex) / 2;
    size_t byte_length_key = strlen(key_hex) / 2;
    size_t byte_length_iv = strlen(iv_hex) / 2;
    size_t plaintext_blocks = byte_length_plaintext / AES_BLOCKSZ;

    uint8_t key[byte_length_key];
    uint8_t iv[byte_length_key];
    uint8_t plaintext[byte_length_plaintext];

    hex_string_to_uint8(key_hex, byte_length_key, key);
    hex_string_to_uint8(iv_hex, byte_length_iv, iv);
    hex_string_to_uint8(plaintext_hex, byte_length_plaintext, plaintext);

    cf_aes_context ctx;
    cf_aes_init(&ctx, key, sizeof(key));

    uint8_t ciphertext[byte_length_plaintext];
    cf_aes_encrypt_blocks_cbc(&ctx, plaintext, plaintext_blocks, iv, ciphertext);

    // Mengonversi hasil enkripsi ke bentuk string heksadesimal
    *ciphertext_hex = uint8_to_hex(ciphertext, byte_length_plaintext);
    cf_aes_finish(&ctx);
}

char *DecryptAES(const char *ciphertext_hex, const char *key_hex, const char *iv_hex)
{
    size_t byte_length_ciphertext = strlen(ciphertext_hex) / 2;
    size_t byte_length_key = strlen(key_hex) / 2;
    size_t byte_length_iv = strlen(iv_hex) / 2;
    size_t ciphertext_blocks = byte_length_ciphertext / AES_BLOCKSZ;
    uint8_t key[byte_length_key];
    uint8_t iv[byte_length_iv];
    uint8_t ciphertext[byte_length_ciphertext];
    hex_string_to_uint8(key_hex, byte_length_key, key);
    hex_string_to_uint8(iv_hex, byte_length_iv, iv);
    hex_string_to_uint8(ciphertext_hex, byte_length_ciphertext, ciphertext);

    cf_aes_context ctx;
    cf_aes_init(&ctx, key, sizeof(key));
    uint8_t decrypted_text[byte_length_ciphertext];
    cf_aes_decrypt_blocks_cbc(&ctx, ciphertext, ciphertext_blocks, iv, decrypted_text);
    // Convert the decrypted data to a hexadecimal string
    char *decrypted_hex = uint8_to_hex(decrypted_text, byte_length_ciphertext);
    return decrypted_hex;
    cf_aes_finish(&ctx);
}

char *getDeviceSerialNumberAsString()
{
    uint32_t uid_w0 = HAL_GetUIDw0();
    uint32_t uid_w1 = HAL_GetUIDw1();
    uint32_t uid_w2 = HAL_GetUIDw2();

    // Mengalokasikan memori untuk string hasil
    char *device_serial_number_str = (char *)malloc(24 + 1); // Panjang maksimum

    // Mengonversi nilai UID ke dalam bentuk string hexadecimal
    sprintf(device_serial_number_str, "%08X%08X%08X", uid_w2, uid_w1, uid_w0);

    return device_serial_number_str;
}

void saveLoginAttempts(uint32_t attempts) {
    char attemptsStr[10];
    int numChar = snprintf(attemptsStr, sizeof(attemptsStr), "%lu", attempts);
    W25Q_Write_Clean(16001, 0, numChar, (uint8_t*)attemptsStr); // Menulis data ke page 100, offset 0
}

uint32_t loadLoginAttempts() {
    uint8_t readData[10];
    W25Q_Read(16001, 0, 10, readData); // Membaca data dari page 100, offset 0

    int numElements = sizeof(readData) / sizeof(readData[0]);
    uint32_t result = 0;

    // Menggabungkan nilai-nilai ASCII dari array menjadi integer tunggal
    for (int i = 0; readData[i] != '\0'; i++) {
        if (readData[i] >= '0' && readData[i] <= '9') {
            result = result * 10 + (readData[i] - '0'); // Konversi dari karakter ASCII ke nilai desimal
        }
    }
    return result;
}


void MenuVerifikasi()
{
    char entered_pin[5];
    char pressed_key;
    char message[2]; // String to store the pressed key
                     //    char *resultHash;
    SSD1306_Clear();
    SSD1306_DrawBitmap(0, 0, enter_pin, 128, 64, SSD1306_COLOR_WHITE);
    SSD1306_UpdateScreen();
    memset(entered_pin, 0, sizeof(entered_pin));

    while (strlen(entered_pin) < 4)
    {
        pressed_key = keypad_scan(&my_keypad);
        if (pressed_key != '\0')
        {

            if (strlen(entered_pin) < 4)
            {
                if (pressed_key == 'K')
                {
                    submenu = 0;
                    updateHomeMenu(menu);
                    break;
                }
                entered_pin[strlen(entered_pin)] = pressed_key;
            }

            SSD1306_GotoXY(45, 35); // Adjust the X-coordinate position
            for (int i = 0; i < strlen(entered_pin); i++)
            {
                message[0] = entered_pin[i];
                message[1] = '\0';

                SSD1306_GotoXY(45 + (i * 10), 35);
                SSD1306_Puts(message, &Font_7x10, SSD1306_COLOR_WHITE);
//                                SSD1306_Puts("*", &Font_7x10, SSD1306_COLOR_WHITE);
                SSD1306_UpdateScreen();
            }
            // Set the flag to prevent the button from being read again
            keypad_pressed_flag[my_keypad.pad_row][my_keypad.pad_col] = 1;
        }
    }

    // Refresh the display after the entire PIN has been entered
    SSD1306_UpdateScreen();

    openStorage(entered_pin);
    if (foundSignature == 1)
    {
    	loginAttempts = 0;
    	saveLoginAttempts(loginAttempts); // Simpan loginAttempts = 0 ke EEPROM
        submenu = 1;
        uint8_t randomBytes[32];
        W25Q_Read(10000, 0, 32, randomBytes);
        char *deviceSerialNumber = getDeviceSerialNumberAsString();
        char *dataToHash = concatenateData(entered_pin, randomBytes, deviceSerialNumber);
        char *resultHash = hashSHA256(dataToHash);
        free(dataToHash);
        const char *iv_hex = "000102030405060708090a0b0c0d0e0f";
        uint8_t RxData[4608];
        memset(RxData, 0, sizeof(RxData));
        uint8_t readData1[10];
        W25Q_Read(200, 0, 10, readData1);

        int num_elements = sizeof(readData1) / sizeof(readData1[0]);
        int result = 0;

        // Menggabungkan nilai-nilai ASCII dari array menjadi integer tunggal
        for (int i = 0; readData1[i] != '\0' && readData1[i] != 255; i++)
        {
            if (readData1[i] >= '0' && readData1[i] <= '9')
            {                                                // Memeriksa apakah karakter adalah angka
                result = result * 10 + (readData1[i] - '0'); // Konversi dari karakter ASCII ke nilai desimal
            }
        }

        W25Q_FastRead(4, 0, result, RxData);
        char RxDataAfter[result + 1];
        for (int i = 0; i <= result; ++i)
        {
            RxDataAfter[i] = (char)RxData[i];
        }
        char *decrypted = DecryptAES(RxDataAfter, resultHash, iv_hex);
        char *decoded_ascii = hex_to_ascii(decrypted);
        initializeStorageData(decoded_ascii);

        SSD1306_Clear();
        SSD1306_GotoXY(10, 0);
        SSD1306_Puts("Thank You!", &Font_11x18, SSD1306_COLOR_WHITE);
        SSD1306_GotoXY(10, 20);
        SSD1306_Puts("Verification", &Font_7x10, SSD1306_COLOR_WHITE);
        SSD1306_GotoXY(10, 30);
        SSD1306_Puts("Success~", &Font_11x18, SSD1306_COLOR_WHITE);
        SSD1306_UpdateScreen();
        HAL_Delay(1000);
        SSD1306_Clear();
        updateMainMenu(menu);
    }
    else
    {
        // Verification failedloginAttempts++;
    	int loginAttempts = loadLoginAttempts(); // Baca jumlah loginAttempts dari EEPROM

    	loginAttempts++;
    	saveLoginAttempts(loginAttempts); // Simpan jumlah loginAttempts ke EEPROM

        submenu = 0;
        SSD1306_Clear();
        SSD1306_GotoXY(10, 0);
        SSD1306_Puts("Oh No!", &Font_11x18, SSD1306_COLOR_WHITE);
        SSD1306_GotoXY(10, 20);
        SSD1306_Puts("Verification", &Font_7x10, SSD1306_COLOR_WHITE);
        SSD1306_GotoXY(10, 30);
        char buffer[50]; // buffer untuk menyimpan string
        sprintf(buffer, "Failed: %d", loginAttempts); // konversi dan gabungkan string
        SSD1306_Puts(buffer, &Font_11x18, SSD1306_COLOR_WHITE); // tampilkan string gabungan
        SSD1306_UpdateScreen();
        HAL_Delay(3000);
        SSD1306_Clear();
    	if (loginAttempts == 10) {
    	    // Lock perangkat selama 1 menit
    	    SSD1306_Clear();
    	    SSD1306_GotoXY(30, 0);
    	    SSD1306_Puts("LOCK 1 MINUTE", &Font_11x18, SSD1306_COLOR_WHITE);
    	    SSD1306_UpdateScreen();
    	    HAL_Delay(60000); // Delay 1 menit
    	} else if (loginAttempts == 15) {
    	    SSD1306_Clear();
    	    SSD1306_GotoXY(30, 0);
    	    SSD1306_Puts("LOCK 5 MINUTE", &Font_11x18, SSD1306_COLOR_WHITE);
    	    SSD1306_UpdateScreen();
    	    HAL_Delay(300000); // Delay 5 menit
    	    // Tambahkan logika untuk 15 attempts
    	} else if (loginAttempts == 20) {
    	    SSD1306_Clear();
    	    SSD1306_GotoXY(30, 0);
    	    SSD1306_Puts("LOCK 15 MINUTE", &Font_11x18, SSD1306_COLOR_WHITE);
    	    SSD1306_UpdateScreen();
    	    HAL_Delay(900000); // Delay 15 menit
    	    // Tambahkan logika untuk 20 attempts
    	} else if (loginAttempts == 25) {
    	    SSD1306_Clear();
    	    SSD1306_GotoXY(30, 0);
    	    SSD1306_Puts("LOCK 1 HOURS", &Font_11x18, SSD1306_COLOR_WHITE);
    	    SSD1306_UpdateScreen();
    	    HAL_Delay(3600000); // Delay 1 JAM
    	    // Tambahkan logika untuk 25 attempts
    	} else if (loginAttempts == 30) {
    	    W25Q_Erase_Sector(0);
//    	    W25Q_FastRead(4, 0, 4607, RxData);
    	}
        updateHomeMenu(menu);
    }
}

void generateRandomBytes(uint8_t *buffer, size_t length)
{
    unsigned int seed = (unsigned int)time(NULL) + (unsigned int)clock();
    srand(seed);

    for (size_t i = 0; i < length; ++i)
    {
        buffer[i] = (uint8_t)(rand() % 256);
    }
}

char *ascii_to_hex(const char *input, int input_length)
{
    if (input == NULL || input_length <= 0)
    {
        return NULL;
    }

    int hex_length = input_length * 2;
    char *hex_string = (char *)malloc(hex_length + 1);

    if (hex_string == NULL)
    {
        return NULL;
    }

    for (int i = 0, j = 0; i < input_length; i++, j += 2)
    {
        sprintf(hex_string + j, "%02X", input[i]);
    }

    hex_string[hex_length] = '\0';

    return hex_string;
}

char *hex_to_ascii(const char *hex_input)
{
    if (hex_input == NULL)
    {
        return NULL;
    }

    int hex_length = strlen(hex_input);

    // Pastikan panjang string heksadesimal adalah bilangan genap
    if (hex_length % 2 != 0)
    {
        return NULL;
    }

    int ascii_length = hex_length / 2;
    char *ascii_string = (char *)malloc(ascii_length + 1);

    if (ascii_string == NULL)
    {
        return NULL;
    }

    for (int i = 0, j = 0; i < hex_length; i += 2, j++)
    {
        char hex_byte[3];
        hex_byte[0] = hex_input[i];
        hex_byte[1] = hex_input[i + 1];
        hex_byte[2] = '\0';

        int decimal_value;
        sscanf(hex_byte, "%02X", &decimal_value);

        ascii_string[j] = (char)decimal_value;
    }

    ascii_string[ascii_length] = '\0';

    return ascii_string;
}

char *pad_to_multiple_of_16(const char *input)
{
    if (input == NULL)
    {
        return NULL;
    }

    int input_length = strlen(input);
    int padding_length = 16 - (input_length % 16);

    if (padding_length == 16)
    {
        return strdup(input); // Tidak perlu padding, kembalikan salinan asli
    }

    char *padded_string = (char *)malloc(input_length + padding_length + 1);

    if (padded_string == NULL)
    {
        return NULL;
    }

    strcpy(padded_string, input);

    for (int i = input_length; i < input_length + padding_length; i++)
    {
        padded_string[i] = '0';
    }

    padded_string[input_length + padding_length] = '\0';

    return padded_string;
}

char *remove_padding(const char *padded_input)
{
    if (padded_input == NULL)
    {
        return NULL;
    }

    int padded_length = strlen(padded_input);
    int last_non_zero = padded_length - 1;

    // Cari indeks terakhir dari karakter bukan '0'
    while (last_non_zero >= 0 && padded_input[last_non_zero] == '0')
    {
        last_non_zero--;
    }

    int original_length = last_non_zero + 1;

    char *original_string = (char *)malloc(original_length + 1);

    if (original_string == NULL)
    {
        return NULL;
    }

    strncpy(original_string, padded_input, original_length);
    original_string[original_length] = '\0';

    return original_string;
}

char *getDataDecrypted(void)
{
    uint8_t randomBytes[32];
     W25Q_Read(10000, 0, 32, randomBytes);
    char *deviceSerialNumber = getDeviceSerialNumberAsString();

    char *dataToHash = concatenateData(SavedPIN, randomBytes, deviceSerialNumber);
    resultHash = hashSHA256(dataToHash);
    free(dataToHash);
    const char *iv_hex = "000102030405060708090a0b0c0d0e0f";

    uint8_t readData1[10];
    W25Q_Read(200, 0, 10, readData1);
    int num_elements = sizeof(readData1) / sizeof(readData1[0]);
    int result = 0;
    // Menggabungkan nilai-nilai ASCII dari array menjadi integer tunggal
    for (int i = 0; readData1[i] != '\0' && readData1[i] != 255; i++)
    {
        if (readData1[i] >= '0' && readData1[i] <= '9')
        {
            result = result * 10 + (readData1[i] - '0');
        }
    }
    W25Q_FastRead(4, 0, result, RxData);
    // Mengambil Data Terenkripsi
    char RxDataAfter[result + 1];
    for (int i = 0; i <= result; ++i)
    {
        RxDataAfter[i] = (char)RxData[i];
    }

    char *decrypted = DecryptAES(RxDataAfter, resultHash, iv_hex);;
    char *decrypted_ascii = hex_to_ascii(decrypted);
    char *endMarker = strstr(decrypted_ascii, "+[END]");

    // Jika ditemukan, hapus bagian setelah "+[END]"
    if (endMarker != NULL)
    {
        endMarker[6] = '\0';
    }

    return decrypted_ascii;
}


void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == GPIO_PIN_0)
    {
        isPressed = 1;
    }

    else if (GPIO_Pin == GPIO_PIN_1)
    {

       HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, RESET);
       W25Q_FastRead(4, 0, 4608, RxData);
       W25Q_Erase_Sector(0);
       W25Q_FastRead(4, 0, 4608, RxData);
       SSD1306_Clear();
	   SSD1306_GotoXY(10, 0);
	   SSD1306_Puts("Oh No!!", &Font_11x18, SSD1306_COLOR_WHITE);
	   SSD1306_GotoXY(10, 20);
	   SSD1306_Puts("Zeroisation", &Font_7x10, SSD1306_COLOR_WHITE);
	   SSD1306_GotoXY(10, 30);
	   SSD1306_Puts("Success~", &Font_11x18, SSD1306_COLOR_WHITE);
	   SSD1306_UpdateScreen();
	   HAL_Delay(5000);
	   SSD1306_Clear();

	   // RANDOM BYTES //

	       uint8_t RandomBytes[32];
	       generateRandomBytes(RandomBytes, sizeof(RandomBytes));
	       W25Q_Write_Clean(10000, 0, 32, RandomBytes);

	       //     SERIAL NUMBER STM32 //
	       uint8_t randomBytes[32];
	       W25Q_Read(10000, 0, 32, randomBytes);

	       char *deviceSerialNumber = getDeviceSerialNumberAsString();

	       // ENTERED PIN //
	       char *PIN = "1234";
	       char *dataToHash = concatenateData(PIN, randomBytes, deviceSerialNumber);
	       resultHash = hashSHA256(dataToHash);

	       const char *iv_hex = "000102030405060708090a0b0c0d0e0f";
	       const char *plaintext = "Dummy Account/JBSWY3DPEHPK3PXP+[END]0";
	       char *padded_text = pad_to_multiple_of_16(plaintext);
	       int padded_length = strlen(padded_text);
	       char *hex_encoded = ascii_to_hex(padded_text, padded_length);
	       char *ciphertext_hex;
	       EncryptAES(hex_encoded, resultHash, iv_hex, &ciphertext_hex);
	       size_t ukuran_string = strlen(ciphertext_hex);
	       W25Q_Write_Clean(4, 0, ukuran_string, ciphertext_hex);

	       char *sizeCiphertext = malloc(10);
	       int numchar = snprintf(sizeCiphertext, sizeof(sizeCiphertext), "%lu", ukuran_string);
	       W25Q_Write_Clean(200, 0, numchar, sizeCiphertext);

	       //     KODE BUAT BACA JUMLAH DATA YANG DISIMPAN DAN JUGA AMBIL DATA
	       uint8_t readData1[10];
	       W25Q_Read(200, 0, 10, readData1);

	       int num_elements = sizeof(readData1) / sizeof(readData1[0]);
	       int result = 0;

	       // Menggabungkan nilai-nilai ASCII dari array menjadi integer tunggal
	       for (int i = 0; readData1[i] != '\0'; i++)
	       {
	           if (readData1[i] >= '0' && readData1[i] <= '9')
	           {                                                // Memeriksa apakah karakter adalah angka
	               result = result * 10 + (readData1[i] - '0'); // Konversi dari karakter ASCII ke nilai desimal
	           }
	       }
	       W25Q_FastRead(4, 0, result, RxData);
	       HAL_NVIC_SystemReset();
    }
}



void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    char receivedChar = (char)huart->Instance->DR;

    receivedData[dataIndex] = receivedChar;
    dataIndex++;

    // Jika menerima '\n' (newline), artinya selesai menerima perintah
    if (receivedChar == '\n')
    {
        receivedData[dataIndex - 1] = '\0'; // Ganti '\n' dengan '\0' untuk membuat string
        dataIndex = 0;                      // Setel ulang indeks untuk menerima perintah berikutnya
        processCommand(receivedData);       // Proses perintah setelah menerima satu baris perintah
    }
    HAL_UART_Receive_IT(huart, (uint8_t *)&huart->Instance->DR, 1); // Mengaktifkan kembali interrupt UART untuk menerima karakter berikutnya
}

char *mergeStrings(const char *plaintext, const char *accountName, const char *accountCode)
{
    // Memeriksa apakah plaintext langsung berisi +[END]00
    if (strncmp(plaintext, "+[END]", 6) == 0)
    {
        size_t resultLength = strlen(accountName) + strlen(accountCode) + 10; // 7 untuk /, [END], 00, dan null terminator
        char *result = (char *)malloc(resultLength + 1);                      // +1 untuk null terminator
        snprintf(result, resultLength + 1, "%s/%s+[END]00", accountName, accountCode);
        return result;
    }
    else
    {
        const char *endSubstring = strstr(plaintext, "+[END]");
        size_t endSubstringLength = (endSubstring != NULL) ? (size_t)(endSubstring - plaintext) : strlen(plaintext);
        size_t resultLength = endSubstringLength + strlen(accountName) + strlen(accountCode) + 10; // 7 untuk , /, [END], 00, dan null terminator
        char *result = (char *)malloc(resultLength + 1);                                           // +1 untuk null terminator
        snprintf(result, resultLength + 1, "%.*s,%s/%s+[END]00", (int)endSubstringLength, plaintext, accountName, accountCode);
        return result;
    }
}

void processCommand(char *command)
{

    switch (authState)
    {
    case IDLE:

        if (strcmp(receivedData, "login") == 0)
        {
			authState = WAITING_FOR_PIN;
			const char *welcomeMessage = "success.";
			HAL_UART_Transmit(&huart1, (uint8_t *)welcomeMessage, strlen(welcomeMessage), HAL_MAX_DELAY);
        }
        break;
    case WAITING_FOR_PIN:

        openStorage(command);

        if (foundSignature == 1)
        {
            const char *welcomeMessage = "authenticated/STM32F411CE.";
            HAL_UART_Transmit(&huart1, (uint8_t *)welcomeMessage, strlen(welcomeMessage), HAL_MAX_DELAY);
            authState = AUTHENTICATED;
            loginAttempts = 0;
        }
        else
        {
//            const char *wrongMessage = "PasswordWrong.";
//            HAL_UART_Transmit(&huart1, (uint8_t *)wrongMessage, strlen(wrongMessage), HAL_MAX_DELAY);

            loginAttempts++;
            if (loginAttempts >= MAX_LOGIN_ATTEMPTS)
            {
                const char *blockMessage = "Blocked.";
                HAL_UART_Transmit(&huart1, (uint8_t *)blockMessage, strlen(blockMessage), HAL_MAX_DELAY);
                authState = BLOCK;
            }
            else
            {
                const char *wrongPINMessage = "PasswordWrong.";
                HAL_UART_Transmit(&huart1, (uint8_t *)wrongPINMessage, strlen(wrongPINMessage), HAL_MAX_DELAY);
            }
        }
        break;
    case AUTHENTICATED:
        if (strncmp(command, "add", 3) == 0)
        {
            const char *separator = strchr(command, '/');
            if (separator != NULL)
            {
                size_t accountNameLength = separator - (command + 4); // 4 untuk "add "
                char accountName[MAX_ACCOUNT_NAME_LENGTH];
                strncpy(accountName, command + 4, accountNameLength);
                accountName[accountNameLength] = '\0';

                // Hitung panjang accountCode dan alokasi memori untuk accountCode
                size_t accountCodeLength = strlen(separator + 1);
                char accountCode[MAX_ACCOUNT_CODE_LENGTH];
                strncpy(accountCode, separator + 1, accountCodeLength);
                accountCode[accountCodeLength] = '\0';

                char *dataAccount = getDataDecrypted();
                char *mergedAccount = mergeStrings(dataAccount, accountName, accountCode);
                char *padded_text = pad_to_multiple_of_16(mergedAccount);

                int padded_length = strlen(padded_text);
                char *hex_encoded = ascii_to_hex(padded_text, padded_length);
                char *ciphertext_hex;
                EncryptAES(hex_encoded, resultHash, iv_hex, &ciphertext_hex);
                size_t ukuran_string = strlen(ciphertext_hex);
                W25Q_Write_Clean(4, 0, ukuran_string, ciphertext_hex);

                char *sizeCiphertext = malloc(10);
                int numchar = snprintf(sizeCiphertext, sizeof(sizeCiphertext), "%lu", ukuran_string);
                W25Q_Write_Clean(200, 0, numchar, sizeCiphertext);

                const char *successMessage = "AccAddedSuccess";
                HAL_UART_Transmit(&huart1, (uint8_t *)successMessage, strlen(successMessage), HAL_MAX_DELAY);

                HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
                authState = AUTHENTICATED;
            }
        }
        else if (strncmp(command, "rem", 3) == 0)
        {
            char *dataAccount = getDataDecrypted();
            initializeStorageData(dataAccount);
            char *spacePos = strchr(command, ' '); // Mencari posisi spasi dalam string
            if (spacePos != NULL && *(spacePos + 1) != '\0')
            {
                int selectedIndex = atoi(spacePos + 1) - 1;
                if (selectedIndex >= 0 && selectedIndex < storage_size)
                {
                    for (int i = selectedIndex; i < storage_size - 1; i++)
                    {
                        storage_data[i] = storage_data[i + 1];
                    }

                    char combinedData[4096] = ""; // Menginisialisasi dengan string kosong
                    storage_size--;
                    if (storage_size == 0)
                    {
                        strncat(combinedData, "+[END]0", sizeof(combinedData) - strlen(combinedData) - 1);
                    }
                    else
                    {
                        for (int i = 0; i < storage_size; i++)
                        {
                            char buffer[512]; // Buffer untuk menggabungkan data nama dan key
                            if (i == 0)
                            {
                                snprintf(buffer, sizeof(buffer), "%s/%.*s", storage_data[i].name, storage_data[i].key_len, storage_data[i].key);
                            }
                            else
                            {
                                snprintf(buffer, sizeof(buffer), ",%s/%.*s", storage_data[i].name, storage_data[i].key_len, storage_data[i].key);
                            }

                            // Periksa apakah penggabungan data masih muat dalam buffer kombinasi
                            if (strlen(combinedData) + strlen(buffer) < sizeof(combinedData))
                            {
                                strcat(combinedData, buffer);
                            }
                            else
                            {
                                // Jika buffer kombinasi sudah penuh, hentikan loop
                                break;
                            }
                        }
                        strncat(combinedData, "+[END]0", sizeof(combinedData) - strlen(combinedData) - 1);
                    }

                    char *padded_text = pad_to_multiple_of_16(combinedData);
                    int padded_length = strlen(padded_text);
                    char *hex_encoded = ascii_to_hex(padded_text, padded_length);
                    char *ciphertext_hex;
                    EncryptAES(hex_encoded, resultHash, iv_hex, &ciphertext_hex);
                    size_t ukuran_string = strlen(ciphertext_hex);
                    W25Q_Write_Clean(4, 0, ukuran_string, ciphertext_hex);

                    char *sizeCiphertext = malloc(10);
                    int numchar = snprintf(sizeCiphertext, sizeof(sizeCiphertext), "%lu", ukuran_string);
                    W25Q_Write_Clean(200, 0, numchar, sizeCiphertext);

                    const char *successMessage = "Success!\n";
                    HAL_UART_Transmit(&huart1, (uint8_t *)successMessage, strlen(successMessage), HAL_MAX_DELAY);
                    authState = AUTHENTICATED;
                }
            }
            else
            {
                const char *invalidSelectionMessage = "Invalid selection. Please enter a valid number.\n";
                HAL_UART_Transmit(&huart1, (uint8_t *)invalidSelectionMessage, strlen(invalidSelectionMessage), HAL_MAX_DELAY);
                authState = AUTHENTICATED;
            }
        }
        else if (strncmp(command, "time", 4) == 0)
        {
            if (strncmp(command + 4, "-d", 2) == 0)
            {
                int hours, minutes, seconds, dow, dom, month, year;
                memset(&hours, 0, sizeof(hours));
                memset(&minutes, 0, sizeof(minutes));
                memset(&seconds, 0, sizeof(seconds));
                memset(&dow, 0, sizeof(dow));
                memset(&dom, 0, sizeof(dom));
                memset(&month, 0, sizeof(month));
                memset(&year, 0, sizeof(year));
                int itemsScanned = sscanf(command, "time -d %d:%d:%d,%d,%d,%d,%d", &hours, &minutes, &seconds, &dow, &dom, &month, &year);
                if (itemsScanned == 7)
                {
                    Set_Time(seconds, minutes, hours, dow, dom, month, year);
                    Get_Time();
                    char timeMessage[50]; // Menyiapkan buffer string yang cukup besar
                    snprintf(timeMessage, sizeof(timeMessage), "Waktu saat ini: %02d:%02d:%02d, Tanggal: %02d/%02d/%02d\r\n",
                             rtcTime.hour, rtcTime.minutes, rtcTime.seconds,
                             rtcTime.dayofmonth, rtcTime.month, rtcTime.year);
                    HAL_UART_Transmit(&huart1, (uint8_t *)timeMessage, strlen(timeMessage), HAL_MAX_DELAY);
                    HAL_NVIC_SystemReset();

                }
                else
                {
                    const char *invalidFormatMessage = "Invalid time format. Please use 'd- HH:MM:SS,DOW,DOM,MONTH,YEAR'\n";
                    HAL_UART_Transmit(&huart1, (uint8_t *)invalidFormatMessage, strlen(invalidFormatMessage), HAL_MAX_DELAY);
                }
            }
            else if (strncmp(command + 4, "-t", 2) == 0)
            {
                unixTimestamp = 0;
                char *timestampStr = command + 7;
                sscanf(timestampStr, "%ld", &unixTimestamp);
                TIME rtcTime;
                UnixTimestampToTime(unixTimestamp, &rtcTime);
                Set_Time(rtcTime.seconds, rtcTime.minutes, rtcTime.hour, rtcTime.dayofweek, rtcTime.dayofmonth, rtcTime.month, rtcTime.year);
                Get_Time();
                char timeMessage[50]; // Menyiapkan buffer string yang cukup besar
                snprintf(timeMessage, sizeof(timeMessage), "Waktu saat ini: %02d:%02d:%02d, Tanggal: %02d/%02d/%02d\r\n",
                         rtcTime.hour, rtcTime.minutes, rtcTime.seconds,
                         rtcTime.dayofmonth, rtcTime.month, rtcTime.year);
                HAL_UART_Transmit(&huart1, (uint8_t *)timeMessage, strlen(timeMessage), HAL_MAX_DELAY);
                HAL_NVIC_SystemReset();
            }
            authState = IDLE;

        }
        else if (strcmp(command, "logout") == 0)
        {
            const char *LogOut = "out";
            HAL_UART_Transmit(&huart1, (uint8_t *)LogOut, strlen(LogOut), HAL_MAX_DELAY);
            authState = IDLE;
            SavedPIN = NULL;
            HAL_NVIC_SystemReset();
        }
        else if (strcmp(command, "reset") == 0)
        {
            // Pilihan 6: Reset
            const char *ResetMessage = "OK, Reset the System.\n";
            HAL_UART_Transmit(&huart1, (uint8_t *)ResetMessage, strlen(ResetMessage), HAL_MAX_DELAY);
            SSD1306_Clear();
            menu = 1;
            submenu = 0;
            HAL_NVIC_SystemReset();

        }
        else if (strcmp(command, "show") == 0)
        {
            uint32_t waktu4 = HAL_GetTick();
            char *dataAccount = getDataDecrypted();
            uint32_t waktu6 = HAL_GetTick() - waktu4;
            //                initializeStorageData(dataAccount);
            HAL_UART_Transmit(&huart1, (uint8_t *)dataAccount, strlen(dataAccount), HAL_MAX_DELAY);
            HAL_UART_Transmit(&huart1, (uint8_t *)"DATA", 4, HAL_MAX_DELAY);
            authState = AUTHENTICATED;
        }
        else if (strncmp(command, "newPIN", 6) == 0)
        {
			char *dataAccount = getDataDecrypted();

        	char *newPINstr = command + 7;
        	SavedPIN = strdup(newPINstr);

        	uint8_t randomBytes[32];
        	W25Q_Read(10000, 0, 32, randomBytes);
        	char *deviceSerialNumber = getDeviceSerialNumberAsString();
			char *dataToHash = concatenateData(SavedPIN, randomBytes, deviceSerialNumber);
			resultHash = hashSHA256(dataToHash);
			const char *iv_hex = "000102030405060708090a0b0c0d0e0f";
			char *padded_text = pad_to_multiple_of_16(dataAccount);
			int padded_length = strlen(padded_text);
			char *hex_encoded = ascii_to_hex(padded_text, padded_length);
			char *ciphertext_hex;
			EncryptAES(hex_encoded, resultHash, iv_hex, &ciphertext_hex);
			size_t ukuran_string = strlen(ciphertext_hex);
			W25Q_Write_Clean(4, 0, ukuran_string, ciphertext_hex);

			char *sizeCiphertext = malloc(10);
			int numchar = snprintf(sizeCiphertext, sizeof(sizeCiphertext), "%lu", ukuran_string);
			W25Q_Write_Clean(200, 0, numchar, sizeCiphertext);

			W25Q_Read(4, 0, 200, RxData);
			const char *successMessage = "PINChangedSucccess";
			HAL_UART_Transmit(&huart1, (uint8_t *)successMessage, strlen(successMessage), HAL_MAX_DELAY);
            HAL_UART_Transmit(&huart1, (uint8_t *)"DATA", 4, HAL_MAX_DELAY);
            authState = IDLE;
        }
        break;
    default:
        break;
    }
}

void openStorage(const char *inputPIN)
{
    uint8_t randomBytes[32];
     W25Q_Read(10000, 0, 32, randomBytes);
    char *deviceSerialNumber = getDeviceSerialNumberAsString();
    SavedPIN = strdup(inputPIN);

    char *dataToHash = concatenateData(SavedPIN, randomBytes, deviceSerialNumber);
    resultHash = hashSHA256(dataToHash);
    const char *iv_hex = "000102030405060708090a0b0c0d0e0f";

    uint8_t readData1[10];
    W25Q_Read(200, 0, 10, readData1);
    int num_elements = sizeof(readData1) / sizeof(readData1[0]);
    int result = 0;
    // Menggabungkan nilai-nilai ASCII dari array menjadi integer tunggal
    for (int i = 0; readData1[i] != '\0' && readData1[i] != 255; i++)
    {
        if (readData1[i] >= '0' && readData1[i] <= '9')
        {
            result = result * 10 + (readData1[i] - '0');
        }
    }
    W25Q_FastRead(4, 0, result, RxData);
    // Mengambil Data Terenkripsi
    char RxDataAfter[result + 1];
    for (int i = 0; i <= result; ++i)
    {
        RxDataAfter[i] = (char)RxData[i];
    }

    char *decrypted = DecryptAES(RxDataAfter, resultHash, iv_hex);
    char *decoded_ascii = hex_to_ascii(decrypted);
    const char *substring = strstr(decoded_ascii, "[END]");
    foundSignature = (substring != NULL);
    if (foundSignature == 1){
    initializeStorageData(decoded_ascii);
    }
}



/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USB_DEVICE_Init();
  MX_USART1_UART_Init();
  MX_I2C1_Init();
  MX_SPI1_Init();
  /* USER CODE BEGIN 2 */

//    Set_Time(0, 0, 8, 3, 24, 7, 24);
    keypad_init(&my_keypad);
    char pressed_key;
    char message[20];
    SSD1306_Init();
    int loginAttempts = 0;
    saveLoginAttempts(loginAttempts);

//    // ------------DATA ENKRIPSI---------------//
//    //MATIKAN ZEROISATION
//
//
    // RANDOM BYTES //

    uint8_t RandomBytes[32];
    generateRandomBytes(RandomBytes, sizeof(RandomBytes));
    W25Q_Write_Clean(10000, 0, 32, RandomBytes);

    //     SERIAL NUMBER STM32 //
    uint8_t randomBytes[32];
    W25Q_Read(10000, 0, 32, randomBytes);

    char *deviceSerialNumber = getDeviceSerialNumberAsString();

    // ENTERED PIN //
    char *PIN = "1234";
    char *dataToHash = concatenateData(PIN, randomBytes, deviceSerialNumber);
    resultHash = hashSHA256(dataToHash);

    const char *iv_hex = "000102030405060708090a0b0c0d0e0f";
    const char *plaintext = "Google/b6cwzt5cubfoyegt5aiguiwnkswlk2a7+[END]0";
    char *padded_text = pad_to_multiple_of_16(plaintext);
    int padded_length = strlen(padded_text);
    char *hex_encoded = ascii_to_hex(padded_text, padded_length);
    char *ciphertext_hex;
    EncryptAES(hex_encoded, resultHash, iv_hex, &ciphertext_hex);
    size_t ukuran_string = strlen(ciphertext_hex);
    W25Q_Write_Clean(4, 0, ukuran_string, ciphertext_hex);

    char *sizeCiphertext = malloc(10);
    int numchar = snprintf(sizeCiphertext, sizeof(sizeCiphertext), "%lu", ukuran_string);
    W25Q_Write_Clean(200, 0, numchar, sizeCiphertext);

    //     KODE BUAT BACA JUMLAH DATA YANG DISIMPAN DAN JUGA AMBIL DATA
    uint8_t readData1[10];
    W25Q_Read(200, 0, 10, readData1);

    int num_elements = sizeof(readData1) / sizeof(readData1[0]);
    int result = 0;

    // Menggabungkan nilai-nilai ASCII dari array menjadi integer tunggal
    for (int i = 0; readData1[i] != '\0'; i++)
    {
        if (readData1[i] >= '0' && readData1[i] <= '9')
        {                                                // Memeriksa apakah karakter adalah angka
            result = result * 10 + (readData1[i] - '0'); // Konversi dari karakter ASCII ke nilai desimal
        }
    }
    W25Q_FastRead(4, 0, result, RxData);


    menu = 1;
    submenu = 0;
    int previousMenu = 0;
    char message1[20];
    updateHomeMenu(menu);

    HAL_UART_Receive_IT(&huart1, (uint8_t *)&huart1.Instance->DR, 1);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
    while (1)
    {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

        /*
         * MENAMPILKAN KODE TOTP
         */
        pressed_key = keypad_scan(&my_keypad);

        switch (pressed_key)
        {
        case 'B':
        case 'R':
            HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
            menu++;
            if (submenu == 0)
            {
                if (menu > 2)
                {
                    menu = 1; // Reset to 1 when it reaches 2
                }
                updateHomeMenu(menu);
                break;
            }
            else if (submenu == 1)
            {
                if (menu > 3)
                {
                    menu = 1; // Reset to 1 when it reaches 3
                }
                updateMainMenu(menu);
            }
            else if (submenu == 3)
            {

                selectedStorageIndex++;
                if (selectedStorageIndex >= storage_size)
                {
                    selectedStorageIndex = 0;
                }
                if (menu >= storage_size)
                {
                    menu = 0;
                }
                updateGenerateTOTP();
                HAL_Delay(200);
            }
            break;
        case 'U':
        case 'L':
            menu--;
            HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
            if (submenu == 0)
            {
                if (menu < 1)
                {
                    menu = 2; // Reset to 2 when it reaches 1
                }
                updateHomeMenu(menu);
                break;
            }
            else if (submenu == 1)
            {
                if (menu < 1)
                {
                    menu = 3; //
                }
                updateMainMenu(menu);
            }
            else if (submenu == 3)
            {
                selectedStorageIndex--;
                if (selectedStorageIndex == 255)
                {
                    selectedStorageIndex = storage_size - 1;
                }
                if (menu < 0)
                {
                    menu = storage_size - 1;
                }
                updateGenerateTOTP();
                HAL_Delay(200);
            }
            break;
        case 'E':
            if (submenu == 0)
            {
                executeHomeMenu(menu);
            }
            else if (submenu == 1)
            {
                executeMainMenu(menu);
            }
            else if (submenu == 3)
            {
            	SSD1306_Clear();

            	time1 = HAL_GetTick();
                executeGenerateTOTP();
            }
            HAL_Delay(200);
            break;
        case 'K':
            if (submenu == 3)
            {
                updateMainMenu(menu);
                submenu = 1;
            }
            else if (submenu == 1)
            {
                updateHomeMenu(menu);
                submenu = 0;
            }
            else if (submenu == 4)
            {
                submenu = 3;
                updateGenerateTOTP(menu);
            }

        default:
            // Handle other keys if needed
            break;
        }
    }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 15;
  RCC_OscInitStruct.PLL.PLLN = 144;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 5;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 400000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 9600;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, OUTPUT_1_Pin|OUTPUT_2_Pin|OUTPUT_3_Pin|OUTPUT_4_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : LED_Pin */
  GPIO_InitStruct.Pin = LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LED_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : PA0 PA1 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : CS_Pin */
  GPIO_InitStruct.Pin = CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(CS_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : OUTPUT_1_Pin OUTPUT_2_Pin OUTPUT_3_Pin OUTPUT_4_Pin */
  GPIO_InitStruct.Pin = OUTPUT_1_Pin|OUTPUT_2_Pin|OUTPUT_3_Pin|OUTPUT_4_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : INPUT_8_Pin INPUT_7_Pin INPUT_6_Pin INPUT_5_Pin */
  GPIO_InitStruct.Pin = INPUT_8_Pin|INPUT_7_Pin|INPUT_6_Pin|INPUT_5_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI0_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI0_IRQn);

  HAL_NVIC_SetPriority(EXTI1_IRQn, 2, 0);
  HAL_NVIC_EnableIRQ(EXTI1_IRQn);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
    /* User can add his own implementation to report the HAL error return state */
    __disable_irq();
    while (1)
    {
    }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
       ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

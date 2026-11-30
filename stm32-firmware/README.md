# SafeToken firmware (STM32F411)

Firmware for the SafeToken hardware TOTP token. It generates 6-digit TOTP codes (RFC 6238, HMAC-SHA1, 30 s step), types them into the PC as a USB HID keyboard, and keeps the account list AES-256 encrypted on external SPI flash.

## Hardware

![SafeToken pin map on the STM32F411 Black Pill](docs/pinout.svg)

| Part | Connection |
|---|---|
| MCU | STM32F411CEU6 ("Black Pill"), 25 MHz HSE |
| OLED 128x64 SSD1306 | I2C1: PB8 (SCL), PB9 (SDA) |
| 4x4 keypad | Rows PB0, PB1, PB2, PB10 (out) / columns PB15, PB14, PB13, PB12 (in) |
| W25Qxx SPI flash (encrypted storage) | SPI1: PA5 (SCK), PA6 (MISO), PA7 (MOSI), PA4 (CS) |
| Push button (send code) | PA0, EXTI0 |
| Reed switch (zeroisation / tamper) | PA1, EXTI1 |
| UART link to the desktop app | USART1: PA9 (TX), PA10 (RX), 9600 baud |
| USB | PA11/PA12, USB FS HID keyboard |
| Status LED | PC13 |

The pin map is in [`Final_Exam.ioc`](Final_Exam.ioc). Open it in STM32CubeMX/CubeIDE to see or change it.

## How it works

- **Unlocking:** the 4-digit PIN is joined with 32 random bytes stored on the flash and the MCU's unique ID, then hashed with SHA-256. The hash is the AES-256 key that decrypts the account list.
- **Wrong PINs:** after 10 wrong PINs from the desktop app, the device blocks further logins over UART (`Blocked.`).
- **Zeroisation:** when the reed switch triggers, the device wipes the flash sector, makes new random bytes, and goes back to its factory state. That state has PIN `1234` and one demo account (`JBSWY3DPEHPK3PXP`). Change the PIN from the desktop app right away.
- **Commands from the desktop app** (over UART): `add`, `rem`, `newPIN`, `time`.

## Source layout

```
Core/            app code: main.c, totp.c, crypto.c (SHA-1/HMAC), base32.c,
                 storage.c, W25Qxx.c, ssd1306.c, keypad.c, display_menu.c, ...
cifra/           cifra crypto library (AES, SHA-256, modes)
USB_DEVICE/      USB HID device (CubeMX generated)
Drivers/         STM32F4 HAL + CMSIS (CubeMX generated)
Middlewares/     ST USB device library
Final_Exam.ioc   CubeMX project (pins, clocks, peripherals)
```

The project is named `Final_Exam` inside the IDE because that was its name during the thesis. The name was kept so the build settings still work.

## Build and flash

1. Install **STM32CubeIDE** (made with 1.13.2, STM32Cube FW_F4 V1.28.0).
2. *File → Import → General → Existing Projects into Workspace*, then choose this `stm32-firmware/` folder.
3. Build with *Project → Build Project* (Debug configuration). The output is `Debug/Final_Exam.elf`.
4. Plug in an ST-Link to SWD (PA13/PA14) and run *Run → Debug As → STM32 C/C++ Application*. You can also flash the `.elf`/`.hex` with STM32CubeProgrammer.

Debug launch files (`*.launch`) are not in the repo because they hold paths and the ST-Link serial from one PC. CubeIDE makes a new one the first time you debug.

## Known limitations (thesis prototype)

- AES-CBC uses a fixed IV (`000102…0f`). Every write re-encrypts with the same key and IV.
- `storage.c` uses `malloc`/`realloc` heavily, with little bounds checking.
- The real time comes from the desktop app (`time` command). There is no battery-backed RTC.

## License

This firmware is licensed under [GPL-3.0](LICENSE), because it is built with the GPL-3.0 SSD1306 and FLASH_SECTOR_F4 drivers. See [THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md) for every component.

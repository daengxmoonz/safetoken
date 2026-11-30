# Licenses and third-party notices

## SafeToken's own code

| Part | License |
|---|---|
| `desktop-app/`, `docs/`, and the repository root | [MIT](LICENSE), Copyright (c) 2024 Habib Al Fitrah |
| `stm32-firmware/` | [GPL-3.0](stm32-firmware/LICENSE), Copyright (c) 2024 Habib Al Fitrah |

The firmware is GPL-3.0 because it is built together with the GPL-3.0 components listed below. If you redistribute a firmware binary, you must also make its source available under GPL-3.0.

## Third-party components: firmware (`stm32-firmware/`)

| Component | Files | License |
|---|---|---|
| SSD1306 OLED driver and fonts, by Tilen Majerle and Alexander Lutsai | `Core/Src/ssd1306.c`, `Core/Src/fonts.c`, and their headers | GPL-3.0-or-later |
| FLASH_SECTOR_F4, by ControllersTech | `Core/Src/FLASH_SECTOR_F4.c`, `Core/Inc/FLASH_SECTOR_F4.h` | GPL-3.0 |
| W25Qxx SPI flash driver, by ControllersTech | `Core/Src/W25Qxx.c`, `Core/Inc/W25Qxx.h` | No license stated by the author (educational example) |
| cifra, by Joseph Birr-Pixton | `cifra/` | CC0-1.0 (public domain) |
| STM32F4xx HAL driver, by STMicroelectronics | `Drivers/STM32F4xx_HAL_Driver/` | BSD-3-Clause ([LICENSE.txt](stm32-firmware/Drivers/STM32F4xx_HAL_Driver/LICENSE.txt)) |
| CMSIS, by Arm and STMicroelectronics | `Drivers/CMSIS/` | Apache-2.0 ([LICENSE.txt](stm32-firmware/Drivers/CMSIS/LICENSE.txt)) |
| STM32 USB Device Library, by STMicroelectronics | `Middlewares/ST/` | ST SLA0044 ([LICENSE.txt](stm32-firmware/Middlewares/ST/STM32_USB_Device_Library/LICENSE.txt)) |
| CubeMX-generated startup and system files | `Core/Startup/`, `Core/Src/system_stm32f4xx.c`, `USB_DEVICE/`, and files with STMicroelectronics headers | As stated in each file's header |

## Third-party components: desktop app (`desktop-app/`, release binaries)

NuGet restores these at build time. The release ZIPs include their DLLs.

| Component | Version | License |
|---|---|---|
| AForge.NET (`AForge`, `AForge.Video`, `AForge.Video.DirectShow`) | 2.2.5 | LGPL-3.0 (used unmodified, as dynamically linked DLLs) |
| ZXing.Net (`zxing`, `zxing.presentation`) | 0.16.9 | Apache-2.0 |

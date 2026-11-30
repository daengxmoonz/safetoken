# SafeToken

SafeToken adalah token TOTP berbasis perangkat keras (STM32F411, OLED, keypad, penyimpanan terenkripsi AES-256, zeroisasi via reed switch) beserta aplikasi desktop Windows untuk mengelolanya. Dibuat sebagai Tugas Akhir di Politeknik Siber dan Sandi Negara (2024) dan terdaftar sebagai Hak Cipta DJKI **EC00202491021**.

📖 **Dokumentasi lengkap / panduan pengguna:** https://s.id/safetoken

## Isi repositori

| Folder | Isi |
|---|---|
| [`firmware/`](firmware/) | Source code firmware STM32 (STM32CubeIDE): TOTP, USB HID keyboard, enkripsi AES-256, zeroisasi |
| [`desktop-app/`](desktop-app/) | Source code aplikasi desktop (C# WinForms, .NET Framework 4.7.2, Visual Studio 2022) |
| [`SafeToken_Installer/`](SafeToken_Installer/) | Installer aplikasi desktop (ClickOnce, `setup.exe`) |
| [`SafeToken_Portable/`](SafeToken_Portable/) | Versi portable aplikasi desktop (`SafeToken.exe`) |
| [`docs/`](docs/) | Sumber dokumentasi GitBook (EN & ID) |

## Fitur Utama
- Menghasilkan kode TOTP 6 digit (RFC 6238) dan mengetikkannya otomatis ke PC sebagai keyboard USB.
- Daftar akun disimpan terenkripsi AES-256 di flash eksternal, kuncinya diturunkan dari PIN + ID unik MCU.
- Zeroisasi otomatis saat casing dibuka (reed switch).
- Aplikasi desktop untuk login PIN, tambah akun (manual / scan QR), hapus akun, backup, ganti PIN, dan atur waktu.

## Persyaratan Sistem (aplikasi desktop)
- Sistem Operasi: Windows 7/8/10/11
- .NET Framework 4.7.2
- Ruang Disk: Minimal 15 MB
- RAM: Minimal 512 MB

## Instalasi Aplikasi
### Versi Installer
1. Unduh folder [`SafeToken_Installer/`](SafeToken_Installer/).
2. Jalankan `setup.exe` dan ikuti petunjuk di layar.
3. SafeToken bisa dibuka dari menu Start.

### Versi Portable
1. Unduh folder [`SafeToken_Portable/Release/`](SafeToken_Portable/Release/).
2. Jalankan `SafeToken.exe`, tanpa perlu instalasi.

## Build dari Source
- Firmware: lihat [`firmware/README.md`](firmware/README.md)
- Aplikasi desktop: lihat [`desktop-app/README.md`](desktop-app/README.md)

## Penggunaan
Panduan penggunaan lengkap ada di [https://s.id/safetoken](https://s.id/safetoken).

## Lisensi
SafeToken dilisensikan di bawah [Lisensi MIT](LICENSE). Library pihak ketiga (STM32 HAL/CMSIS, ST USB Device, cifra, AForge.NET, ZXing.Net) mengikuti lisensinya masing-masing.

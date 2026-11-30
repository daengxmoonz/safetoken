# SafeToken

SafeToken adalah token TOTP berbasis perangkat keras (STM32F411, OLED, keypad, penyimpanan terenkripsi AES-256, zeroisasi via reed switch) beserta aplikasi desktop Windows untuk mengelolanya. Dibuat sebagai Tugas Akhir di Politeknik Siber dan Sandi Negara (2024) dan terdaftar sebagai Hak Cipta DJKI **EC00202491021**.

📖 **Dokumentasi / panduan pengguna:** https://s.id/safetoken
⬇️ **Unduh aplikasi desktop:** [Releases](https://github.com/daengxmoonz/safetoken/releases/latest)

## Struktur repositori

```
safetoken/
├── stm32-firmware/   Kode perangkat token (STM32CubeIDE, C)       → GPL-3.0
├── desktop-app/      Kode aplikasi desktop Windows (C#, .NET 4.7.2) → MIT
├── docs/             Sumber dokumentasi GitBook (EN & ID)
├── LICENSE           Lisensi MIT
└── THIRD_PARTY_NOTICES.md
```

| Folder | Isi | Cara build |
|---|---|---|
| [`stm32-firmware/`](stm32-firmware/) | Firmware token: TOTP (RFC 6238), USB HID keyboard, enkripsi AES-256 di flash W25Qxx, OLED, keypad, zeroisasi | [stm32-firmware/README.md](stm32-firmware/README.md) |
| [`desktop-app/`](desktop-app/) | Aplikasi WinForms: login PIN, tambah akun (manual / scan QR), hapus, backup, ganti PIN, atur waktu | [desktop-app/README.md](desktop-app/README.md) |
| [`docs/`](docs/) | Panduan pengguna, tersinkron dengan GitBook | – |

## Fitur Utama
- Menghasilkan kode TOTP 6 digit dan mengetikkannya otomatis ke PC sebagai keyboard USB.
- Daftar akun disimpan terenkripsi AES-256 di flash eksternal, dengan kunci yang diturunkan dari PIN + ID unik MCU.
- Zeroisasi otomatis saat casing dibuka (reed switch).

## Instalasi Aplikasi Desktop
Persyaratan: Windows 7/8/10/11 dan .NET Framework 4.7.2.

Unduh dari halaman [Releases](https://github.com/daengxmoonz/safetoken/releases/latest):

- **`SafeToken-Installer-v1.0.0.4.zip`**: ekstrak file ZIP, jalankan `setup.exe`, lalu ikuti petunjuk di layar. Setelah itu SafeToken bisa dibuka dari menu Start.
- **`SafeToken-Portable-v1.0.0.4.zip`**: ekstrak file ZIP, lalu jalankan `SafeToken.exe`. Tidak perlu instalasi.

## Lisensi
- `desktop-app/`, `docs/`, dan file lain di repo ini: [MIT](LICENSE)
- `stm32-firmware/`: [GPL-3.0](stm32-firmware/LICENSE), karena memakai driver OLED dan flash yang berlisensi GPL-3.0

Daftar komponen pihak ketiga beserta lisensinya ada di [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

© 2024 Habib Al Fitrah

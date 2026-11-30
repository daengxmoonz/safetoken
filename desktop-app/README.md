# SafeToken desktop app (Windows)

A Windows Forms app for managing the SafeToken device over a serial (COM) port. With it you can:

- log in with the device PIN
- add an account, by typing the base32 secret or scanning a QR code (`otpauth://`) with a webcam or an image file
- delete accounts
- back up the account list to a text file
- change the PIN
- set the device clock

## Toolchain

- Visual Studio 2022 with the **.NET desktop development** workload
- .NET Framework 4.7.2
- NuGet packages, which are restored automatically: `AForge`, `AForge.Video`, `AForge.Video.DirectShow` 2.2.5, `ZXing.Net` 0.16.9

## Build

1. Open `SafeToken.sln`.
2. Right-click the solution and pick *Restore NuGet Packages*.
3. Build with *Build → Build Solution* (Release). The output is `SafeToken/bin/Release/SafeToken.exe`.

To make a ClickOnce installer (like the one on the [Releases](https://github.com/daengxmoonz/safetoken/releases) page), use *Project → Publish*. The original signing key is not in the repo. Before publishing, turn on *Sign the ClickOnce manifests* and create your own test certificate under *Project → Properties → Signing*.

## Usage

1. Plug in the device and pick its COM port. The link runs at 9600 baud.
2. Enter the 4-digit PIN.
3. The full user guide is at https://s.id/safetoken.

Prebuilt installer and portable builds are on the [Releases](https://github.com/daengxmoonz/safetoken/releases/latest) page.

> The **Backup** feature writes your TOTP secrets to `BackupKey.txt` as **plain text**. Keep that file somewhere safe. It is in `.gitignore` so it does not get committed by accident.

## Code layout

| File | What it is |
|---|---|
| `Login.cs` | Picking the port, entering the PIN |
| `Home.cs` | Account list and backup |
| `Add.cs` | Adding an account (manual entry or QR) |
| `Delete.cs` | Deleting an account |
| `Settings.cs` | Changing the PIN and setting the time |
| `splashscreen.cs` | Splash screen |

The C# namespace is still `_2FA_Token_Generator_App`, the original project name. The built assembly is `SafeToken.exe`.

## License

[MIT](../LICENSE). AForge.NET (LGPL-3.0) and ZXing.Net (Apache-2.0) are restored from NuGet; see [THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md).

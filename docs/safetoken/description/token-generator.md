# Token Generator

The token generator is the hardware device that securely generates Time-based One-Time Password (TOTP) codes. Its main purpose is to add an extra layer of security to two-factor authentication (2FA) on your accounts. Each code is only valid for a short time, which reduces the risk of account takeover and credential theft.

<figure><img src="../.gitbook/assets/token-top.jpg" alt="Figure 1. Token generator, top view"><figcaption><p>Figure 1. Token generator, top view</p></figcaption></figure>


## Keypad

The device has a 4×4 keypad plus extra keys (17 keys in total), each mapped to an instruction:

| Key | Function |
| --- | --- |
| `0`–`9` | Number keys for entering the PIN |
| `↑` | Select the option above |
| `↓` | Select the option below |
| `←` | Select the option on the left |
| `→` | Select the option on the right |
| `↵` | Enter / confirm selection |
| `B` | Back to the previous menu |
| `S` | Send the TOTP code automatically |

<figure><img src="../.gitbook/assets/token-side.jpg" alt="Figure 2. Token generator, side view"><figcaption><p>Figure 2. Token generator, side view</p></figcaption></figure>


<figure><img src="../.gitbook/assets/token-connected-pc.jpg" alt="Figure 3. Token generator connected to a PC/laptop"><figcaption><p>Figure 3. Token generator connected to a PC/laptop</p></figcaption></figure>


## Ports and sensors

| Part | Function |
| --- | --- |
| **USB TTL port** | Connects the token generator to a PC/laptop so you can configure it with the SafeToken desktop application. |
| **USB A port** | Connects the token generator to another device (PC, laptop, or phone) to send the code automatically. |
| **USB C port** | An alternative to the USB A port for sending the code automatically. |
| **Reed switch** | Detects when the case is opened and triggers **zeroisation**, which wipes the stored secret keys. |
| **Display** | OLED screen that shows menus, the account list, and the current code. |

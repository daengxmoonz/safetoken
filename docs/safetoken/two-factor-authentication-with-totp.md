# How 2FA with TOTP works

1. You enable 2FA on the platform you want to protect and receive a **secret key** from its server (usually as a QR code).
2. You register the secret key in the token generator through the **desktop application**. The token generator stores it in encrypted flash memory.
3. When you sign in, you first enter your username and password (or another first factor).
4. The server asks for a **one-time code** as the second factor.
5. You use the token generator to generate the TOTP code for that account.
6. The code is shown on the token's display, and it can be **sent automatically** when the token is connected to your PC/laptop.
7. The server checks the code. If it is valid, you are signed in.

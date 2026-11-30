# Two Factor Authentication Process Mechanism With TOTP

1. The user registers for 2FA on the desired platform and receives the secret key from the server.
2. The user registers the secret key into the token generator via the desktop application. The token generator then stores the secret key in encrypted flash memory.
3. When logging in, the user accesses the account by entering a username and password or by any other first factor authentication method.
4. The server prompts the user to enter an OTP code as the second step of authentication.
5. The user uses the token generator to generate the TOTP code of the registered account.
6. The generated TOTP code is displayed on the token generator screen and can be sent automatically if the token generator is connected to a PC/Laptop.
7. The platform server verifies the entered TOTP code. If valid, the user will be granted access to the account.

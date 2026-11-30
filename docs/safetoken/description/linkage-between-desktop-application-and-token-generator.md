# Linkage between Desktop Application and Token Generator

The desktop application and token generator are interconnected in the process of configuring and managing TOTP codes. When the user wants to enter or update the secret key, the desktop application will:

1. Encrypt the secret key with AES-256.
2. Send the encrypted secret key to the token generator via USB connection.
3. The token generator then stores the secret key in flash memory for use in generating TOTP codes

The relationship between these two components ensures that SafeToken can be operated securely and efficiently, with all necessary settings made from the desktop application.

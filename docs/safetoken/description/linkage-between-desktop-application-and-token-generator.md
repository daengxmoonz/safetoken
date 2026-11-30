# Linkage between Desktop Application and Token Generator

The desktop application and the token generator work together to configure and manage TOTP codes. When you add or update a secret key, the desktop application:

1. **Encrypts** the secret key with **AES-256**.
2. **Sends** the encrypted secret key to the token generator over USB.
3. The token generator **stores** the key in its flash memory, ready to generate TOTP codes.

This way SafeToken can be operated safely and efficiently, with every setting managed from the desktop application.

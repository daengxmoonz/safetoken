# Keterkaitan Aplikasi Desktop dan Token Generator

Aplikasi desktop dan token generator saling berhubungan dalam proses konfigurasi dan pengelolaan kode TOTP. Saat pengguna memasukkan atau memperbarui secret key, aplikasi desktop akan:

1. **Mengenkripsi** secret key dengan **AES-256**.
2. **Mengirim** secret key yang sudah terenkripsi ke token generator melalui USB.
3. Token generator **menyimpan** secret key di memori flash untuk dipakai membangkitkan kode TOTP.

Dengan begitu SafeToken dapat dioperasikan secara aman dan efisien, dan semua pengaturan dilakukan dari aplikasi desktop.

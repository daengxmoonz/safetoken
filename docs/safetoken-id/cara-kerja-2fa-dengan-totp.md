# Cara kerja 2FA dengan TOTP

1. Pengguna mengaktifkan 2FA di platform yang diinginkan dan menerima **secret key** dari server (biasanya berupa QR code).
2. Pengguna mendaftarkan secret key ke token generator melalui **aplikasi desktop**. Token generator menyimpannya di memori flash yang terenkripsi.
3. Saat login, pengguna memasukkan username dan password (atau metode autentikasi faktor pertama lainnya).
4. Server meminta **kode OTP** sebagai langkah kedua autentikasi.
5. Pengguna memakai token generator untuk membangkitkan kode TOTP akun tersebut.
6. Kode tampil di layar token generator, dan dapat **dikirim otomatis** apabila token terhubung dengan PC/laptop.
7. Server memverifikasi kode. Jika valid, pengguna diberi akses ke akun.

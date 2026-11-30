---
description: Secure Time-based One-Time Password (TOTP) Token Generator berbasis HMAC-SHA1
---

# SafeToken

<figure><img src=".gitbook/assets/cover.jpg" alt="Token generator SafeToken terhubung dengan aplikasi desktop"><figcaption><p>Token generator SafeToken terhubung dengan aplikasi desktop</p></figcaption></figure>


**SafeToken** adalah perangkat token yang membangkitkan Time-based One-Time Password (TOTP) berbasis HMAC-SHA1, dilengkapi aplikasi desktop untuk mengaturnya. SafeToken menambahkan faktor kedua (2FA) di platform yang mendukung aplikasi authenticator, seperti Google, Facebook, dan Instagram.

## Latar belakang

Di era digital yang semakin maju, keamanan akun pengguna menjadi sangat penting, terutama dengan meningkatnya ancaman kejahatan siber seperti pencurian kredensial. Metode autentikasi tradisional seperti kata sandi sering kali tidak lagi memadai untuk melindungi data sensitif. Sebagai tanggapan, autentikasi dua faktor (2FA) menjadi solusi yang efektif untuk meningkatkan keamanan.

Salah satu bentuk 2FA yang paling populer adalah **Time-based One-Time Password (TOTP)**. TOTP menghasilkan kata sandi sekali pakai dari kombinasi secret key dan timestamp, sehingga memberikan lapisan keamanan tambahan yang dinamis dan sulit dipecahkan. TOTP terbukti meningkatkan keamanan akses ke berbagai layanan digital, dari media sosial hingga perbankan online.

Aplikasi 2FA berbasis TOTP seperti Google Authenticator memang sudah banyak digunakan, tetapi tetap rentan terhadap serangan yang lebih canggih, seperti pencurian data melalui malware. Selain itu, perangkat keras token generator di pasaran sering kali mahal dan terbatas fungsinya.

Karena itu dibutuhkan token generator berbasis TOTP yang **aman, terjangkau, dan mudah digunakan**. Dengan mempertimbangkan keamanan fisik dan informasi serta teknologi yang efisien, perangkat ini dirancang untuk melindungi akun pribadi pengguna di berbagai platform.

## Tujuan panduan ini

Panduan ini memberikan petunjuk yang lengkap dan mudah dipahami, baik untuk pengguna baru maupun yang sudah berpengalaman, dalam menggunakan token generator SafeToken dan aplikasi desktopnya. Tujuannya:

1. **Memperkenalkan konsep dasar** token generator dan aplikasi desktop: cara kerja autentikasi TOTP dan mengapa hal ini penting.
2. **Memberikan petunjuk langkah demi langkah** untuk setiap fitur, mulai dari mengatur perangkat dan mendaftarkan akun hingga menghasilkan kode dan login.
3. **Membantu mengatasi kendala** yang mungkin muncul, lewat bagian troubleshooting berisi solusi praktis.
4. **Memastikan semua fitur termanfaatkan**, dari autentikasi dasar hingga manajemen akun dan pengaturan perangkat.

{% hint style="info" %}
Baru pertama kali? Mulai dari [Cara kerja 2FA dengan TOTP](cara-kerja-2fa-dengan-totp.md), lalu ikuti [Panduan Aplikasi Desktop](panduan-aplikasi-desktop/README.md) untuk mendaftarkan akun pertama Anda.
{% endhint %}

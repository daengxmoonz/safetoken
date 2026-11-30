# Token Generator

Token generator adalah perangkat keras untuk menghasilkan kode Time-based One-Time Password (TOTP) secara aman. Tujuan utamanya memberikan lapisan keamanan tambahan pada autentikasi dua faktor (2FA). Kode yang dihasilkan hanya berlaku dalam waktu singkat, sehingga memperkecil risiko peretasan atau pencurian kredensial.

<figure><img src="../.gitbook/assets/token-top.jpg" alt="Gambar 1. Token generator dari atas"><figcaption><p>Gambar 1. Token generator dari atas</p></figcaption></figure>


## Keypad

Perangkat memiliki keypad 4×4 ditambah tombol tambahan (total 17 tombol), masing-masing mewakili satu instruksi:

| Tombol | Fungsi |
| --- | --- |
| `0`–`9` | Angka untuk memasukkan PIN |
| `↑` | Memilih pilihan atas |
| `↓` | Memilih pilihan bawah |
| `←` | Memilih pilihan kiri |
| `→` | Memilih pilihan kanan |
| `↵` | Enter / konfirmasi pilihan |
| `B` | Kembali ke menu sebelumnya |
| `S` | Mengirim kode TOTP secara otomatis |

<figure><img src="../.gitbook/assets/token-side.jpg" alt="Gambar 2. Token generator dari samping"><figcaption><p>Gambar 2. Token generator dari samping</p></figcaption></figure>


<figure><img src="../.gitbook/assets/token-connected-pc.jpg" alt="Gambar 3. Token generator saat terhubung dengan PC/laptop"><figcaption><p>Gambar 3. Token generator saat terhubung dengan PC/laptop</p></figcaption></figure>


## Port dan sensor

| Bagian | Fungsi |
| --- | --- |
| **Port USB TTL** | Menghubungkan token generator dengan PC/laptop agar bisa dikonfigurasi lewat aplikasi desktop SafeToken. |
| **Port USB A** | Menghubungkan token generator dengan perangkat lain (PC, laptop, atau HP) untuk mengirim kode secara otomatis. |
| **Port USB C** | Alternatif dari port USB A untuk mengirim kode secara otomatis. |
| **Reed switch** | Sensor yang mendeteksi saat casing dibuka lalu menjalankan **zeroisation** (menghapus secret key yang tersimpan). |
| **Layar** | Layar OLED untuk menampilkan menu, daftar akun, dan kode yang berlaku. |

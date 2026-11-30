# Halaman Settings

<figure><img src="../.gitbook/assets/app-settings.jpg" alt="Gambar 24. Tampilan awal halaman Settings"><figcaption><p>Gambar 24. Tampilan awal halaman Settings</p></figcaption></figure>


Di halaman ini pengguna dapat mengubah PIN untuk membuka token generator dan mengatur waktu untuk sinkronisasi TOTP. Waktu yang tepat memastikan kode yang dihasilkan selalu akurat.

## Pengaturan waktu

Waktu dapat diatur dengan dua format: **timestamp (Unix)** atau **datetime**.

Contohnya, untuk menyamakan waktu token dengan waktu saat ini, buka [epochconverter.com/clock](https://www.epochconverter.com/clock) atau situs lain yang menampilkan Unix timestamp **GMT+0** secara realtime.

<figure><img src="../.gitbook/assets/app-epoch.jpg" alt="Gambar 25. Website realtime timestamp"><figcaption><p>Gambar 25. Website realtime timestamp</p></figcaption></figure>


Masukkan timestamp tersebut ke kolom yang tersedia, sesuaikan dengan timestamp yang sedang berjalan, lalu tekan **Set Time**.

<figure><img src="../.gitbook/assets/app-set-time.jpg" alt="Gambar 26. Input timestamp untuk mengatur waktu"><figcaption><p>Gambar 26. Input timestamp untuk mengatur waktu</p></figcaption></figure>


{% hint style="warning" %}
Timestamp yang dimasukkan saat menekan **Set Time** wajib sama dengan timestamp yang sedang berjalan agar waktu tersinkronisasi.
{% endhint %}

## Pengaturan PIN

Masukkan **PIN lama**, lalu **PIN baru** dan **konfirmasi PIN baru**, kemudian tekan **Change PIN**.

<figure><img src="../.gitbook/assets/app-change-pin.jpg" alt="Gambar 27. Perubahan PIN lama dan PIN baru"><figcaption><p>Gambar 27. Perubahan PIN lama dan PIN baru</p></figcaption></figure>


Setelah berhasil, muncul notifikasi bahwa PIN telah diganti.

<figure><img src="../.gitbook/assets/app-change-pin-ok.jpg" alt="Gambar 28. Notifikasi PIN berhasil diganti"><figcaption><p>Gambar 28. Notifikasi PIN berhasil diganti</p></figcaption></figure>


# Troubleshooting

<details>

<summary>Token generator tidak menyala</summary>

Kemungkinan sumber daya tidak terhubung dengan baik. Periksa baterai atau kabel USB.

</details>

<details>

<summary>Kode TOTP yang dihasilkan tidak valid</summary>

Pastikan waktu token generator sesuai dengan Unix timestamp saat ini (GMT+0). Timestamp dapat dilihat di menu Generate Code, dan diperbaiki di [Halaman Settings](panduan-aplikasi-desktop/halaman-settings.md).

Jika masih tidak valid, periksa kembali secret key yang didaftarkan.

</details>

<details>

<summary>Aplikasi desktop tidak dapat terhubung dengan token generator</summary>

Pastikan token generator terhubung dengan PC/laptop melalui port Mini USB (USB TTL), dan periksa di Device Manager apakah token sudah terdeteksi sebagai USB Serial Port.

</details>

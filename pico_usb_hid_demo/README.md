# Pico USB HID Demo

Demo Raspberry Pi Pico (RP2040) dengan CMake dan Pico SDK. Target build saat ini memakai `main.c`, yang menginisialisasi SPI dan mencetak `Hello, world!` setiap detik.

`pico_usb_hid_demo.c` adalah contoh terpisah yang mengirim input keyboard USB ke Windows, menjalankan PowerShell, mengambil skrip dari internet, dan mencoba merespons prompt elevasi secara otomatis. File ini **tidak** termasuk dalam target CMake saat ini.

> **Peringatan:** Jangan gunakan otomasi HID pada perangkat atau komputer tanpa izin eksplisit. Kode HID dapat mengetik dan menjalankan perintah dengan konteks pengguna yang sedang masuk. Tinjau dan verifikasi semua kode serta sumber skrip jarak jauh sebelum penggunaan; lakukan pengujian hanya di lingkungan terisolasi yang Anda miliki.

## Prasyarat

- Raspberry Pi Pico / RP2040
- CMake, toolchain ARM, dan Raspberry Pi Pico SDK

Target board yang dikonfigurasi adalah `pico`.

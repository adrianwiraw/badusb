# Pico USB HID Demo

Demo keyboard USB HID untuk Raspberry Pi Pico (RP2040), dibangun dengan CMake, Pico SDK, dan TinyUSB. Setelah host mengenali perangkat, firmware menunggu lima detik lalu mengetik teks tetap `Pico USB HID demo` satu kali ke jendela yang sedang aktif. Firmware tidak membuka aplikasi, menjalankan perintah, atau mengakses jaringan.

## Prasyarat

- Raspberry Pi Pico / RP2040
- CMake, toolchain ARM, Raspberry Pi Pico SDK, dan TinyUSB

Target board yang dikonfigurasi adalah `pico`. Untuk pengujian, buka editor teks kosong pada perangkat milik Anda dan pastikan jendelanya aktif sebelum menghubungkan Pico.

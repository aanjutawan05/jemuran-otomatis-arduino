# Jemuran Otomatis Arduino

Program jemuran otomatis menggunakan Arduino Uno R3, sensor hujan, LDR, LCD 16x2 I2C, LED indikator, button, dan motor stepper 28BYJ-48 dengan driver ULN2003.

## Perilaku

- Hujan: jemuran masuk.
- Cerah: jemuran keluar.
- Motor bergerak: LED hijau menyala.
- Motor berhenti: LED merah menyala.
- Button: menghentikan atau melanjutkan mode otomatis.

## Komponen

- Arduino Uno R3/SMD
- Sensor hujan dengan output analog
- Modul LDR dengan output analog
- LCD 16x2 I2C
- Motor stepper 28BYJ-48 + ULN2003
- LED hijau dan merah, masing-masing resistor 220 ohm
- Push button

## Pin

| Komponen | Pin Arduino |
|---|---|
| Sensor hujan AO | A0 |
| LDR AO | A1 |
| Button | D2 ke GND |
| LED hijau | D6 |
| LED merah | D7 |
| ULN2003 IN1-IN4 | D8-D11 |
| LCD SDA/SCL | A4/A5 |

## Instalasi

1. Buka `src/jemuran_otomatis.ino` di Arduino IDE.
2. Pilih board Arduino Uno dan port yang sesuai.
3. Install library `LiquidCrystal_I2C`.
4. Upload program.
5. Buka Serial Monitor pada 9600 baud untuk kalibrasi sensor.
6. Sesuaikan `BATAS_HUJAN`, `BATAS_CERAH`, dan `POSISI_KELUAR` bila diperlukan.

## Catatan keselamatan

Gunakan catu daya 5V yang cukup untuk motor. Satukan GND catu daya motor dengan GND Arduino. Jangan memberi beban motor langsung dari pin 5V Arduino jika sumber dayanya tidak cukup.

## Batasan pengujian

Program belum dapat diuji secara fisik tanpa rangkaian Arduino dan sensor. Setelah upload, uji sensor hujan, LDR, arah motor, batas mekanis rel, dan tombol secara bertahap.

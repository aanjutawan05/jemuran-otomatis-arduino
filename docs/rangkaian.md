# Panduan rangkaian

1. Hubungkan AO sensor hujan ke A0.
2. Hubungkan AO modul LDR ke A1.
3. Hubungkan button antara D2 dan GND. Program memakai INPUT_PULLUP.
4. Hubungkan LED hijau ke D6 melalui resistor 220 ohm.
5. Hubungkan LED merah ke D7 melalui resistor 220 ohm.
6. Hubungkan ULN2003 IN1, IN2, IN3, IN4 ke D8, D9, D10, D11.
7. Hubungkan LCD I2C: SDA ke A4 dan SCL ke A5.
8. Hubungkan GND motor dan GND Arduino bersama-sama.

Jika LCD tidak tampil, ubah alamat `0x27` menjadi `0x3F` pada program.

Sensor hujan dan LDR dapat memiliki arah nilai yang berbeda. Gunakan Serial Monitor untuk mengetahui nilai saat kering, basah, gelap, dan terang sebelum menentukan batas sensor.

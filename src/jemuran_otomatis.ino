#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Stepper.h>

const int PIN_SENSOR_HUJAN = A0;
const int PIN_LDR = A1;
const int PIN_BUTTON = 2;
const int LED_HIJAU = 6;
const int LED_MERAH = 7;
const int MOTOR_IN1 = 8;
const int MOTOR_IN2 = 9;
const int MOTOR_IN3 = 10;
const int MOTOR_IN4 = 11;

const int LANGKAH_PER_PUTARAN = 2048;
const long POSISI_MASUK = 0;
const long POSISI_KELUAR = 4096;
const int KECEPATAN_MOTOR = 12;

// Sesuaikan setelah melihat nilai pada Serial Monitor.
const int BATAS_HUJAN = 500;
const int BATAS_CERAH = 600;

Stepper motor(LANGKAH_PER_PUTARAN, MOTOR_IN1, MOTOR_IN3, MOTOR_IN2, MOTOR_IN4);
LiquidCrystal_I2C lcd(0x27, 16, 2);

long posisiMotor = POSISI_MASUK;
bool motorBerhentiManual = false;
bool statusButtonTerakhir = HIGH;
unsigned long waktuDebounce = 0;
const unsigned long DELAY_DEBOUNCE = 50;

void bacaTombol() {
  bool statusButton = digitalRead(PIN_BUTTON);
  if (statusButton != statusButtonTerakhir) waktuDebounce = millis();
  if (millis() - waktuDebounce > DELAY_DEBOUNCE) {
    if (statusButton == LOW && statusButtonTerakhir == HIGH) {
      motorBerhentiManual = !motorBerhentiManual;
    }
  }
  statusButtonTerakhir = statusButton;
}

void ledBergerak() {
  digitalWrite(LED_HIJAU, HIGH);
  digitalWrite(LED_MERAH, LOW);
}

void ledBerhenti() {
  digitalWrite(LED_HIJAU, LOW);
  digitalWrite(LED_MERAH, HIGH);
}

void tampilkanLCD(int hujan, int ldr, bool sedangHujan, bool sedangCerah) {
  lcd.setCursor(0, 0);
  if (motorBerhentiManual) lcd.print("STOP MANUAL     ");
  else if (sedangHujan) lcd.print("HUJAN           ");
  else if (sedangCerah) lcd.print("CERAH           ");
  else lcd.print("MENUNGGU        ");

  lcd.setCursor(0, 1);
  lcd.print("H:");
  lcd.print(hujan);
  lcd.print(" L:");
  lcd.print(ldr);
  lcd.print("       ");
}

void gerakkanKePosisi(long target) {
  long selisih = target - posisiMotor;
  if (selisih == 0) {
    ledBerhenti();
    return;
  }

  int arah = selisih > 0 ? 1 : -1;
  ledBergerak();

  while (posisiMotor != target) {
    bacaTombol();
    if (motorBerhentiManual) {
      ledBerhenti();
      return;
    }

    motor.step(arah);
    posisiMotor += arah;

    if (posisiMotor <= POSISI_MASUK) posisiMotor = POSISI_MASUK;
    if (posisiMotor >= POSISI_KELUAR) posisiMotor = POSISI_KELUAR;
  }
  ledBerhenti();
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(LED_HIJAU, OUTPUT);
  pinMode(LED_MERAH, OUTPUT);
  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);
  pinMode(MOTOR_IN3, OUTPUT);
  pinMode(MOTOR_IN4, OUTPUT);

  motor.setSpeed(KECEPATAN_MOTOR);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Jemuran Otomatis");
  lcd.setCursor(0, 1);
  lcd.print("Memulai...");
  delay(2000);
  ledBerhenti();
}

void loop() {
  bacaTombol();
  int nilaiHujan = analogRead(PIN_SENSOR_HUJAN);
  int nilaiLDR = analogRead(PIN_LDR);
  bool sedangHujan = nilaiHujan < BATAS_HUJAN;
  bool sedangCerah = nilaiLDR > BATAS_CERAH && !sedangHujan;

  tampilkanLCD(nilaiHujan, nilaiLDR, sedangHujan, sedangCerah);
  Serial.print("Hujan: ");
  Serial.print(nilaiHujan);
  Serial.print(" | LDR: ");
  Serial.println(nilaiLDR);

  if (!motorBerhentiManual) {
    if (sedangHujan) gerakkanKePosisi(POSISI_MASUK);
    else if (sedangCerah) gerakkanKePosisi(POSISI_KELUAR);
    else ledBerhenti();
  } else {
    ledBerhenti();
  }

  delay(500);
}

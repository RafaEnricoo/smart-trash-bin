#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// --- KONFIGURASI PIN DAN VARIABEL ---

// Sensor luar
#define TRIG_PIN 10
#define ECHO_PIN 11

// Sensor dalam
#define TRIG_DALAM 6
#define ECHO_DALAM 7

#define SERVO_PIN 9
#define JARAK_BUKA 45      // cm
#define JARAK_PENUH 15      // cm

Servo servo;
LiquidCrystal_I2C lcd(0x27, 16, 2);

bool tutupTerbuka = false;
bool penuh = false;

enum StateLCD {
  MENUNGGU,
  TERBUKA,
  TUTUP
};
StateLCD stateLCD = MENUNGGU;

unsigned long waktuMulaiTutup = 0;
const unsigned long delayTutup = 3000;           // delay sebelum tutup (3 detik)
const unsigned long durasiTerimaKasih = 2000;    // durasi "Terima Kasih"
const unsigned long durasiPenuh = 3000;          // durasi "Sampah Penuh"

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(TRIG_DALAM, OUTPUT);
  pinMode(ECHO_DALAM, INPUT);

  servo.attach(SERVO_PIN);
  servo.write(0);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Tempat Sampah");
  lcd.setCursor(0, 1);
  lcd.print("Otomatis Ready");
  delay(2000);
  lcd.clear();
}

float bacaJarak(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long durasi = pulseIn(echoPin, HIGH, 30000); // timeout 30ms
  float jarak = durasi * 0.034 / 2;
  return jarak;
}

void bukaTutup() {
  if (!penuh) {
    servo.write(140);
    tutupTerbuka = true;
  }
}

void tutupTutup() {
  servo.write(0);
  tutupTerbuka = false;
}

void loop() {
  float jarakLuar = bacaJarak(TRIG_PIN, ECHO_PIN);
  float jarakDalam = bacaJarak(TRIG_DALAM, ECHO_DALAM);

  penuh = jarakDalam <= JARAK_PENUH && jarakDalam > 0;

  Serial.print("Jarak Luar: ");
  Serial.print(jarakLuar);
  Serial.print(" | Jarak Dalam: ");
  Serial.println(jarakDalam);

  switch (stateLCD) {
    case MENUNGGU:
      if (penuh) {
        lcd.setCursor(0, 0);
        lcd.print("Sampah telah    ");
        lcd.setCursor(0, 1);
        lcd.print("penuh           ");
      } else if (jarakLuar <= JARAK_BUKA && jarakLuar > 0) {
        bukaTutup();
        stateLCD = TERBUKA;
      } else {
        lcd.setCursor(0, 0);
        lcd.print("Sampah? Disini! ");
        lcd.setCursor(0, 1);
        lcd.print("                ");
      }
      break;

    case TERBUKA:
      if (jarakLuar > JARAK_BUKA || jarakLuar == 0) {
        waktuMulaiTutup = millis();
        stateLCD = TUTUP;
      } else {
        lcd.setCursor(0, 0);
        lcd.print("Silakan Buang   ");
        lcd.setCursor(0, 1);
        lcd.print("Sampah Anda     ");
      }
      break;

    case TUTUP:
      if (jarakLuar <= JARAK_BUKA && jarakLuar > 0) {
        bukaTutup();
        stateLCD = TERBUKA;
      } else if (millis() - waktuMulaiTutup >= delayTutup) {
        tutupTutup();
        lcd.setCursor(0, 0);
        lcd.print("Terima Kasih!   ");
        lcd.setCursor(0, 1);
        lcd.print("                ");
        delay(durasiTerimaKasih);

        if (penuh) {
          tutupTutup();
          lcd.setCursor(0, 0);
          lcd.print("Sampah telah    ");
          lcd.setCursor(0, 1);
          lcd.print("Penuh!          ");
          delay(durasiPenuh);
        }

        stateLCD = MENUNGGU;
      } else {
        lcd.setCursor(0, 0);
        lcd.print("Silakan Buang   ");
        lcd.setCursor(0, 1);
        lcd.print("Sampah Anda     ");
      }
      break;
  }

  delay(200);
}

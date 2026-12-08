#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int warnStateLedPin = 3;
const int normalStateLedPin = 4;
const int relayPin = 6;
const int buzzPin = 5;
const int Nguong_khoi = 700;
const int Nguong_khoang = 10;
int warnInterval = 3000;
unsigned long prevMillis = 0;
unsigned long prevMillis1 = 0;
int anaKhoi;
long digDistKhoang;
LiquidCrystal_I2C lcd(0x27, 16, 2);
void hienThiLCD(int khoi, long khoangCach) {
  lcd.setCursor(0, 0);
  lcd.print("Khoi: ");
  lcd.print(khoi);
  lcd.print("    ");

  lcd.setCursor(0, 1);
  lcd.print("KC: ");
  lcd.print(khoangCach);
  lcd.print(" cm    ");
}

void batCanhBao(){
  digitalWrite(warnStateLedPin, HIGH);
  digitalWrite(normalStateLedPin, LOW);
  digitalWrite(relayPin, HIGH);
  tone(buzzPin, 330, 3000 );
}

void tatCanhBao(){
  digitalWrite(normalStateLedPin, HIGH);
  digitalWrite(warnStateLedPin, LOW);
  digitalWrite(relayPin, LOW);
  digitalWrite(buzzPin,LOW);
}

void setup() {
  Serial.begin(9600);
  initKhoi();
  initSieuam();
  lcd.init();
  lcd.backlight();
  pinMode(normalStateLedPin, OUTPUT);
  pinMode(warnStateLedPin, OUTPUT);
  pinMode(relayPin, OUTPUT);
  pinMode(buzzPin, OUTPUT);
  digitalWrite(normalStateLedPin, HIGH);
  digitalWrite(warnStateLedPin, LOW);
  digitalWrite(relayPin, LOW);
}

void loop() {
  unsigned long currentMillis = millis();
  anaKhoi = readKhoi();
  digDistKhoang = readKhoangCach();
  hienThiLCD(anaKhoi, digDistKhoang);
  if (anaKhoi > Nguong_khoi && digDistKhoang < Nguong_khoang) {
    if (currentMillis - prevMillis >= warnInterval){
      prevMillis = currentMillis;
      batCanhBao();
      Serial.println("PHAT HIEN NGUOI HUT THUOC!!!!");
    }
  }
  else {
    tatCanhBao();
  }
  if (currentMillis - prevMillis1 >= warnInterval){
    readKhoi();
    readKhoangCach();
  }
}





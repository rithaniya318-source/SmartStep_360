#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>

hd44780_I2Cexp lcd;

const int piezoPin = A0;

// Voltage divider: two equal 10k resistors
const float DIVIDER_RATIO = 2.0;
const float ADC_REFERENCE = 5.0;

void setup() {
  Serial.begin(9600);
  Wire.begin();

  lcd.begin(16, 2);
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("SMARTSTEP 360");

  lcd.setCursor(0, 1);
  lcd.print("Energy Monitor");

  delay(2000);
  lcd.clear();
}

void loop() {

  int sensorValue = analogRead(piezoPin);

  float adcVoltage =
    sensorValue * (ADC_REFERENCE / 1023.0);

  float piezoVoltage =
    adcVoltage * DIVIDER_RATIO;

  lcd.setCursor(0, 0);
  lcd.print("Piezo Voltage:");

  lcd.setCursor(0, 1);
  lcd.print(piezoVoltage, 2);
  lcd.print(" V       ");

  Serial.print("Piezo Voltage: ");
  Serial.print(piezoVoltage, 2);
  Serial.println(" V");

  delay(300);
}

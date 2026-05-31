#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pins
const int voltagePin = A2;
const int currentPin = A0;

// ADC settings
const float vRef = 5.0;
const int adcMax = 1023;

// Voltage sensor ratio (0–25V module)
const float voltageRatio = 5.0;

// ACS712 30A sensitivity
const float sensitivity = 0.066;

// Adjust after calibration if needed
float offsetVoltage = 2.50;

void setup()
{
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("Solar Monitor");
  
  lcd.setCursor(0,1);
  lcd.print("Starting...");
  
  delay(2000);

  lcd.clear();
}

void loop()
{
  // ===== VOLTAGE =====

  int voltageRaw = analogRead(voltagePin);

  float sensorVoltage =
      (voltageRaw * vRef) / adcMax;

  float solarVoltage =
      sensorVoltage * voltageRatio;

  // ===== CURRENT =====

  long total = 0;

  for(int i=0; i<100; i++)
  {
    total += analogRead(currentPin);
    delay(2);
  }

  float avgADC = total / 100.0;

  float currentVoltage =
      (avgADC * vRef) / adcMax;

  float solarCurrent =
      (currentVoltage - offsetVoltage)
      / sensitivity;

  // Remove tiny fluctuations
  if(abs(solarCurrent) < 0.15)
  {
    solarCurrent = 0.0;
  }

  // Fix negative direction issue
  if(solarCurrent < 0)
  {
    solarCurrent = -solarCurrent;
  }

  // ===== LCD =====

  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("V:");
  lcd.print(solarVoltage,2);
  lcd.print("V");

  lcd.setCursor(0,9);
  lcd.print("I:");
  lcd.print(solarCurrent,2);

  lcd.setCursor(0,1);
  lcd.print("Current:");
  lcd.print(solarCurrent,2);
  lcd.print("A");

// ===== SERIAL =====
Serial.print("Volt=");
Serial.print(solarVoltage, 2);
Serial.print("V  Curr=");
Serial.print(solarCurrent, 2);
Serial.println("A");
  delay(1000);
}

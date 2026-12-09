
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Pin connections
#define TEMP_SENSOR 2
#define RELAY_PIN 7

// Temperature sensor setup
OneWire oneWire(TEMP_SENSOR);
DallasTemperature sensors(&oneWire);

// LCD address (commonly 0x27)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Temperature settings
const float FAN_ON_TEMP = 47.0;
const float FAN_OFF_TEMP = 40.0;

// Change to HIGH if your relay is active HIGH
const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

bool fanStatus = false;

void setup() {
  Serial.begin(9600);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);

  sensors.begin();

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("EV BATTERY");
  lcd.setCursor(0, 1);
  lcd.print("COOLING SYSTEM");

  delay(2000);
  lcd.clear();
}

void loop() {

  sensors.requestTemperatures();

  float temperature = sensors.getTempCByIndex(0);

  // Check sensor connection
  if (temperature == DEVICE_DISCONNECTED_C ||
      temperature < -55 || temperature > 125) {

    fanStatus = false;
    digitalWrite(RELAY_PIN, RELAY_OFF);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("SENSOR ERROR");
    lcd.setCursor(0, 1);
    lcd.print("CHECK SENSOR");

    Serial.println("Temperature sensor error");

    delay(1000);
    return;
  }

  // Automatic cooling control
  if (temperature >= FAN_ON_TEMP) {
    fanStatus = true;
  }

  if (temperature <= FAN_OFF_TEMP) {
    fanStatus = false;
  }

  // Control relay and fan
  digitalWrite(RELAY_PIN,
               fanStatus ? RELAY_ON : RELAY_OFF);

  // Display temperature
  lcd.setCursor(0, 0);
  lcd.print("TEMP: ");
  lcd.print(temperature, 1);
  lcd.print((char)223);
  lcd.print("C   ");

  // Display cooling status
  lcd.setCursor(0, 1);

  if (fanStatus) {
    lcd.print("COOLING: ON     ");
  } else {
    lcd.print("COOLING: OFF    ");
  }

  // Serial monitor output
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" C | Fan: ");

  Serial.println(fanStatus ? "ON" : "OFF");

  delay(1000);
}

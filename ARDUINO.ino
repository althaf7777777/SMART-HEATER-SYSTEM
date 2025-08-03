#include <OneWire.h>
#include <DallasTemperature.h>
#include <LiquidCrystal_I2C.h>

#define ONE_WIRE_BUS 4
#define HEATER_PIN 2
#define BUZZER_PIN 3

enum HeaterState
{
  IDLE,
  HEATING,
  STABILIZING,
  TARGET_REACHED,
  OVERHEAT,
  LOW_TEMP
};

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
LiquidCrystal_I2C lcd(0x27, 16, 2);
HeaterState currentState = IDLE;

float previousTemp = 0.0;

void displayState(float temp, HeaterState state)
{
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temp, 1);
  lcd.print((char)223);
  lcd.print("C");

  lcd.setCursor(0, 1);
  switch (state)
  {
    case IDLE: lcd.print("State: IDLE"); break;
    case HEATING: lcd.print("State: HEATING"); break;
    case STABILIZING: lcd.print("State: STABILIZ"); break;
    case TARGET_REACHED: lcd.print("State: TARGET OK"); break;
    case OVERHEAT: lcd.print("!! OVERHEAT !!"); break;
    case LOW_TEMP: lcd.print("LOW TEMPERATURE"); break;
  }
}

void setup()
{
  Serial.begin(9600);
  sensors.begin();
  lcd.begin(16, 2);
  lcd.backlight();
  pinMode(HEATER_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(HEATER_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  lcd.print("Heater System");
  delay(1000);
}

void loop()
{
  sensors.requestTemperatures();
  float temp = sensors.getTempCByIndex(0);

  bool rising = temp > previousTemp;
  bool falling = temp < previousTemp;

  if (temp < 16.0)
  {
    currentState = LOW_TEMP;
    digitalWrite(HEATER_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);
  }
  else if (temp < 25.0 && rising)
  {
    currentState = HEATING;
    digitalWrite(HEATER_PIN, HIGH);
    digitalWrite(BUZZER_PIN, LOW);
  }
  else if (temp >= 25.0 && temp < 30.0 && rising)
  {
    currentState = HEATING;
    digitalWrite(HEATER_PIN, HIGH);
    digitalWrite(BUZZER_PIN, LOW);
  }
  else if (temp >= 30.0 && temp < 35.0 && rising)
  {
    currentState = TARGET_REACHED;
    digitalWrite(HEATER_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
  }
  else if (falling && temp >= 25.0 && temp < 35.0)
  {
    currentState = STABILIZING;
    digitalWrite(HEATER_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
  }
  else if (temp >= 35.0)
  {
    currentState = OVERHEAT;
    digitalWrite(HEATER_PIN, LOW);
    digitalWrite(BUZZER_PIN, HIGH);
  }

  Serial.print("Temp: ");
  Serial.print(temp);
  Serial.print(" °C, State: ");
  Serial.println(currentState);

  displayState(temp, currentState);

  previousTemp = temp;
  delay(1000);
}

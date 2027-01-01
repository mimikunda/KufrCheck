#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "sensor.h"
#include "display.h"

void setup()
{
  pinMode(STATUS_LED, OUTPUT);
  digitalWrite(STATUS_LED, LOW);

  Serial.begin(9600);
  setupSensor();

  Wire.begin(I2C_SDA, I2C_SCL);
  setupScreen();
  digitalWrite(STATUS_LED, HIGH);
}

void loop()
{
  unsigned long now = millis();
  updateSensor(now);
  renderScreen(now);
}
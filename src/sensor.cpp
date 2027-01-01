#include <Arduino.h>
#include <DHT.h>
#include "config.h"
#include "types.h"
#include "sensor.h"

static DHT dht(DHT_PIN, DHT11);

static const unsigned long READ_INTERVAL_MS = 2000;
static unsigned long lastReadMs = 0;

static const int HISTORY_SIZE = 5;
static Reading history[HISTORY_SIZE];
static int nextIndex = 0;
static int sampleCount = 0;

// Shared with display.cpp (declared extern in sensor.h)
float currentTemp = 0.0f;
float currentHum = 0.0f;
bool hasValidReading = false;

void setupSensor()
{
  dht.begin();
}

void updateSensor(unsigned long now)
{
  if (now - lastReadMs < READ_INTERVAL_MS)
  {
    return;
  }
  lastReadMs = now;

  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature))
  {
    Serial.println("Nekaj je slo narobe!");
    return;
  }

  float temperatureDifference = 0.0f;
  float humidityDifference = 0.0f;
  bool hasPrevious = (sampleCount > 0);

  if (hasPrevious)
  {
    int prevIndex = (nextIndex - 1 + HISTORY_SIZE) % HISTORY_SIZE;
    temperatureDifference = temperature - history[prevIndex].temperature;
    humidityDifference = humidity - history[prevIndex].humidity;
  }

  history[nextIndex] = {now, temperature, humidity};
  nextIndex = (nextIndex + 1) % HISTORY_SIZE;
  if (sampleCount < HISTORY_SIZE)
  {
    sampleCount++;
  }

  currentTemp = temperature;
  currentHum = humidity;
  hasValidReading = true;

  Serial.print("Temperatura: ");
  Serial.print(temperature, 1);
  Serial.print(" °C (");
  if (hasPrevious)
  {
    if (temperatureDifference > 0)
      Serial.print("+");
    Serial.print(temperatureDifference, 1);
  }
  else
  {
    Serial.print("N/A");
  }
  Serial.print("), Vlaznost: ");
  Serial.print(humidity, 1);
  Serial.print(" % (");
  if (hasPrevious)
  {
    if (humidityDifference > 0)
      Serial.print("+");
    Serial.print(humidityDifference, 1);
  }
  else
  {
    Serial.print("N/A");
  }
  Serial.println(")");
}

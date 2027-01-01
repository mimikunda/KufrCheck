#include <Arduino.h>
#include <DHT.h>
#include "config.h"
#include "types.h"
#include "sensor.h"
#include "serial.h"
#include "buffer.h"

static DHT dht(DHT_PIN, DHT11);

static const unsigned long READ_INTERVAL_MS = 2000;
static unsigned long lastReadMs = 0;

static SensorState state;

const SensorState& getSensorState()
{
  return state;
}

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
  
  Reading nextReading;
  nextReading.timeMs = now;
  nextReading.humidity = dht.readHumidity();
  nextReading.temperature = dht.readTemperature();

  if (isnan(nextReading.humidity) || isnan(nextReading.temperature))
  {
    Serial.println("Nekaj je slo narobe!");
    return;
  }

  state.current = nextReading;
  state.hasValidReading = true;
  pushBuffer(nextReading);

  printSerial(state);
}

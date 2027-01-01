#pragma once
struct Reading {
  unsigned long timeMs;
  float temperature;
  float humidity;
};

struct SensorState {
  float currentTemp = 0.0f;
  float currentHum = 0.0f;
  bool hasValidReading = false;
};

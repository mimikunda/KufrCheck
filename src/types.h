#pragma once
struct Reading {
  unsigned long timeMs = 0;
  float temperature = 0.0f;
  float humidity = 0.0f;
};

struct SensorState {
  Reading current;
  Reading previous; // later
  bool hasValidReading = false;
  bool hasPrevious = false;
};

struct BufferExtremes {
  float minTemp;
  float maxTemp;
  float minHum;
  float maxHum;
};
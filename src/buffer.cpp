#include <Arduino.h>
#include "buffer.h"
#include "config.h"

static Reading history[HISTORY_SIZE];

static int nextIndex = 0;
static int sampleCount = 0;

static float temperatureDifference = 0.0f;
static float humidityDifference = 0.0f;
static bool hasPrevious = (sampleCount > 0);

  

void pushBuffer(const Reading& reading){
    hasPrevious = (sampleCount > 0);
    if (hasPrevious)
    {
        int prevIndex = (nextIndex - 1 + HISTORY_SIZE) % HISTORY_SIZE;
        temperatureDifference = reading.temperature - history[prevIndex].temperature;
        humidityDifference = reading.humidity - history[prevIndex].humidity;
    }

    history[nextIndex] = reading;
    nextIndex = (nextIndex + 1) % HISTORY_SIZE;
    if (sampleCount < HISTORY_SIZE)
    {
        sampleCount++;
    }
};

int getBufferCount(){
    return sampleCount;
}

float getTempDiff(){
    return temperatureDifference;
};

float getHumDiff(){
    return humidityDifference;
};
 
bool getHasPrevious(){
    return hasPrevious;
};

const Reading& getBuffer(int index) {
  int start = (sampleCount < HISTORY_SIZE) ? 0 : nextIndex;
  int realIndex = (start + index) % HISTORY_SIZE;
  return history[realIndex];
}

BufferExtremes getBufferExtremes() {
  if (sampleCount == 0) {
    return {0.0f, 0.0f, 0.0f, 0.0f};
  }

  BufferExtremes ext = {
    history[0].temperature, history[0].temperature,
    history[0].humidity,    history[0].humidity
  };

  for (int i = 1; i < sampleCount; i++) {
    if (history[i].temperature < ext.minTemp) ext.minTemp = history[i].temperature;
    if (history[i].temperature > ext.maxTemp) ext.maxTemp = history[i].temperature;
    if (history[i].humidity < ext.minHum) ext.minHum = history[i].humidity;
    if (history[i].humidity > ext.maxHum) ext.maxHum = history[i].humidity;
  }

  return ext;
}


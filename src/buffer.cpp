#include <Arduino.h>
#include "buffer.h"

static const int HISTORY_SIZE = 5;
static Reading history[HISTORY_SIZE];

static int nextIndex = 0;
static int sampleCount = 0;

static float temperatureDifference = 0.0f;
static float humidityDifference = 0.0f;
static bool hasPrevious = (sampleCount > 0);

  

void bufferPush(const Reading& reading){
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

int bufferCount(){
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

const Reading& bufferGet(int index){
    return history[index];
} 

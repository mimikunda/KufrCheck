#include <Arduino.h>
#include "serial.h"
#include "buffer.h"


void printSerial(const SensorState& state){
    float temperatureDifference = getTempDiff();
    float humidityDifference = getHumDiff();
    bool hasPrevious = getHasPrevious();

    Serial.print("Temperatura: ");
    Serial.print(state.current.temperature, 1);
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
    Serial.print(state.current.humidity, 1);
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
};
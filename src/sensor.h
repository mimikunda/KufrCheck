#pragma once
#include "types.h"

extern float currentTemp;
extern float currentHum;
extern bool hasValidReading;

void setupSensor();
void updateSensor(unsigned long now);
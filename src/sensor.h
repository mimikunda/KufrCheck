#pragma once
#include "types.h"

void setupSensor();
void updateSensor(unsigned long now);

const SensorState& getSensorState();
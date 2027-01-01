#pragma once
#include "types.h"

void bufferPush(const Reading& reading);
int bufferCount();
float getTempDiff();
float getHumDiff();
bool getHasPrevious();
const Reading& bufferGet(int index); // 0 = oldest, bufferCount()-1 = newest

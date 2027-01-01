#pragma once
#include "types.h"

void pushBuffer(const Reading& reading);
int getBufferCount();
float getTempDiff();
float getHumDiff();
bool getHasPrevious();
const Reading& getBuffer(int index); // 0 = oldest, bufferCount()-1 = newest
BufferExtremes getBufferExtremes();

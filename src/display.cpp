#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"
#include "sensor.h"
#include "display.h"
#include "buffer.h"

static Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

static const unsigned long FRAME_INTERVAL_MS = 33; // ~30 FPS
static unsigned long lastFrameMs = 0;

static int GRAPH_X = 0, GRAPH_Y = 12, GRAPH_W = 128, GRAPH_H = 51, X_STEP = 127 / (HISTORY_SIZE - 1);


void setupScreen()
{
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS))
  {
    Serial.println("zaslon ne deluje");
    while (true)
    {
    }
  }

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 8);
  display.println(F("PRIPRAVA"));
  display.setTextSize(1);
  display.setCursor(0, 40);
  display.println(F("Pocakajte"));
  display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
  display.display();
}

void drawValidReading(const SensorState& state){
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  if (state.hasValidReading){
    float tempDiff = getTempDiff();
    float humDiff = getHumDiff();

    display.setCursor(6, 0);
    
    display.print(state.current.temperature, 1);
    display.print(F(" C"));

    if(tempDiff > 0) display.print(F(" +")); else if (tempDiff < 0) display.print(F(" -"));
    display.setCursor(74, 0);
    if(humDiff > 0) display.print(F("+ ")); else if (humDiff < 0) display.print(F("- "));

    display.setCursor(86, 0);

    display.print(state.current.humidity, 1);
    display.print(F(" %"));

  } else {
    display.setCursor(6, 0);
    display.println(F("--.- C"));
    display.setCursor(86, 0);
    display.println(F("--.- %"));
  }
};

static int mapToY(float val, float minVal, float maxVal) {
  float norm = (val - minVal) / (maxVal - minVal);
  return (GRAPH_Y + GRAPH_H - 1) - (int)(norm * (GRAPH_H - 1));
}

void drawTempGraph(BufferExtremes extremes, const SensorState& state, unsigned long now)
 {
  float minVal = extremes.minTemp;
  float maxVal = extremes.maxTemp;
  if (maxVal - minVal < 1.0f) {
    minVal -= 0.5f;
    maxVal += 0.5f;
  }

  float t = (float)(now - state.current.timeMs) / READ_INTERVAL_MS;
  if (t < 0.0f) t = 0.0f;
  if (t > 1.0f) t = 1.0f;


  int count = getBufferCount();
  if (count < 2) return;

  int rightEdge = GRAPH_X + GRAPH_W - 1;
  int offsetX = (int)(t * X_STEP);


  for (int i = 1; i < count - 1; i++) {
    int x0 = rightEdge - (int)((count - 1 - (i - 1)) * X_STEP) - offsetX;
    int x1 = rightEdge - (int)((count - 1 - i) * X_STEP) - offsetX;

    int y0 = mapToY(getBuffer(i - 1).temperature, minVal, maxVal);
    int y1 = mapToY(getBuffer(i).temperature, minVal, maxVal);

    display.drawLine(x0, y0, x1, y1, SSD1306_WHITE);
  }


  int prevX = rightEdge - (int)(X_STEP) - offsetX;
  int prevY = mapToY(getBuffer(count - 2).temperature, minVal, maxVal);
  int targetY = mapToY(getBuffer(count - 1).temperature, minVal, maxVal);
  int animY = prevY + (int)((targetY - prevY) * t);

  display.drawLine(prevX, prevY, rightEdge, animY, SSD1306_WHITE);
}



void renderScreen(unsigned long now)
{
  if (now - lastFrameMs < FRAME_INTERVAL_MS)
  {
    return;
  }
  lastFrameMs = now;

  const SensorState& state = getSensorState();
  const BufferExtremes& bufferExtremes = getBufferExtremes();


  display.clearDisplay();
  drawValidReading(state);
  drawTempGraph(bufferExtremes, state, now);


  display.display();
}



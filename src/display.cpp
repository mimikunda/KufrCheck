#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"
#include "sensor.h"
#include "display.h"

static Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

static const unsigned long FRAME_INTERVAL_MS = 33; // ~30 FPS
static unsigned long lastFrameMs = 0;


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
    display.setCursor(0, 0);
    display.print(state.current.temperature, 1);
    display.println(F(" C"));
    display.setCursor(92, 0);
    display.print(state.current.humidity, 1);
    display.println(F(" %"));
  } else {
    display.setCursor(0, 0);
    display.println(F("--.- C"));
    display.setCursor(92, 0);
    display.println(F("--.- %"));
  }
};




void renderScreen(unsigned long now)
{
  if (now - lastFrameMs < FRAME_INTERVAL_MS)
  {
    return;
  }
  lastFrameMs = now;

  const SensorState& state = getSensorState();


  display.clearDisplay();
  drawValidReading(state);
  

  display.display();
}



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

// (dot spawns in empty space on the right)
static const int DOT_R = 2;
static int dotX = 100;
static int dotY = 32;
static int dotDX = 2;
static int dotDY = 1;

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

static bool hitsWhitePixel(int cx, int cy, int r)
{
  for (int x = cx - r; x <= cx + r; x++)
  {
    for (int y = cy - r; y <= cy + r; y++)
    {
      if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT)
      {
        return true;
      }
      if (display.getPixel(x, y))
      {
        return true;
      }
    }
  }
  return false;
}

void animatedDot(unsigned long now)
{
  if (now - lastFrameMs < FRAME_INTERVAL_MS)
  {
    return;
  }
  lastFrameMs = now;

  const SensorState& state = getSensorState();


  display.clearDisplay();
  if (state.hasValidReading)
  {
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 4);
    display.print(state.currentTemp, 1);
    display.println(F(" C"));
    display.setCursor(0, 32);
    display.print(state.currentHum, 1);
    display.println(F(" %"));
  }

  if (hitsWhitePixel(dotX + dotDX, dotY, DOT_R))
  {
    dotDX = -dotDX;
  }
  else
  {
    dotX += dotDX;
  }

  if (hitsWhitePixel(dotX, dotY + dotDY, DOT_R))
  {
    dotDY = -dotDY;
  }
  else
  {
    dotY += dotDY;
  }

  display.fillCircle(dotX, dotY, DOT_R, SSD1306_WHITE);
  display.display();
}

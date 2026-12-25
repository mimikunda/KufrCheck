#include <Arduino.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

#define I2C_SDA 13
#define I2C_SCL 15
#define DHT_PIN 14
#define STATUS_LED 33  // Onboard red led (active LOW)


Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
DHT dht(DHT_PIN, DHT11);

struct Reading
{
  unsigned long timeMs;
  float temperature;
  float humidity;
};

const int HISTORY_SIZE = 5;
Reading history[HISTORY_SIZE];
int nextIndex = 0;
int sampleCount = 0;

const unsigned long READ_INTERVAL_MS = 2000;
unsigned long lastReadMs = 0;
const unsigned long FRAME_INTERVAL_MS = 33; // ~30 FPS
unsigned long lastFrameMs = 0;

float currentTemp = 0.0f;
float currentHum = 0.0f;
bool hasValidReading = false;

// (spawns in empty space on the right)
const int DOT_R = 2;
int dotX = 100;
int dotY = 32;
int dotDX = 2;
int dotDY = 1;

bool hitsWhitePixel(int cx, int cy, int r)
{
  for (int x = cx - r; x <= cx + r; x++)
  {
    for (int y = cy - r; y <= cy + r; y++)
    {
      if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) //edged
      {
        return true;
      }
      if (display.getPixel(x, y)) //any text
      {
        return true;
      }
    }
  }
  return false;
}

void updateSensor(unsigned long now)
{
  if (now - lastReadMs < READ_INTERVAL_MS)
  {
    return;
  }
  lastReadMs = now;

  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature))
  {
    Serial.println("Nekaj je slo narobe!");
    return;
  }

  float temperatureDifference = 0.0f;
  float humidityDifference = 0.0f;
  bool hasPrevious = (sampleCount > 0);

  if (hasPrevious)
  {
    int prevIndex = (nextIndex - 1 + HISTORY_SIZE) % HISTORY_SIZE;
    temperatureDifference = temperature - history[prevIndex].temperature;
    humidityDifference = humidity - history[prevIndex].humidity;
  }

  history[nextIndex] = {now, temperature, humidity};
  nextIndex = (nextIndex + 1) % HISTORY_SIZE;
  if (sampleCount < HISTORY_SIZE)
  {
    sampleCount++;
  }

  currentTemp = temperature;
  currentHum = humidity;
  hasValidReading = true;

  Serial.print("Temperatura: ");
  Serial.print(temperature, 1);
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
  Serial.print(humidity, 1);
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
}

void animatedDot(unsigned long now)
{
  if (now - lastFrameMs < FRAME_INTERVAL_MS)
  {
    return;
  }
  lastFrameMs = now;

  // clear and draw environment (text) first
  display.clearDisplay();
  if (hasValidReading)
  {
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 4);
    display.print(currentTemp, 1);
    display.println(F(" C"));
    display.setCursor(0, 32);
    display.print(currentHum, 1);
    display.println(F(" %"));
  }

  // collision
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

  //
  display.fillCircle(dotX, dotY, DOT_R, SSD1306_WHITE);
  display.display();
}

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

void setup()
{
  pinMode(STATUS_LED, OUTPUT);
  digitalWrite(STATUS_LED, LOW);

  Serial.begin(9600);
  dht.begin();

  Wire.begin(I2C_SDA, I2C_SCL); // important
  setupScreen();
  digitalWrite(STATUS_LED, HIGH);
}

void loop()
{
  unsigned long now = millis();
  updateSensor(now);
  animatedDot(now);
}

#pragma once

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

#define I2C_SDA 13
#define I2C_SCL 15
#define DHT_PIN 14
#define STATUS_LED 33  // Onboard red led (active LOW)

#define HISTORY_SIZE 16
#define READ_INTERVAL_MS 2000UL

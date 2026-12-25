# Pinout for active build (AI-Thinker ESP32-CAM)

> Always connect stuff 3.3V! (5V **only** for power)

## DHT11

| DHT11 pin | Connect to (ESP32-CAM) | Notes |
|---|---|---|
| VCC | 3.3V |  |
| DATA / OUT | GPIO 14 | Avoid GPIO 2 (tied to onboard microSD slot) |
| GND | GND |  |

For a **bare 4-pin sensor**, (the grille facing you), the pins are VCC, DATA, NC, GND (left to right) +10 kΩ pull-up resistor between 3.3V (VCC) and DATA (if not already built in). Pin order can vary.

In code, update the constructor to:
```cpp
DHT dht(14, DHT11);
```

---

## SSD1306 OLED (I²C)

| OLED pin | Connect to (ESP32-CAM) | Notes |
|---|---|---|
| VCC / VDD | 3.3V | |
| GND | GND | |
| SCL / SCK | GPIO 12 | Boot-strapping pin! Avoid strong external pull-ups to 3.3 V during reset |
| SDA | GPIO 13 | Software-assigned I²C data pin |

*On the ESP32-CAM, I²C pins are assigned in software rather than fixed to hardware `A4`/`A5`. Initialize the chosen bus before calling `display.begin(...)`:*
```cpp
Wire.begin(13, 12); // SDA = GPIO 13, SCL = GPIO 12
```

---

## Flipper Zero Flashing (USB-UART Bridge)

| Flipper Zero pin | Connect to (ESP32-CAM) | Notes |
|---|---|---|
| 5V (P1) | 5V | Enable **GPIO → 5V on GPIO** on the Flipper |
| GND (P8/18) | GND |  |
| TX (P13) | U0R (GPIO 3) | **T → R** |
| RX (P14) | U0T (GPIO 1) | **R → T** |
| *(Jumper on ESP32-CAM)* | IO0 → GND | Connect only during flashing; remove and press `RST` to boot |

---

## Onboard Reference Pins
* **GPIO 33:** Red status LED (active `LOW`: `LOW` = ON, `HIGH` = OFF)
* **GPIO 4:** White flash LED (active `HIGH`, very bright)
* **GPIO 16:** Free once `-DBOARD_HAS_PSRAM` is removed via `build_unflags` in `platformio.ini`
[Slovenska različica](README.md) | [Documentation](docs/pinout.md)

# Violin Case Microclimate Monitor

An embedded system for continuous monitoring of relative humidity and temperature inside a stringed instrument case. This project addresses varnish and tonewood degradation caused by dry air (below 40% RH) and rapid thermo-hygrometric shifts during environmental transitions.

Development is carried out in C++ on the **ESP32-CAM (AI-Thinker)** platform using non-blocking timing logic (`millis()`), local microSD card logging (1-bit `SD_MMC` mode), BLE (GATT) telemetry, and integration with a dedicated Android application (*Jetpack Compose* / *Material 3 Expressive*). The architecture is modularly designed, allowing easy extensibility for future hardware upgrades.

---

## Key Planned Features

* **Core Parameter Measurement:** Relative humidity and temperature acquisition via the digital I2C bus (SHT31 / prototype: DHT11).
* **Rate-of-Change Monitoring:** Alerts triggered by rapid humidity drops within tight time windows, rather than relying solely on static thresholds.
* **Flight Recorder:** Logging minimum/maximum historical values and total duration of exposure to hazardous conditions while the case remains closed.
* **Acoustic & Visual Indicators:** Companion app and status LED for critical threshold excursions.

---

## Hardware Specifications

| Component | Model / Description | Protocol / Interface |
| :--- | :--- | :--- |
| **MCU** | AI-Thinker ESP32-CAM (camera inactive) | BLE / Wi-Fi |
| **Temp & Humidity Sensor** | DHT11 (planned upgrade: SHT31-D via I2C) | Digital Input (1-Wire) |
| **Display** | 0.96" SSD1306 OLED (128×64) | I2C (`0x3C`) |
| **Data Storage** | Onboard microSD slot (CSV logging) | `SD_MMC` (1-bit mode) |
| **Indicators** | Onboard status LED (`GPIO 33`) | Digital Output |
| **Programmer / Power** | Flipper Zero (3.3 V USB-UART bridge) / LiPo 5 V | UART (`TX`/`RX`) |

*Note on extensibility:* Due to the limited number of available pins on the ESP32-CAM board, additional sensors (e.g., a reed switch or accelerometer) are planned as a modular upgrade when acquiring extra components or transitioning to an I2C sensor (SHT31-D), which shares the same bus as the display.

---

## Software Architecture

```text
my_project/
├── platformio.ini
└── src/
    ├── main.cpp
    ├── config.h           // Pins, intervals, display dimensions
    ├── types.h            // Shared structs (Reading, SensorState, etc.)
    ├── sensor.h / .cpp    // DHT11, ring-buffer history, diffs
    ├── display.h / .cpp   // SSD1306 init, text, animation
    ├── storage.h / .cpp   // (to-do) 1-bit SD_MMC + CSV logging
    └── ble.h / .cpp       // (to-do) NimBLE?
```

---

## Setup & Deployment

1. Open the project in **PlatformIO** (or Arduino IDE).
2. Install required `adafruit` libraries for the I2C display and sensor.
3. Verify the I2C bus wiring on the appropriate pins.
4. Flash the firmware to the microcontroller via USB.
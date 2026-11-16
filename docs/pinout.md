# Pinout for active build
## DHT11
| DHT11 pin | Connect to |
|---|---|
| VCC | Arduino 5V |
| DATA / OUT | Arduino D2 |
| GND | Arduino GND |

For a **bare 4-pin sensor**, with the grille facing you, the pins are typically VCC, DATA, NC, GND from left to right. Add a 10 kΩ pull-up resistor between VCC and DATA if it isn’t already built into a module. Check the labels on your module, since its pin order can vary.



## SD1306 OLED

| OLED pin | Connect to |
|---|---|
| VCC / VDD | Arduino 5V **or 3.3V, depending on your module** |
| GND | Arduino GND |
| SCL / SCK | Arduino A5 |
| SDA | Arduino A4 |

On an Uno/Nano, the I²C pins are A4 (SDA) and A5 (SCL). Check the OLED’s labeling and voltage requirements; some modules are 3.3 V only.



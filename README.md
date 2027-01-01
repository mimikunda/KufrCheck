[English version](README.en.md) | [Dokumentacija](docs/pinout.md) 

# Nadzornik mikroklime v kovčku za violino

Vgrajen sistem za neprekinjeno spremljanje relativne vlažnosti in temperature znotraj kovčka za godala. Projekt rešuje problem poškodb laka in lesa zaradi suhega zraka (pod 40 % RH) ter hitrih temperaturno-vlažnostnih nihanj ob prehodih med prostori. 

Razvoj poteka v jeziku C++ na platformi **ESP32-CAM (AI-Thinker)** z uporabo neblokirajoče časovne logike (`millis()`), lokalnega beleženja na microSD kartico (1-bitni `SD_MMC` način), BLE (GATT) telemetrije ter integracije z namensko Android aplikacijo (*Jetpack Compose* / *Material 3 Expressive*). Arhitektura je modularno zasnovana, kar omogoča enostavno razširljivost ob kasnejši nadgradnji strojne opreme.

---

## Glavne načrtovane funkcionalnosti

* **Merjenje ključnih parametrov:** Branje relativne vlažnosti in temperature preko digitalnega I2C vodila (SHT31 / prototipno DHT11).
* **Nadzor hitrosti spremembe:** Opozorilo ob nenadnih padcih vlažnosti v kratkih časovnih oknih, ne zgolj ob statičnih mejah.
* **Črna skrinjica (*Flight Recorder*):** Beleženje minimalnih/maksimalnih vrednosti in skupnega časa izpostavljenosti nevarnim pogojem med zaprtim kovčkom.
* **Zvočno in vizualno opozorilo:** Aplikacija in statusna LED za kritična odstopanja.

---

## Strojna oprema

| Komponenta | Model / Opis | Protokol / Povezava |
| :--- | :--- | :--- |
| **Krmilnik** | AI-Thinker ESP32-CAM (brez aktivne kamere) | BLE / Wi-Fi |
| **Senzor vlage in temp.** | DHT11 (kasnejša nadgradnja: SHT31-D prek I2C) | Digitalni vhod (1-Wire) |
| **Zaslon** | 0.96" SSD1306 OLED (128×64) | I2C (`0x3C`) |
| **Shranjevanje podatkov** | Vgrajena reža za microSD (CSV beleženje) | `SD_MMC` (1-bitni način) |
| **Indikatorji** | Vgrajena statusna LED (`GPIO 33`) | Digitalni izhod |
| **Programator / Napajanje** | Flipper Zero (3.3 V USB-UART most) / LiPo 5 V | UART (`TX`/`RX`) |
---
*Opomba glede razširljivosti:* Zaradi omejenega števila prostih priključkov na plošči ESP32-CAM sta dodatna senzorja (npr. reed stikalo ali pospeškomer) predvidena kot modularna nadgradnja ob nabavi dodatnih komponent oziroma prehodu na I2C senzor (SHT31-D), ki si z zaslonom deli isto vodilo.

## Struktura programske opreme

```text
my_project/
├── platformio.ini
└── src/
    ├── main.cpp           
    ├── config.h           // Pini, intervali, dimenzije zaslona
    ├── types.h            // Skupni structi (Reading, SensorState, etc.)
    ├── sensor.h / .cpp    // DHT11, ring-buffer history, razlike
    ├── display.h / .cpp   // SSD1306 init, tekst, animacija
    ├── storage.h / .cpp   // (to-do) 1-bit SD_MMC + CSV zapiski
    └── ble.h / .cpp       // (to-do) NimBLE?

```

---

## Namestitev in zagon

1. Odpri projekt v **PlatformIO** (ali Arduino IDE).
2. Namesti potrebne `adafruit` knjižnice za I2C zaslon in senzor.
3. Preveri povezavo I2C vodila na ustreznih pinih.
4. Naloži kodo na krmilnik prek USB kabla.









Razvoj poteka v jeziku C++ na platformi **ESP32-CAM (AI-Thinker)** z uporabo neblokirajoče časovne logike (`millis()`), lokalnega beleženja na microSD kartico (1-bitni `SD_MMC` način), BLE (GATT) telemetrije ter integracije z namensko Android aplikacijo (*Jetpack Compose* / *Material 3 Expressive*). Arhitektura je modularno zasnovana (`.h` / `.cpp` ločitev po podsistemih), kar omogoča enostavno razširljivost ob kasnejši nadgradnji strojne opreme.

## Strojna oprema

| Komponenta | Model / Opis | Protokol / Povezava |
| :--- | :--- | :--- |
| **Krmilnik** | AI-Thinker ESP32-CAM (brez aktivne kamere) | BLE / Wi-Fi |
| **Senzor vlage in temp.** | DHT11 (kasnejša nadgradnja: SHT31-D prek I2C) | Digitalni vhod (1-Wire) |
| **Zaslon** | 0.96" SSD1306 OLED (128×64) | I2C (`0x3C`) |
| **Shranjevanje podatkov** | Vgrajena reža za microSD (CSV beleženje) | `SD_MMC` (1-bitni način) |
| **Indikatorji** | Vgrajena statusna LED (`GPIO 33`, active LOW) | Digitalni izhod |
| **Programator / Napajanje** | Flipper Zero (3.3 V USB-UART most) / LiPo 5 V | UART (`TX`/`RX`) |

*Opomba glede razširljivosti:* Zaradi omejenega števila prostih priključkov na plošči ESP32-CAM sta dodatna senzorja (npr. reed stikalo ali pospeškomer) predvidena kot modularna nadgradnja ob nabavi dodatnih komponent oziroma prehodu na I2C senzor (SHT31-D), ki si z zaslonom deli isto vodilo.
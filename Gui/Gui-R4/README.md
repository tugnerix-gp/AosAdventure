# GUI-R4 Wifi

Gui Default Sketch für Arduino UNO R4 Wifi. Die SD Karte und das Wifi funktionieren zusammen. Allerdings wird die SD Karte wohl mit 5V Signalen betrieben. Freie IOs sind sehr reduziert.
Als freie IOs stehen D0(RX) und D1(TX), SDA, SCL und A5 zur Verfügung.
A4 ist das LCD_RST Signal. MCUFRIEND_kbv resetiert das LCD Display.

## 🖥️ Zielplattform & Core
* **Plattform:** Arduino UNO R4 Wifi (Renesas RA4M1 / ARM Cortex-M4)
* **Core-Version:** `1.6.0` (`renesas_uno`)
* **Compiler:** `arm-none-eabi-gcc 7-2017q4`

---

## 📊 Speicherverbrauch (Build-Statistik)
* **Flash (Programmspeicher):** `189.700 Bytes` von `262.144 Bytes` (**72 %** belegt)
* **SRAM (Globale Variablen):** `17.416 Bytes` von `32.768 Bytes` (**53 %** belegt, `15.352 Bytes` frei für lokale Variablen & Stack)

---

## 📦 Eigene Module (MaikOS / AosAdventure)

| Modul | Version | Pfad |
| :--- | :--- | :--- |
| `MaikOS` | `0.1` | `AosAdventure/MaikOS/MaikOS` |
| `MaikOS-WIFI` | `0.1` | `AosAdventure/MaikOS/MaikOS-WIFI` |
| `MaikOS-SD` | `0.1` | `AosAdventure/MaikOS/MaikOS-SD` |
| `MaikOS-NET` | `0.1` | `AosAdventure/MaikOS/MaikOS-NET` |
| `MaikOS-GUI` | `0.1` | `AosAdventure/MaikOS/MaikOS-GUI` |
| `MaikOS-CLI` | `0.1` | `AosAdventure/MaikOS/MaikOS-CLI` |
| `MaikOS-BENCHMARK` | `0.1` | `AosAdventure/MaikOS/MaikOS-BENCHMARK` |
| `MaikBS-R4` | `0.1` | `AosAdventure/MaikOS/MaikBS-R4` |

---

## 📚 Externe Bibliotheken (Drittanbieter)
Diese Bibliotheken müssen im `libraries`-Ordner installiert sein:

| Bibliothek | Version | Verwendungszweck / Hinweis |
| :--- | :--- | :--- |
| **MCUFRIEND_kbv** | `3.1.0-Beta` | TFT-Display-Treiber (**UNO-R4-Fork** von `slviajero/MCUFRIEND_kbv`) |
| **Adafruit GFX Library** | `2.0.1` | Grafik-Basisbibliothek |
| **Adafruit BusIO** | `1.17.4` | I2C/SPI-Abstraktion für Adafruit-Treiber |
| **Adafruit TouchScreen** | `1.1.6` | Resistiver Touchscreen-Treiber |
| **SdFat** | `2.3.0` | SD-Karten-Dateisystem (FAT16/FAT32/exFAT) |
| **PubSubClient** | `2.8` | MQTT-Client |
| **ArduinoJson** | `6.21.6` | JSON-Parsing & Serialisierung |
| **Timezone** | `1.3.2` | Zeitzonen- und Sommer-/Winterzeit-Berechnung |
| **Time** | `1.6.1` | Zeit- und Datumsfunktionen |

---

## ⚙️ Core-Bibliotheken (im `renesas_uno`-Core enthalten)
* `WiFiS3` (`0.0.0`)
* `WDT` (`0.0.1`)
* `RTC` (`1.0`)
* `EEPROM` (`1.0`)
* `SPI` *(legacy)*
* `Wire` *(legacy)*
* `BlockDevices` *(legacy)*
* `Storage` *(legacy)*

---

## ⚠️ Hinweise zur Build-Umgebung
* **MCUFRIEND_kbv:** Es wird der gepatchte Community-Fork (`3.1.0-Beta`) für den Renesas RA4M1 verwendet. Die offizielle Version `3.0.0-Release` ist mit dem UNO R4 nicht kompatibel.
Diese Library ist nicht über Arduino Libraries Manager verfügbar sondern muss von github geholt werden.
* `git clone https://github.com /mnt/data/Arduino/Arduino/libraries/MCUFRIEND_kbv`

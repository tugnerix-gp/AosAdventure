# Rant-Mega

[Zurück](../../README.md)

Der Sketch Rant verwendet einen Hardware Random Number Generator. Es wird ein Signal erzeugt das zufällig HIGH oder LOW ist. HIGH ist 5V, der Mittelwert des Signal wird so eingestellt das er ca 2,5V beträgt. Von diesem Signal werden dann die zufälligen Bits eingelesen.
Über ein Display können Lottozahlen angezeigt werden.

## Hardware

* **Arduino Mega2560** Mainboard
* **TFT 3,5" Display** mit Touch Screen E/M 3637-01
* **W5500 Modul** Wiznet Ethernet Modul
* **Micro SD Card Modul** mit 3V Spannungsregler und Treiber Baustein 
* **Random Signal Generator** 

Der SD Karten Slot vom TFT Shield kann nicht verwendet werden.
Er funktioniert im Zusammenspiel mit dem W5500 Modul nicht. (MISO nicht freigegeben?)


## 📊 Speicherbelegung (Build Log)
* **Programmspeicher (Flash):** 14.9924 Bytes / 253.952 Bytes (**59%**)
* **Dynamischer Speicher (RAM):** 5.101 Bytes / 8.192 Bytes (**62%** verwendet, 3.091 Bytes frei)

---

## 📚 Verwendete Bibliotheken

Das Projekt bindet folgende Bibliotheken und Module ein:

### AosAdventure Libs, werden über Installsript installiert

| Bibliothek | Version | Pfad / Typ |
| :--- | :---: | :--- |
| `MaikOS` | 0.1 | Projekt-lokal (`MaikOS/MaikOS`) |
| `MaikBS-AVR` | 0.1 | Projekt-lokal (`MaikOS/MaikBS-AVR`) |
| `MaikOS-NET` | 0.1 | Projekt-lokal (`MaikOS/MaikOS-NET`) |
| `MaikOS-GUI` | 0.1 | Projekt-lokal (`MaikOS/MaikOS-GUI`) |
| `MaikOS-CLI` | 0.1 | Projekt-lokal (`MaikOS/MaikOS-CLI`) |
| `MaikOS-SD` | 0.1 | Projekt-lokal (`MaikOS/MaikOS-SD`) |
| `MaikOS-BENCHMARK` | 0.1 | Projekt-lokal (`MaikOS/MaikOS-BENCHMARK`) |

### Im `libraries` Ordner zu installierende Libs

| Bibliothek | Version | Pfad / Typ |
| :--- | :---: | :--- |
| **Ethernet** | 2.0.2 | `Arduino/libraries/Ethernet` *(Aktiv genutzt)* |
| **SdFat** | 2.3.0 | `Arduino/libraries/SdFat` |
| **PubSubClient** | 2.8 | `Arduino/libraries/PubSubClient` |
| **ArduinoJson** | 6.21.6 | `Arduino/libraries/ArduinoJson` |
| **Timezone** | 1.3.2 | `Arduino/libraries/Timezone` |
| **Time** | 1.6.1 | `Arduino/libraries/Time` |
| **Adafruit GFX Library** | 2.0.1 | `Arduino/libraries/Adafruit_GFX_Library` |
| **Adafruit BusIO** | 1.17.4 | `Arduino/libraries/Adafruit_BusIO` |
| **Adafruit TouchScreen** | 1.1.6 | `Arduino/libraries/Adafruit_TouchScreen` |
| **MCUFRIEND_kbv** | 3.1.0-Beta | `Arduino/libraries/MCUFRIEND_kbv-master` |

### Arduino Core spezifische Libs

| Bibliothek | Version | Pfad / Typ |
| :--- | :---: | :--- |
| `SPI` | 1.0 | Arduino AVR Hardware-Bibliothek |
| `Wire` | 1.0 | Arduino AVR Hardware-Bibliothek |
| `EEPROM` | 2.0 | Arduino AVR Hardware-Bibliothek |

---

## ⚠️ Build-Hinweise & Warnungen

Im Log wurde eine Mehrfachbelegung für die Ethernet-Bibliothek festgestellt:
* **Verwendet:** `Arduino/libraries/Ethernet`
* **Ignoriert:** `.arduino15/libraries/Ethernet`
* **Ignoriert:** `Arduino/libraries/EthernetENC`

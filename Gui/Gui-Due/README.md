# Gui-Due

TFT Display Sketch mit SD Karte und Ethernet Modul.
Es kann direkt der SD Kartenslot vom TFT Display verwendet werden!
Einige Pins (SPI, Reset)am TFT Shield müssen aufgebogen und üner Jumperwire angschlossen werden. 

## 🖥️ Zielplattform & Core
* **Plattform:** Arduino SAM Boards (32-bit ARM Cortex-M3 / Arduino Due)
* **Core-Version:** `1.6.12`

---

## 📦 Eigene Module (MaikOS / AosAdventure)

| Modul | Version | Pfad |
| :--- | :--- | :--- |
| `MaikOS` | `0.1` | `AosAdventure/MaikOS/MaikOS` |
| `MaikOS-SD` | `0.1` | `AosAdventure/MaikOS/MaikOS-SD` |
| `MaikOS-NET` | `0.1` | `AosAdventure/MaikOS/MaikOS-NET` |
| `MaikOS-GUI` | `0.1` | `AosAdventure/MaikOS/MaikOS-GUI` |
| `MaikOS-CLI` | `0.1` | `AosAdventure/MaikOS/MaikOS-CLI` |
| `MaikOS-BENCHMARK` | `0.1` | `AosAdventure/MaikOS/MaikOS-BENCHMARK` |
| `MaikBS-ARM` | `0.1` | `AosAdventure/MaikOS/MaikBS-ARM` |

---

## 📚 Externe Bibliotheken (Drittanbieter)
Diese Bibliotheken müssen über den Arduino Library Manager oder manuell im `libraries`-Ordner installiert sein:

| Bibliothek | Version | Verwendungszweck |
| :--- | :--- | :--- |
| **SdFat** | `2.3.0` | SD-Karten-Dateisystem (FAT16/FAT32) |
| **Ethernet** | `2.0.2` | Netzwerkkommunikation (W5100/W5500) |
| **PubSubClient** | `2.8` | MQTT-Client |
| **ArduinoJson** | `6.21.6` | JSON-Parsing & Serialisierung |
| **Adafruit GFX Library** | `2.0.1` | Grafik-Basisbibliothek |
| **Adafruit BusIO** | `1.17.4` | I2C/SPI-Abstraktion für Adafruit-Treiber |
| **MCUFRIEND_kbv** | `3.0.0-Release` | TFT-Display-Treiber |
| **Adafruit TouchScreen** | `1.1.6` | Resistiver Touchscreen-Treiber |
| **Timezone** | `1.3.2` | Zeitzonen- und Sommer-/Winterzeit-Berechnung |
| **Time** | `1.6.1` | Zeit- und Datumsfunktionen |

---

## ⚙️ Core-Bibliotheken (im SAM-Core enthalten)
* `SPI` (`1.0`)
* `Wire` (`1.0`)

---

## ⚠️ Hinweise zur Build-Umgebung
Beim Kompilieren wurden mehrere Versionen von `Ethernet.h` gefunden. Es wird aktiv folgende Version verwendet:
* ✅ **Verwendet:** `Arduino/Arduino/libraries/Ethernet` (Version `2.0.2`)
* ❌ **Ignoriert:** `Arduino/.arduino15/libraries/Ethernet`
* ❌ **Ignoriert:** `Arduino/Arduino/libraries/EthernetENC`

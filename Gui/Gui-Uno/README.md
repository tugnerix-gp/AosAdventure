# GUI-Uno

Das Arduino UNO ist eigentlich nicht für eine Gui Anwendung geeignet, es hat zu wenig RAM und auch zu wenig Flash Speicher. Zusätzlich beleiben als IO Pins nur A5 frei zur Verwendung übrig. SDA, SCL sind doppelbelegt mit A4 und A5 und D0 und D1 werden für serielle Debug Schnittstelle benötigt. Nur sehr kleine Guis mit ein bis zwei Screens sind damit umsetzbar, zB Sensorwert auslesen und anzeigen.
A4 ist LCD_RST.

## 🖥️ Zielplattform & Core
* **Plattform:** Arduino AVR Boards (z. B. Arduino Uno / ATmega328P)
* **Core-Version:** `1.8.8`
* **Compiler:** `avr-gcc 7.3.0-atmel3.6.1-arduino7`

---

## 📊 Speicherverbrauch (Build-Statistik)
* **Flash (Programmspeicher):** `22.102 Bytes` von `32.256 Bytes` (**68 %** belegt)
* **SRAM (Globale Variablen):** `771 Bytes` von `2.048 Bytes` (**37 %** belegt, `1.277 Bytes` frei für lokale Variablen & Stack)

---

## 📦 Eigene Module (MaikOS / AosAdventure)

| Modul | Version | Pfad |
| :--- | :--- | :--- |
| `MaikOS` | `0.1` | `AosAdventure/MaikOS/MaikOS` |
| `MaikOS-GUI` | `0.1` | `AosAdventure/MaikOS/MaikOS-GUI` |
| `MaikBS-AVR` | `0.1` | `AosAdventure/MaikOS/MaikBS-AVR` |

---

## 📚 Externe Bibliotheken (Drittanbieter)
Diese Bibliotheken müssen über den Arduino Library Manager oder manuell im `libraries`-Ordner installiert sein:

| Bibliothek | Version | Verwendungszweck |
| :--- | :--- | :--- |
| **Adafruit GFX Library** | `2.0.1` | Grafik-Basisbibliothek |
| **Adafruit BusIO** | `1.17.4` | I2C/SPI-Abstraktion für Adafruit-Treiber |
| **MCUFRIEND_kbv** | `3.0.0-Release` | TFT-Display-Treiber |
| **Adafruit TouchScreen** | `1.1.6` | Resistiver Touchscreen-Treiber |
| **Timezone** | `1.3.2` | Zeitzonen- und Sommer-/Winterzeit-Berechnung |
| **Time** | `1.6.1` | Zeit- und Datumsfunktionen |

---

## ⚙️ Core-Bibliotheken (im AVR-Core enthalten)
* `Wire` (`1.0`)
* `SPI` (`1.0`)
* `EEPROM` (`2.0`)

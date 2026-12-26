# Grove-Mega

Der Olivenhain. ein Bastelsketch der das Grove Base Shield v2 und ein Ethernet Shield verwendet, dazu ein Micro SD Karten Modul und eineige Sensoren. Zusätzlich gibt es noch Steper-, RC Servo- und DC- Motor. Das ganze läuft auf den Arduino Mega2560.

---

## 📊 Speicherverbrauch (Build-Statistik)

* **Zielplattform:** Arduino Mega / AVR (`arduino:avr:1.8.8`)
* **Programmspeicher (Flash):** `146.922 Bytes` von `253.952 Bytes` (**57%**)
* **Dynamischer Speicher (RAM):** `4.329 Bytes` von `8.192 Bytes` (**52%**) – *3.863 Bytes frei für lokale Variablen*

---

## 📦 Verwendete Bibliotheken & Abhängigkeiten

### Eigene / Lokale Module (`AosAdventure/MaikOS`)

| Bibliothek | Version | Beschreibung |
| :--- | :--- | :--- |
| `MaikOS` | `0.1` | Kern-Framework |
| `MaikBS-AVR` | `0.1` | Board-Support / Hardware-Abstraktion für AVR |
| `MaikOS-NET` | `0.1` | Netzwerk-Integration |
| `MaikOS-SD` | `0.1` | SD-Karten-Dateisystem-Wrapper |
| `MaikOS-CLI` | `0.1` | Command Line Interface (Konsole) |

### Externe Bibliotheken (Drittanbieter)

| Bibliothek | Version | Zweck |
| :--- | :--- | :--- |
| **Ethernet** | `2.0.2` | Netzwerkverbindung (W5100/W5500)
| **PubSubClient** | `2.8` | MQTT-Client für IoT-Kommunikation |
| **ArduinoJson** | `6.21.6` | JSON-Parsing und -Serialisierung |
| **SdFat** | `2.3.0` | Schneller Zugriff auf FAT16/FAT32 SD-Karten |
| **Bounce2** | `2.71` | Entprellung von Tastern und digitalen Eingängen |
| **Grove Temperature And Humidity Sensor** | `2.0.2` | Temperatur- und Luftfeuchtigkeitssensor (DHT) |
| **Adafruit BMP085 Library** | `1.2.4` | Barometrischer Druck- und Temperatursensor (BMP085/BMP180) |
| **Adafruit BusIO** | `1.17.4` | I2C/SPI-Hilfsbibliothek für Adafruit-Sensoren |
| **Grove - I2C Color Sensor** | `1.0.0` | I2C-Farbsensor |
| **Accelerometer ADXL345** | `1.0.0` | 3-Achsen-Beschleunigungssensor |
| **RTClib** | `2.1.4` | Echtzeituhr-Steuerung (z. B. DS1307 / DS3231) |
| **Time** | `1.6.1` | Zeitberechnung und Datumsfunktionen |
| **Timezone** | `1.3.2` | Zeitzonen- und Sommerzeitumrechnung |
| **Servo** | `1.2.2` | Ansteuerung von Servomotoren |
| **AccelStepper** | `1.64` | Ansteuerung von Schrittmotoren mit Beschleunigungsrampen |

### Arduino AVR Core-Bibliotheken
* `SPI` (`1.0`) – Serial Peripheral Interface (für Ethernet & SD)
* `Wire` (`1.0`) – I2C-Kommunikation (für Sensoren & RTC)
* `EEPROM` (`2.0`) – Permanenter interner Speicher

---

## ⚠️ Hinweise zum Kompilieren

* **Ethernet-Konflikt:** Im System sind mehrere `Ethernet.h`-Bibliotheken vorhanden. Der Compiler nutzt automatisch `/libraries/Ethernet` (v2.0.2) und ignoriert `EthernetENC` sowie die interne Core-Version.
* **Verzeichnisstruktur:** Die `MaikOS`-Bibliotheken liegen nicht im Standard-`libraries`-Ordner, sondern unter `AosAdventure/MaikOS/`. Im `libraries` Ordner werden nur Symlinks erzeugt.

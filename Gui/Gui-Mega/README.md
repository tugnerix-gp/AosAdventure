# Gui-Mega

Default Applikation für eine App die ein TFT-Display, Ethernet und SD Karte verwendet.

## 📊 Speicherverbrauch (Build-Statistik)
* **Programmspeicher (Flash):** 140.174 Bytes von max. 253.952 Bytes genutzt (**55%**)
* **Dynamischer Speicher (RAM):** 4.546 Bytes von max. 8.192 Bytes genutzt (**55%**, 3.646 Bytes frei für lokale Variablen)

## Hardware

* **Arduino Mega2560** Mainboard
* **TFT 3,5" Display** mit Touch Screen E/M 3637-01
* **W5500 Modul** Wiznet Ethernet Modul
* **Micro SD Card Modul** mit 3V Spannungsregler und Treiber Baustein 

Der SD Karten Slot vom TFT Shield kann nicht verwendet werden.
Er funktioniert im Zusammenspiel mit dem W5500 Modul nicht. (MISO nicht freigegeben?)


---

## 🛠️ Verwendete Bibliotheken & Abhängigkeiten

Das Projekt setzt sich aus Eigenentwicklungen (**MaikOS**) sowie etablierten Drittanbieter-Bibliotheken zusammen:

### MaikOS-Komponenten (Interne Module)
* `MaikOS-SD` (v0.1) – SD-Karten-Verwaltung und Dateisystem-Operationen.
* `MaikOS` (v0.1) – Kern-Betriebssystemkomponenten.
* `MaikOS-NET` (v0.1) – Netzwerk- und Kommunikationsfunktionen.
* `MaikBS-AVR` (v0.1) – AVR-Hardwarespezifische Board-Unterstützung.
* `MaikOS-CLI` (v0.1) – Kommandozeilenschnittstelle.
* `MaikOS-GUI` (v0.1) – Grafische Benutzeroberfläche für das Display.
* `MaikOS-BENCHMARK` (v0.1) – Leistungs- und Benchmark-Tools.

### Externe Bibliotheken & Treiber (sind im libraries Ordner zu installieren)
* **SdFat** (v2.3.0) – Erweiterte Verwaltung von SD- und FAT-Dateisystemen.
* **PubSubClient** (v2.8) – MQTT-Client für IoT- und Netzwerkkommunikation.
* **ArduinoJson** (v6.21.6) – Parsing und Generierung von JSON-Daten.
* **Ethernet** (v2.0.2) – Netzwerk-Hardwareunterstützung.
* **Time / Timezone** (v1.6.1 / v1.3.2) – Zeit- und Zeitzonenverwaltung.

### Hardware- & Display-Bibliotheken (sind im libraries Ordner zu installieren)
* **Adafruit GFX Library** (v2.0.1) – Grafisches Grundgerüst für Displays.
* **Adafruit BusIO** (v1.17.4) – I2C- und SPI-Bus-Abstraktion.
* **Adafruit TouchScreen** (v1.1.6) – Touchscreen-Unterstützung.
* **MCUFRIEND_kbv** (v3.1.0-Beta) – Treiber für TFT-LCD-Touchscreens.

### Architektur- & AVR-Standardbibliotheken
* `SPI` (v1.0) – SPI-Kommunikationsbus.
* `Wire` (v1.0) – I2C/TWI-Kommunikationsbus.
* `EEPROM` (v2.0) – Zugriff auf den permanenten EEPROM-Speicher.
# Kermit-A-Uno

[Zurück](../README.md)

Das Sensorboard für die Wetterstattion misst Temperatur, Luftdruck, Luftfeuchtigkeit, Lichtwerte, Windgeschwindigkeit und Regen, wenn der Regensensor funktionieren würde.
Es kommuniziert mittels Serieller Schnitstelle mit dem HCOM Protokoll mit dem Anwendungsboard(ESP8266). Das Sensor Board agiert dabei als Slave und beantwortet nur hereinkommende Anfragen.

## Projekt-Details & Speicherbelegung
* **Arduino UNO Board**
* **Programmspeicher (Flash):** 18.426 Bytes von max. 32.256 Bytes verwendet (**57%**)
* **Dynamischer Speicher (RAM):** 1.210 Bytes von max. 2.048 Bytes verwendet (**59%**, 838 Bytes frei)

---

## Verwendete Bibliotheken & Abhängigkeiten

### Arduino Core & Standard-Bibliotheken
* `Wire` (v1.0) – I2C-Kommunikation
* `SoftwareSerial` (v1.0) – Serielle Kommunikation über Software-Pins
* `SPI` (v1.0) – SPI-Bus-Kommunikation
* `EEPROM` (v2.0) – Speichern von Daten im permanenten Speicher

### Sensor- & Hardware-Bibliotheken, diese müssen im `libraries` Ordner installiert sein
* **Grove Temperature And Humidity Sensor** (v2.0.2) – Ansteuerung des DHT-Sensors (z. B. DHT12)
* **Adafruit BMP085 Library** (v1.2.4) – Luftdruck- und Temperatursensor (BMP085)
* **Adafruit BusIO** (v1.17.4) – Hilfsbibliothek für Adafruit-I2C/SPI-Geräte
* **Bounce2** (v2.71) – Entprellen von Tastern/Buttons
* **Time** (v1.6.1) & **Timezone** (v1.3.2) – Zeit- und Zeitzonenverwaltung

### Eigene Module, diese werden über das `create_symlinks.sh` Skript installiert
* `MaikOS` (v0.1)
* `MaikBS-AVR` (v0.1)
* `MaikAP-Kermit-Sensor` (v0.1)
* `MaikOS-HCOM` (v0.1)
* `MaikOS-CLI` (v0.1)

# Kermit-ESP

[Zurück](../README.md)

Anwendungs Sketch für Wetterstation im Außenbereich. Holt sich vom Sensorboard die Messwerte und
speichert sie auf SD Karte. Über einen Webserver oder MQTT Client werden die Daten zur Verfügung gestellt.

## Hardware
* Board

Es ein ESP8266 NodeMCU1.0 (1E oder 1F) verwendet.

* SD Karte

Ist über ein eigenes SPI SD Karten Modul angeschlossen.
Dieses hat einen eigenen 3V Spannungsregler und einen Treiber IC für Signale
und funktioniert mit 5V oder 3V Boards. Ein Pullup für das CS ist nicht notwendig.

* Anbindung Sensor Board

Das Sensorboard ist über eine Software Serielle Schnittstelle angebunden.
Ein Pegelwandler gleicht die unterschiedlichen Signalspannungen aus.
Es wird ein Master Slave Verfahren verwendet (HCOM).

## Speicherbelegung & Ressourcen

### 1. RAM (Variablen und Konstanten)
* **Verwendet:** 36.568 / 80.192 Bytes (**45%**)
  * **DATA (initialisierte Variablen):** 1.684 Bytes
  * **RODATA (Konstanten):** 5.756 Bytes
  * **BSS (null-initialisierte Variablen):** 29.128 Bytes

### 2. Instruction RAM (IRAM)
* **Verwendet:** 62.707 / 65.536 Bytes (**95%**) ⚠️
  * **ICACHE (Flash Instruction Cache):** 32.768 Bytes (reserviert)
  * **IRAM (Code in IRAM):** 29.939 Bytes

### 3. Code im Flash-Speicher (IROM)
* **Verwendet:** 405.832 / 1.048.576 Bytes (**38%**, ca. 405 KB von 1 MB)

---

## Verwendete Bibliotheken & Abhängigkeiten

### ESP8266 Core & System-Bibliotheken
* `ESP8266WiFi` – WLAN-Konnektivität
* `ESP8266WebServer` – Webserver-Funktionalität
* `ESP8266mDNS` – Netzwerk-Erkennung über mDNS
* `ESP8266SdFat` – SD-Karten-Unterstützung
* `EEPROM` – Persistenter Speicher
* `SPI` – SPI-Bus-Kommunikation
* `EspSoftwareSerial` – Serielle Software-Schnittstelle

### Drittanbieter-Bibliotheken (müssen im libraries Ordner installiert sein)
* **PubSubClient** – MQTT-Client für IoT-Kommunikation
* **ArduinoJson** – JSON-Verarbeitung
* **CircularBuffer** – Eventhandling

### Eigene Module (werden über Installscript installiert) 
* `MaikOS` (Core-Framework)
* `MaikBS-ESP` (Board Support für ESP8266)
* `MaikOS-WIFI` & `MaikOS-NET` (Netzwerk-Handling)
* `MaikOS-SD` (Verwendung von SdFat und Shell Kommandos für Filesystem )
* `MaikAP-Kermit` & `MaikAP-Kermit-Sensor` (Gemeinsame Datenstrukturen oder Applikationslogik für ESP oder Mega)
* `MaikOS-HCOM` (serielle Master Slave Kommunikation)
* `MaikOS-CLI` (Kommandozeileninterpreter)

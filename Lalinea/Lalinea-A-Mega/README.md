# Lalinea-A-Mega

[Zurück](../README.md)

Diser Sketch übernimmt das Auslesen der Sensoren und die Regelung der Motoren. Er kommuniziert über eine serielle Schnittstelle mit einem ESP8266 Board das die Wlan Kommunikation und die Speicherung von Daten auf SD Karte übernimmt (Lalinea-A-ESP-Sketch).
Damit der QTR Sensor verwendet werden kann wurde das Arduino Uno gegen eine Arduino Mega2560 getauscht. 

## Hardware-Anforderungen

* **Mikrocontroller:** Arduino Mega 2560 (oder kompatibles AVR-Board mit 256 KB Flash / 8 KB SRAM)
* **Sensoren & Aktoren:** QTR-Liniensensoren, MakeBlock Me-Base Shield v2.0 / Makeblock Komponenten

## Verwendete Bibliotheken

Um das Projekt erfolgreich zu kompilieren, müssen folgende Bibliotheken in der Arduino-IDE bzw. im `libraries`-Ordner vorhanden sein:

### Eigene / Projektspezifische Bibliotheken (AosAdventure)
* `MaikOS` (`v0.1`) – Basis-Betriebssystem / Framework
* `MaikBS-AVR` (`v0.1`) – AVR-spezifisches Board-Support-Paket
* `MaikAP-Lalinea` (`v0.1`) – Gemeinsame Daten für ESP und Mega2560 Sketches
* `MaikOS-HCOM` (`v0.1`) – Kommunikationsmodul
* `MaikOS-CLI` (`v0.1`) – Command-Line-Interface

### Externe Bibliotheken
* **MakeBlock Drive Updated** (`v3.31.0`) – Ansteuerung von MakeBlock-Hardware
* **ArduinoJson** (`v6.21.6`) – JSON-Parsing und -Serialisierung
* **QTRSensors** (`v4.0.0`) – Auslesen der Pololu QTR-Reflexionssensoren
* **Timezone** (`v1.3.2`) – Zeitzonen-Verwaltung
* **Time** (`v1.6.1`) – Zeit- und Datumsfunktionen

### Arduino AVR Core Bibliotheken (Standard)
* `SoftwareSerial` (`v1.0`)
* `EEPROM` (`v2.0`)
* `Wire` (`v1.0`)

## Build-Informationen & Speicherverbrauch

Das Projekt wurde mit dem Arduino AVR Core (`v1.8.8`) und `avr-gcc 7.3.0` kompiliert. Der aktuelle Ressourcenverbrauch sieht wie folgt aus:

| Speichertyp | Belegt | Verfügbar (Gesamt) | Auslastung |
| :--- | :--- | :--- | :--- |
| **Programmspeicher (Flash)** | 24.650 Bytes | 253.952 Bytes | **9 %** |
| **Dynamischer Speicher (SRAM)** | 2.367 Bytes | 8.192 Bytes | **28 %** *(5.825 Bytes frei für lokale Variablen)* |

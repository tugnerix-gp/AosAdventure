# Lalinea-Uno

[Zurück](../README.md)

Makeblock-Standardversion des Linienfolger-Roboters mittels ArduinoUNO sowie dem *Makeblock Me-Base Shield v2.0* und den Makeblock Sensoren. Für den Servo wurde eine zusätzliche 5V Fixspannungsversorgung hinzugefügt.
Das die ArduinoJson Lib benötigt wird liegt daran das die MaikAP-Lalinea Lib eingebunden wird. Hier gibt es noch einen Design Fehler der noch behoben werden muss.

## Hardware-Anforderungen

* **Mikrocontroller:** Arduino Uno (ATmega328P mit 32 KB Flash / 2 KB SRAM)
* **Erweiterungen & Treiber:** Makeblock Me-Base Shield v2.0
* **Sensoren & Aktoren:** Makeblock Line Sensor, Ultraschallsensor, IR-Empfänger und Fernsteuerung, DC-Motoren / Servo (über RJ25-Ports)

## Verwendete Bibliotheken

Um das Projekt erfolgreich zu kompilieren, müssen folgende Bibliotheken in der Arduino-IDE bzw. im `libraries`-Ordner vorhanden sein:

### Eigene / Projektspezifische Bibliotheken (AosAdventure)
* `MaikOS` (`v0.1`) – Basis-Betriebssystem / Framework
* `MaikBS-AVR` (`v0.1`) – AVR-spezifisches Board-Support-Paket

### Externe Bibliotheken
* **MakeBlock Drive Updated** (`v3.31.0`) – Ansteuerung der Makeblock-Motoren, Servos und Sensoren
* **ArduinoJson** (`v6.21.6`) – JSON-Parsing und -Serialisierung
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
| **Programmspeicher (Flash)** | 14.670 Bytes | 32.256 Bytes | **45 %** |
| **Dynamischer Speicher (SRAM)** | 1.426 Bytes | 2.048 Bytes | **69 %** *(622 Bytes frei für lokale Variablen)* |

> **Hinweis zum SRAM:** Mit **69 %** Auslastung verbleiben **622 Bytes** für lokale Variablen und den Stack. Bei Erweiterungen sollte daher auf sparsame RAM-Nutzung geachtet werden.

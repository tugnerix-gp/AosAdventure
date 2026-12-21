# LalineaLC-Uno

[Zurück](../README.md)

Low-Cost-Variante des Linienfolger-Roboters auf Osoyoo-Hardwarebasis.
Statt den 4 Räder Antrieb wurden nur 2 Räder und eine Rolle verbaut.
ArduinoJson wird nur benötigt weil MaikAP-Lalinea Lib eingebunden wird.(sollte noch behoben werden)


## Hardware-Anforderungen

* **Mikrocontroller:** Arduino Uno (ATmega328P mit 32 KB Flash / 2 KB SRAM)
* **Erweiterungen & Treiber:**
  * Osoyoo-Shield (inkl. integriertem ESP12S-Modul)
  * Platine mit L298N Doppel-H-Brücke als Motortreiber
* **Sensoren & Aktoren:**
  * Liniensensor-Modul
  * Ultraschall-Entfernungsmesser auf einem 120°-Schwenk-Servo
  * IR-Empfänger für Fernsteuerung

## Verwendete Bibliotheken

Um das Projekt erfolgreich zu kompilieren, müssen folgende Bibliotheken in der Arduino-IDE bzw. im `libraries`-Ordner vorhanden sein:

### Eigene / Projektspezifische Bibliotheken (AosAdventure)
* `MaikOS` (`v0.1`) – Basis-Betriebssystem / Framework
* `MaikBS-AVR` (`v0.1`) – AVR-spezifisches Board-Support-Paket

### Externe Bibliotheken
* **ArduinoJson** (`v6.21.6`) – JSON-Parsing und -Serialisierung
* **IRremote** (`v4.7.1`) – Auslesen und Dekodieren der IR-Fernbedienung
* **Timezone** (`v1.3.2`) – Zeitzonen-Verwaltung
* **Time** (`v1.6.1`) – Zeit- und Datumsfunktionen

### Arduino Standard- & AVR Core Bibliotheken
* `Servo` (`v1.2.2`) – Ansteuerung des Schwenk-Servos für den Ultraschallsensor
* `EEPROM` (`v2.0`) – Nichtflüchtige Speicherung von Konfigurationen

## Build-Informationen & Speicherverbrauch

Das Projekt wurde mit dem Arduino AVR Core (`v1.8.8`) und `avr-gcc 7.3.0` kompiliert. Der aktuelle Ressourcenverbrauch sieht wie folgt aus:

| Speichertyp | Belegt | Verfügbar (Gesamt) | Auslastung |
| :--- | :--- | :--- | :--- |
| **Programmspeicher (Flash)** | 17.054 Bytes | 32.256 Bytes | **52 %** |
| **Dynamischer Speicher (SRAM)** | 915 Bytes | 2.048 Bytes | **44 %** *(1.133 Bytes frei für lokale Variablen)* |

> **Hinweis zu Hardware-Timern:** Auf dem ATmega328P nutzt die `Servo`-Bibliothek standardmäßig **Timer1**, während `IRremote` (`v4.x`) standardmäßig **Timer2** verwendet, sodass beide konfliktfrei parallel laufen.

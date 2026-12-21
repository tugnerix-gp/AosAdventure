# Lalinea-ESP (ESP8266)

[Zurück](../README.md)

Lalinea Sketch für den **ESP8266**. Dieser Sketch übernimmt die Netzwerk-, WLAN-, MQTT-, Webserver- und SD-Karten-Funktionalitäten und kommuniziert über eine Software serielle Schnittstelle mit dem ArduinoMega2560, Lalinae-A-Mega Sketch welcher die Sensoren und Motorsteuerung übernimmt.

## Hardware-Anforderungen

* **Mikrocontroller:** ESP8266 (z. B. NodeMCU 1.0, Wemos D1 Mini mit mindestens 1 MB Flash / 80 KB User-RAM)
* **Peripherie:** SD-Kartenmodul (SPI), serielle Verbindung zum Hauptcontroller (z. B. Arduino Mega via `MaikOS-HCOM`)

## Verwendete Bibliotheken

Um das Projekt erfolgreich zu kompilieren, müssen folgende Bibliotheken in der Arduino-IDE bzw. im `libraries`-Ordner vorhanden sein:

### Eigene / Projektspezifische Bibliotheken (AosAdventure)
* `MaikOS` (`v0.1`) – Basis-Betriebssystem / Framework
* `MaikBS-ESP` (`v0.1`) – ESP8266-spezifisches Board-Support-Paket
* `MaikOS-WIFI` (`v0.1`) – WLAN-Verwaltung
* `MaikOS-NET` (`v0.1`) – Netzwerk-Abstraktion / Protokolle
* `MaikOS-SD` (`v0.1`) – Dateisystem- und SD-Karten-Anbindung
* `MaikAP-Lalinea` (`v0.1`) – Gemeinsame Datenstrukturen für ESP8266 und Mega Sketche
* `MaikOS-HCOM` (`v0.1`) – Host-/Inter-Chip-Kommunikation
* `MaikOS-CLI` (`v0.1`) – Command-Line-Interface

### Externe Bibliotheken
* **PubSubClient** (`v2.8`) – MQTT-Client für IoT-Kommunikation
* **ArduinoJson** (`v6.21.6`) – JSON-Parsing und -Serialisierung
* **CircularBuffer** (`v1.4.0`) – Ringpuffer für Event Handling

### ESP8266 Core Bibliotheken (`v3.1.2`)
* `ESP8266WiFi` (`v1.0`)
* `ESP8266WebServer` (`v1.0`)
* `ESP8266mDNS` (`v1.2`)
* `ESP8266SdFat` (`v2.1.1`)
* `EspSoftwareSerial` (`v8.0.1`)
* `SPI` (`v1.0`)
* `EEPROM` (`v1.0`)

## Build-Informationen & Speicherverbrauch

Das Projekt wurde mit dem **ESP8266 Arduino Core (`v3.1.2`)** kompiliert. Der Ressourcenverbrauch teilt sich wie folgt auf:

| Speicherbereich | Belegt | Verfügbar (Gesamt) | Auslastung | Details |
| :--- | :--- | :--- | :--- | :--- |
| **Flash (IROM)** | 391.516 Bytes | 1.048.576 Bytes | **37 %** | Programmcode im Flash (`ICACHE_FLASH_ATTR`) |
| **User-RAM (DRAM)** | 33.168 Bytes | 80.192 Bytes | **41 %** | `DATA`: 1.668 B · `RODATA`: 2.868 B · `BSS`: 28.632 B |
| **Instruction RAM (IRAM)** | 62.707 Bytes | 65.536 Bytes | **95 %** | `ICACHE`: 32.768 B · `IRAM`: 29.939 B *(2.829 B frei)* |

> **Hinweis zum IRAM:** Die IRAM-Auslastung liegt bei **95 %**. Sollten weitere Interrupt-Routinen (`IRAM_ATTR`) oder zeitkritische Funktionen hinzugefügt werden, empfiehlt es sich, nicht-zeitkritischen Code explizit mit `ICACHE_FLASH_ATTR` ins Flash auszulagern.


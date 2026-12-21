# Rudolf-ESP (ESP8266)

[Zurück](../README.md)

Ein LED Pixel Matrix Display umgesetzt mit dem ESP8266.
Eine fertige NeoPixel Matrix mit 32x8 Pixel wird verwendet.
Ein zusätzlicher 150 Pixel NeonPixel Strip ist angeschlossen und dient als Anzeige
für Temeratur oder Dekorationsbeleuchtung.
Mit der fertigen Matrix gibt es Probleme mit übersteuerten Pixel. Also hell oder in grellen Farben
aufblitzende Pixel. Hier wurden wohl billig Pixel Controller verbaut.
Mit FastLED kommt überhaupt kein Bild zustande, mit Adafruit NeoPixel geht es.
Vor der LED Pixel Matrix ist ein 2-3mm dickes milchig weisses Plexiglas montiert.
Dadurch kommt die Farbe der Pixel besser zur Geltung.

Als Library kann Adafruit NeoPixel oder FastLED verwendet werden.


## 🛠️ Build-Umgebung & Plattform

* **Zielplattform:** `esp8266:esp8266` (Core Version `3.1.2`)

## 📚 Verwendete Bibliotheken

### Eigene / Projekt-spezifische Bibliotheken (AosAdventure, Symlinks mittels Installskript installiert)

| Bibliothek | Version | Lokaler Pfad |
| :--- | :--- | :--- |
| `MaikAP-Rudolf` | `0.1` | `AosAdventure/Rudolf/MaikAP-Rudolf` |
| `MaikOS` | `0.1` | `AosAdventure/MaikOS/MaikOS` |
| `MaikBS-ESP` | `0.1` | `AosAdventure/MaikOS/MaikBS-ESP` |
| `MaikOS-WIFI` | `0.1` | `AosAdventure/MaikOS/MaikOS-WIFI` |
| `MaikOS-SD` | `0.1` | `AosAdventure/MaikOS/MaikOS-SD` |
| `MaikOS-NET` | `0.1` | `AosAdventure/MaikOS/MaikOS-NET` |
| `MaikOS-CLI` | `0.1` | `AosAdventure/MaikOS/MaikOS-CLI` |

### Externe Drittanbieter-Bibliotheken, die im libraries Ordner intsalliert werden müssen

| Bibliothek | Version | Lokaler Ordner |
| :--- | :--- | :--- |
| **ArduinoJson** | `6.21.6` | `libraries/ArduinoJson` |
| **PubSubClient** | `2.8` | `libraries/PubSubClient` |
| **Adafruit NeoPixel** | `1.16.0` | `libraries/Adafruit_NeoPixel` |
| **Adafruit GFX Library** | `2.0.1` | `libraries/Adafruit_GFX_Library` |
| **Adafruit BusIO** | `1.17.4` | `libraries/Adafruit_BusIO` |
| **Adafruit NeoMatrix** | `1.3.3` | `libraries/Adafruit_NeoMatrix` |
| **Callback** | `1.1` | `libraries/Callback` |

### Integrierte ESP8266-Core-Bibliotheken (`v3.1.2`)

| Bibliothek | Version |
| :--- | :--- |
| `ESP8266SdFat` | `2.1.1` |
| `ESP8266WiFi` | `1.0` |
| `ESP8266mDNS` | `1.2` |
| `ESP8266WebServer` | `1.0` |
| `SPI` | `1.0` |
| `Wire` | `1.0` |
| `EEPROM` | `1.0` |

## 📊 Speicherverbrauch (Build-Statistik)

* **Dynamischer Speicher (RAM – Globale & statische Variablen):** `33.772 Bytes` / `80.192 Bytes` (**42 %** belegt)
  * `DATA` (initialisierte Variablen): `1.680 Bytes`
  * `RODATA` (Konstanten): `2.924 Bytes`
  * `BSS` (null-initialisierte Variablen): `29.168 Bytes`
* **Instruction RAM (IRAM):** `61.359 Bytes` / `65.536 Bytes` (**93 %** belegt)
  * `ICACHE` (reservierter Flash-Instruction-Cache): `32.768 Bytes`
  * `IRAM` (Code im IRAM): `28.591 Bytes`
* **Programmspeicher (Flash / IROM):** `429.512 Bytes` / `1.048.576 Bytes` (**40 %** belegt)

## ⚠️ Hinweise zur Kompilierung

* **Hohe IRAM-Auslastung (93 %):** Der Instruction-RAM ist bereits stark ausgelastet (`4.177 Bytes` verbleibend). Bei weiteren Funktionen mit `IRAM_ATTR` oder `ICACHE_RAM_ATTR` (z. B. Interrupt-Routinen) sollte der Verbrauch im Blick behalten werden.

* **Plattformwechsel (AVR → ESP8266):** Im Gegensatz zur Mega-Variante werden hier für Netzwerk, Dateisystem und Board-Support die nativen ESP8266-Bibliotheken (`MaikBS-ESP`, `MaikOS-WIFI`, `ESP8266SdFat`) genutzt.

## Zusätzliche Bibliotheken für den Umstieg auf FastLED
Die Lib FastLED_NeoPixel wurde im Arduino Libraries Verzeichnis ersetzt durch FastLed_Nanit_Koval, es ist aber die gleiche Bibliothek.

Zusätzlich muss in FastLED_NeoMatrix.h in Zeile 59:
* `uint16_t backend_fps() const override { return _backend_fps; }`
durch
* `uint16_t backend_fps() const { return _backend_fps; }`
ersetzt werden.

| Bibliothek | Version | Lokaler Ordner |
| :--- | :--- | :--- |
| **FastLED** | `3.10.10` | `libraries/FastLED` |
| **FastLed_Nanit_Koval** | `1.0.0` | `libraries/FastLed_Nanit_Koval` |
| **FastLED NeoMatrix** | `1.2` | `libraries/FastLED_NeoMatrix` |
| **Framebuffer GFX** | `1.2` | `libraries/Framebuffer_GFX` |


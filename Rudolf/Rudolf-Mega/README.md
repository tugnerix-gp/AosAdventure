# Rudolf-Mega

[Zurück](../README.md)

Ein LED Pixel Matrix Display umgesetzt mit dem ArduinoMega2560.
Ein NeoPixel Strip mit 300 Pixel wurde zu einer 30x7 Matrix umgebaut.
Die Restlichen 90 Pixel sind als Pixel Strip Anzeige in Verwendung.
Zusätzlich kann noch ein RGB Stip (keine Pixel) angeschlossen werden.
Mit der selbst gebauten Matrix gibt es keine übersteuerten Pixel. Also keine hell oder in grellen Farben
aufblitzende Pixel.
Vor der LED Pixel Matrix ist ein 2-3mm dickes milchig weisses Plexiglas montiert.
Vor den NeoPixel Strip wurden milchig transparente Heissklebe Stangen montiert.
Dadurch kommt die Farbe der Pixel besser zur Geltung.
Für den Netzwerk Anschluss ist ein Ethernet Shield V1.0 mit einem W5100 Chip in Verwendung.
Obwohl die Verwendung dieses Shieldes praktisch ist da man es direkt auf das Mega2560 Board stecken kann, 
und es zusätzlich einen Micro SD Kartenslot besitzt, ist desen Verwendung nicht zu empfehlen!
Dieses Board hat mehrere Probleme:
* Die 3,3V für die SD Karten Signale werden über Spannungsteiler realisiert. (kann, aber muss nicht immer funktionieren)
* Ohne Umbau muss zuerst der Reset Taster gedrückt werden damit der Ethernet Chip funktioniert. (RC Glied Umbau ?)
* Der Wiznet W5100 Chip hat maximal nur 4 Sockets und weniger Ram als der W5500 (8 Sockets)


Als Library kann Adafruit NeoPixel oder FastLED verwendet werden.


## 🛠️ Build-Umgebung & Plattform

* **Zielplattform:** `arduino:avr` (Core Version `1.8.8`)
* **Compiler:** `avr-gcc` (`7.3.0-atmel3.6.1-arduino7`)
* **Sketch:** `Rudolf-Mega.ino`

## 📚 Verwendete Bibliotheken

### Eigene / Projekt-spezifische Bibliotheken (AosAdventure, werden über das Installskript installiert)

| Bibliothek | Version | Lokaler Pfad |
| :--- | :--- | :--- |
| `MaikAP-Rudolf` | `0.1` | `AosAdventure/Rudolf/MaikAP-Rudolf` |
| `MaikOS` | `0.1` | `AosAdventure/MaikOS/MaikOS` |
| `MaikOS-SD` | `0.1` | `AosAdventure/MaikOS/MaikOS-SD` |
| `MaikOS-NET` | `0.1` | `AosAdventure/MaikOS/MaikOS-NET` |
| `MaikBS-AVR` | `0.1` | `AosAdventure/MaikOS/MaikBS-AVR` |
| `MaikOS-CLI` | `0.1` | `AosAdventure/MaikOS/MaikOS-CLI` |

### Externe Drittanbieter-Bibliotheken, müssen im libraries Ordner installiert werden.

| Bibliothek | Version | Lokaler Ordner |
| :--- | :--- | :--- |
| **ArduinoJson** | `6.21.6` | `libraries/ArduinoJson` |
| **SdFat** | `2.3.0` | `libraries/SdFat` |
| **PubSubClient** | `2.8` | `libraries/PubSubClient` |
| **Adafruit NeoPixel** | `1.16.0` | `libraries/Adafruit_NeoPixel` |
| **Adafruit GFX Library** | `2.0.1` | `libraries/Adafruit_GFX_Library` |
| **Adafruit BusIO** | `1.17.4` | `libraries/Adafruit_BusIO` |
| **Adafruit NeoMatrix** | `1.3.3` | `libraries/Adafruit_NeoMatrix` |
| **Callback** | `1.1` | `libraries/Callback` |
| **Bounce2** | `2.71` | `libraries/Bounce2` |
| **Ethernet** | `2.0.2` | `libraries/Ethernet` |
| **Timezone** | `1.3.2` | `libraries/Timezone` |
| **Time** | `1.6.1` | `libraries/Time` |

### Integrierte Arduino AVR-Standardbibliotheken

| Bibliothek | Version |
| :--- | :--- |
| `SPI` | `1.0` |
| `Wire` | `1.0` |
| `EEPROM` | `2.0` |

## ⚠️ Hinweise zur Kompilierung

* **Bibliothekskonflikt (`Ethernet.h`):** Es wurden mehrere Versionen von `Ethernet.h` gefunden. Für den Build wurde aktiv verwendet:
  * ✅ **Verwendet:** `libraries/Ethernet` (Version `2.0.2`)
  * ❌ **Ignoriert:** `.arduino15/libraries/Ethernet` sowie `libraries/EthernetENC`

## 📊 Speicherverbrauch (Build-Statistik)

* **Programmspeicher (Flash):** `166.424 Bytes` / `253.952 Bytes` (**65 %** belegt)
* **Dynamischer Speicher (RAM / Globale Variablen):** `3.893 Bytes` / `8.192 Bytes` (**47 %** belegt – `4.299 Bytes` frei für lokale Variablen)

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


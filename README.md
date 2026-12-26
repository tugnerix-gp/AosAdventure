![AosAdventure_Logo](doc/AosAdventure_Logo_128.png)

**AosAdventure** beinhaltet Sketches und Libraries für Arduino, die zusammen mit Drittanbieter-Bibliotheken (3rd-Party Libraries) und Board-Packages eine einheitliche Basisfunktionalität (OS) für verschiedene Mikrocontroller-Boards bereitstellen.

---

## Basisfunktionalität (MaikOS)

1. **Commandline Interpreter (Shell)**  
   Basiert auf der `SimpleSerialShell`-Library. Kann wahlweise über die serielle Schnittstelle (RS232/USB) oder per Telnet verwendet werden und ermöglicht eine einfache Interaktion mit dem Sketch.
2. **SD-Karten-Zugriff**  
   Als Dateisystem wird die `SdFat`-Library verwendet.
3. **Einstellungen (Konfiguration)**  
   Werden auf der SD-Karte als JSON-Textdatei (`ArduinoJson`-Library) sowie zusätzlich im internen EEPROM bzw. Flash abgespeichert.
4. **Syslog**  
   Wird zu Debug-Zwecken auf die SD-Karte geschrieben.
5. **Netzwerk-Funktionalität**  
   Telnet, NTP-Client, Webserver und MQTT-Client (`PubSubClient`-Library). Der Webserver zeigt Systeminformationen und Netzwerkeinstellungen an.
6. **GUI-Library für TFT-Displays**  
   Grafische Benutzeroberfläche für angeschlossene TFT-Displays.

## Enthaltene Anwendungen

Zusätzlich sind noch einige Anwendungsbeispiele enthalten:

1. **Linienfolger-Roboter** [Lalinea](Lalinea/README.md)
2. **LED-NeoPixel-Matrix-Display** [Rudolf](Rudolf/README.md)
3. **Wetterstation** [Kermit](Kermit/README.md)
4. **Zufallszahlengenerator** [Rant](Rant/Rant-Mega/README.md)

---

## Verzeichnisstruktur

```text
AosAdventure
 ├── Default              Basis-Sketch für verschiedene Boards
 │    ├── APP_Due         Arduino Due (SD-Karte, Ethernet)
 │    ├── APP_ESP         ESP8266 / NodeMCU (SD-Karte, WiFi)
 │    ├── APP_ESP32       ESP32 DevModule u. a. (SD-Karte, WiFi)
 │    ├── APP_Maple       Maple-Boards (veraltet, wird durch APP_STM32 ersetzt)
 │    ├── APP_Mega        Arduino Mega 2560 (SD-Karte, Ethernet)
 │    ├── APP_R4          Arduino UNO R4 WiFi (sollte nach APP_R4_W umbenannt werden: SD-Karte, WiFi)
 │    ├── APP_R4_MIN      Arduino UNO R4 Minima (SD-Karte, Ethernet)
 │    ├── APP_RP2040      Raspberry Pi Pico RP2040 (SD-Karte, Ethernet)
 │    ├── APP_RP2040_W    Raspberry Pi Pico W RP2040 (SD-Karte, WiFi)
 │    ├── APP_STM32       STM32-Boards wie Bluepill, Blackpill, Discovery (SD-Karte, Ethernet)
 │    └── APP_Uno         Arduino Uno (nur Serial-Shell; Ethernet, SD-Karte & TFT wegen Ressourcenmangel nicht sinnvoll)
 ├── doc                  Dokumentation
 ├── Grove                Olivenhain-Sketch (diverse Sensoren und Aktoren für Arduino Mega 2560)
 ├── Gui                  Basis-Sketch mit GUI
 │    ├── Gui-Due         Arduino Due (TFT-Shield)
 │    ├── Gui-Mega        Arduino Mega 2560 (TFT-Shield)
 │    ├── Gui-R4          Arduino UNO R4 (TFT-Shield)
 │    └── Gui-Uno         Arduino Uno (TFT-Shield, nur minimal möglich)
 ├── GuiLV                GUI-Sketch mit LVGL Graphic Library (benötigt viel RAM & Flash)
 │    └── GuiLV-Due       Arduino Due (TFT-Shield)
 ├── install              Installations-Skripte
 │    ├── create_library_symlinks.sh    Erzeugt symbolische Links im Arduino/libraries-Ordner (Linux/macOS)
 │    └── create_library_junctions.bat  Erzeugt Junctions für Windows (ungetestet)
 ├── Kermit               Wetterstation-Sketch
 │    ├── Kermit-A-ESP    ESP8266 mit Uno als Sensor-Board (Anbindung über SoftwareSerial – sollte nicht verwendet werden)
 │    ├── Kermit-A-Uno    Uno-Sensor-Board für ESP8266
 │    ├── Kermit-Mega     Arduino Mega 2560
 │    ├── MaikAP-Kermit   Library für Kermit
 │    └── MaikAP-Kermit-Sensor  Library für das Sensor-Board
 ├── Lalinea              Linienfolger-Roboter-Sketch
 │    ├── Lalinea-A-ESP   WiFi-Verbindung für Arduino Mega
 │    ├── Lalinea-A-Mega  Arduino Mega 2560 mit Makeblock
 │    ├── LalineaLC-Uno   Low-Cost-Variante (ohne Makeblock) für Arduino Uno
 │    ├── Lalinea-Uno     Arduino Uno mit Makeblock (kein WiFi, keine SD-Karte)
 │    └── MaikAP-Lalinea  Library für Lalinea
 ├── MaikOS               Libraries für Betriebssystem-Funktionen
 │    ├── MaikBS-ARM      Board-Support-Library für Arduino SAM Boards (sam: Arduino Due)
 │    ├── MaikBS-AVR      Board-Support-Library für Arduino AVR Boards (avr: Arduino Uno, Mega 2560)
 │    ├── MaikBS-ESP      Board-Support-Library für ESP8266 (NodeMCU Modul 12E)
 │    ├── MaikBS-ESP32    Board-Support-Library für ESP32 (ESP32 DevModule)
 │    ├── MaikBS-Maple    Board-Support-Library für Maple (wird durch MaikBS-STM32 ersetzt)
 │    ├── MaikBS-R4       Board-Support-Library für Arduino UNO R4 Boards
 │    ├── MaikBS-RP2040   Board-Support-Library für Raspberry Pi Pico Boards
 │    ├── MaikBS-STM32    Board-Support-Library für STM32 MCU based Boards
 │    ├── MaikOS          Kern-Library für allgemeine Funktionen
 │    │    └── Options.h  Benutzerkonfiguration (hier muss die verwendete App ausgewählt werden!)
 │    ├── MaikOS-BENCHMARK  Library für Benchmark-Funktionen
 │    ├── MaikOS-CLI      Library für Commandline-Interpreter
 │    ├── MaikOS-GUI      Library für Graphical User Interface
 │    ├── MaikOS-HCOM     Library für Software-Serial-Kommunikation (sollte nicht verwendet werden)
 │    ├── MaikOS-NET      Library für Netzwerk-Funktionen
 │    ├── MaikOS-SD       Library für SD-Karten-Funktionen (verwendet SdFat)
 │    └── MaikOS-WIFI     Library für WiFi-Funktionen
 ├── Rant                 Zufallszahlengenerator-Sketch
 │    └── Rant-Mega       Arduino Mega 2560
 ├── Robbi                Schrittmotoren-Roboter-Sketch (in Arbeit)
 │    ├── MaikAP-Robbi    Library für Robbi
 │    ├── Robbi-A-Arm-Uno     Roboterarm
 │    ├── Robbi-A-Drive-Uno   Kettenantrieb
 │    ├── Robbi-A-ESP32       WiFi & Hauptapplikation
 │    └── RobbiLC-Uno     Low-Cost-Roboter mit Plastikarm und einfachen RC-Servomotoren
 └── Rudolf               LED-NeoPixel-Matrix-Display-Sketch
      ├── images          Bilder für die Anzeige am Display
      ├── MaikAP-Rudolf   Library für Rudolf
      ├── Rudolf-ESP      ESP8266
      └── Rudolf-Mega     Arduino Mega 2560
```

---

## Installation

### 1. AosAdventure in den Arduino-Sketchbook-Ordner klonen

```bash
cd ~/Arduino
git clone https://github.com/tugnerix-gp/AosAdventure.git
```

Danach lässt sich der gewünschte Sketch direkt in der Arduino IDE öffnen über:  
`File -> Sketchbook -> AosAdventure -> ...`

### 2. AosAdventure-Libraries verlinken

Mit dem Installationsskript werden symbolische Links im Ordner `~/Arduino/libraries` angelegt, die direkt auf die Libraries innerhalb von `AosAdventure` verweisen. So müssen keine Dateien kopiert oder doppelt gepflegt werden:

```bash
chmod +x ~/Arduino/AosAdventure/install/create_library_symlinks.sh
~/Arduino/AosAdventure/install/create_library_symlinks.sh
```

### 3. Benötigte Board-Packages installieren

#### Boardverwalter-URLs hinzufügen
Trage unter `Arduino IDE -> File -> Preferences -> Additional Board Manager URLs` folgende URLs ein:

```text
https://arduino.esp8266.com/stable/package_esp8266com_index.json
https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json
https://espressif.github.io/arduino-esp32/package_esp32_index.json
https://github.com/stm32duino/BoardManagerFiles/raw/main/package_stmicroelectronics_index.json
```

#### Board-Packages im Boards Manager installieren
Öffne `Arduino IDE -> Boards Manager` (linke Seitenleiste, zweites Symbol von oben) und installiere:

* **Arduino AVR Boards** `1.8.8` *(Arduino Uno, Arduino Mega 2560, ...)*
* **Arduino UNO R4 Boards** `1.6.0` *(Arduino UNO R4 Minima, Arduino UNO R4 WiFi)*
* **Arduino SAM Boards** `1.6.12` *(Arduino Due – SAM ARM Cortex)*
* **esp32** by Espressif `4.0.0` *(ESP32-Boards)*
* **esp8266** by ESP8266 Community `3.1.2` *(ESP8266-Boards)*
* **Raspberry Pi Pico/RP2040/RP2350** `6.4.0` *(Raspberry-Pi-Pico-Boards)*
* **STM32 MCU based boards** by STMicroelectronics `3.1.0` *(STM32 ARM Cortex Boards)*

### 4. Benötigte 3rd-Party Libraries installieren

Öffne `Arduino IDE -> Library Manager` (linke Seitenleiste, drittes Symbol von oben) und installiere die jeweiligen Bibliotheken.

#### Automatisch installierte Libraries im `.arduino15/libraries` Ordner:
* **Ethernet** `2.0.2`
* **LiquidCrystal** `1.0.7`
* **Servo** `1.2.2`

#### Libraries die immer aus den Core Packages (Board) in `.arduino15/packages` genommen werden:
* **Wire**
* **SPI**
* **EEPROM**

#### Für `APP_Uno` wird nur benötigt:
* **Timezone** `1.3.2`
* **Time** `1.6.1` *(wird automatisch als Abhängigkeit mitinstalliert)*
* **CircularBuffer by AgileWare** `1.4.0`
* *(Hinweis: `SimpleSerialShell 1.0.0` wurde direkt in `AosAdventure` integriert. Da es nur aus zwei Dateien besteht, kein Patch notwendig ist und die Library anscheinend nicht mehr weiterentwickelt wird.)*

#### Für alle anderen `Default`-Apps sind zusätzlich notwendig:
* **SdFat** `2.3.0`
* **PubSubClient** `2.8`
* **ArduinoJson** `6.21.6` *(wichtig: Version 6.x verwenden, nicht Version 7.x)*
* **Ethernet** `2.0.2` *(nicht notwendig, nur falls man den SPI Takt anpassen möchte)
* **EthernetENC** `2.0.5` *(nur erforderlich, falls ein ENC28J60-Modul verwendet wird – nicht empfohlen, besser ein WIZnet W5500-Modul nutzen)*
* *(Hinweis: `NTPClient 3.2.1` wurde ebenfalls direkt in `AosAdventure` integriert, sodass kein Patch notwendig ist.)*
* 
#### Für die Basis-GUI-Apps (`Gui`) wird zusätzlich benötigt:
* **Adafruit_GFX** `2.0.0`
* **Adafruit_BusIO** `1.17.4`
* **Adafruit_TouchScreen** `1.1.6`
* **MCUFRIEND_kbv** `3.0.0`

---

### 5. `SdFat` 2.3.0 Library anpassen

Es wird nur `SDFAT_FILE_TYPE 3` unterstützt.

#### 5.1 Für ESP32: `#define HAS_INCLUDE_FS_H` auskommentieren
Datei: `~/Arduino/libraries/SdFat/src/SdFat.h`
```cpp
// Only define File if FS.h is not included.
// Line with test for __has_include must not have operators or parentheses.
#if defined __has_include
#if __has_include(<FS.h>)
//#define HAS_INCLUDE_FS_H
#endif  // __has_include(<FS.h>)
#endif  // defined __has_include
#ifndef HAS_INCLUDE_FS_H
```

#### 5.2 Für ESP8266: `SdFat.h` umbenennen und Konfiguration anpassen
Das ESP8266-Board-Package bringt eine eigene `SdFat`-Version mit. Damit diese (und nicht die in Arduino/libraries/SdFat installierte Lib) genutzt werden kann, muss die Header-Datei im Board-Package umbenannt werden:

1. **Header umbenennen:**
   ```bash
   mv ~/.arduino15/packages/esp8266/hardware/esp8266/3.1.2/libraries/ESP8266SdFat/src/SdFat.h \
      ~/.arduino15/packages/esp8266/hardware/esp8266/3.1.2/libraries/ESP8266SdFat/src/ESP8266SdFat.h
   ```
2. **File Type auf 3 stellen:**

In `~/.arduino15/packages/esp8266/hardware/esp8266/3.1.2/libraries/ESP8266SdFat/src/SdFatConfig.h`
muss `#define SDFAT_FILE_TYPE 1` in `#define SDFAT_FILE_TYPE 3` abgeändert werden.


#### 5.3 Für RP2040: `SdFat.h` umbenennen
Auch das RP2040-Board-Package bringt eine eigene `SdFat`-Installation mit:

1. **Header umbenennen:**
   ```bash
   mv ~/.arduino15/packages/rp2040/hardware/rp2040/6.4.0/libraries/SdFat/src/SdFat.h \
      ~/.arduino15/packages/rp2040/hardware/rp2040/6.4.0/libraries/SdFat/src/RP2040SdFat.h
   ```

---

### 6. `Ethernet` 2.0.2 Library anpassen

Die `Ethernet` 2.0.2 Library ist normalerweise in `.arduino15/libraries` vorhanden. Sie kann aber auch im `Arduino/libraries` Ordner installiert werden. Bei Jumperwire und Y Verkabelung für Ethernet und SD Karte ist es ratsam den SPI Takt auf **8 MHz** bzw sogar auf **2 MHz** zu reduzieren. 

#### 6.1 SPI-Clock auf 8 MHz stellen

Datei: `~/Arduino/libraries/Ethernet/src/utility/w5100.h`
```cpp
// Safe for all chips
#define SPI_ETHERNET_SETTINGS SPISettings(8000000, MSBFIRST, SPI_MODE0)
```
*(Vorher stand hier `14000000`.)*

---

### 7. `EthernetENC` Library anpassen *(optional)*

> **Hardware-Hinweis:** Das **ENC28J60-Modul** darf ausschließlich mit **3,3 V** betrieben werden, da es bei 5 V sofort zerstört wird. Vorzuziehen ist ein **WIZnet W5500-Modul** (mit 5V- und 3,3V-Pin), welches über den **5V-Pin** versorgt werden sollte.

Falls dennoch `EthernetENC` eingesetzt wird, kann auch hier der SPI-Takt von 20 MHz auf **8 MHz**  bzw **2 MHz** bei langen Jumperwire Kabeln reduziert werden.

Datei: `~/Arduino/libraries/EthernetENC/src/utility/Enc28J60Network.cpp`
```cpp
#define SPI_ETHERNET_SETTINGS SPISettings(8000000, MSBFIRST, SPI_MODE0)
```

---

### 8. Linux-Systemeinrichtung (udev-Rules & Flash-Tools)

#### 8.1 Arduino UNO R4 udev-Rule erstellen
Datei `/etc/udev/rules.d/60-arduino.rules`:
```udev
SUBSYSTEMS=="usb", ATTRS{idVendor}=="2341", MODE:="0666"
```

#### 8.2 STM32CubeProgrammer installieren (für STM32-Boards)
1. Den **STM32CubeProgrammer** von STMicroelectronics (als Gast-Download möglich) herunterladen und nach `~/STMicroelectronics` installieren.
2. Die mitgelieferten udev-Regeln ins System kopieren und neu laden:
   ```bash
   sudo cp ~/STMicroelectronics/STM32Cube/STM32CubeProgrammer/Drivers/rules/*.rules /etc/udev/rules.d/
   sudo udevadm control --reload-rules && sudo udevadm trigger
   ```

---


## SD Karten Modul

### Micro SD Karten Modul

Mit  AMS1117 3.3V Spannungsregler und 74LVC125A oder vergleichbaren Pegelwandler Baustein.
Diese Modul ist auf Amazon unter 2 € zu kaufen, funktioniert mit 5V Arduino Boards und mit 3V Arduino Boards. Der MISO Ausgang der SD Karte geht direkt an den Pin des Moduls und liefert 3,3V und hat einen Tristate Ausgang,  das heisst wenn CS (Chip Select) für das Modul HIGH ist dann wird der Ausgang hochohmig. Dadurch funktioniert das Modul auch wenn ein Wiznet W5500 Modul als zweiter Teilnehmer am SPI Bus hängt.
Ein zusätzlicher CS Pullup ist nicht notwendig da CS über den Treiber Baustein geschliffen ist.

* Fazit: ✅ Diese Module funktionieren mit 3,3V (nur wenn für den VCC Pin auch 5V zur Verfügung stehen) und 5V Boards und mit einem weiteren SPI Bus Teilnehmer wie einem W5500 Modul! Nachteil: es muss über Jumperwire angeschlossen werden.

### TFT Display mit paralleler Anbindung und einem SD Karten Slot

Bei diesen Displays ist kein Pegelwandler für die SD Karte vorhanden. Die 5V Signale werden direkt an die SD Karte geschaltet. Eine SD Karte funktioniert aber nur bis maximal 3,6V.
Wird auf dem SPI Bus nur eine SD Karte betrieben ohne Ethernet Modul, scheint es zu funktionieren, nur das die SD Karte mit überhöter Spannung betrieben wird. Dadurch kann eine SD Karte defekt werden. Wird ein Ethernet Modul am SPI Bus als zweiter Teilnehmer angeschlossen so funktioniert entweder nur Ethernet oder nur die SD Karte. Durch die 5V auf der SD Karte wird der MISO Ausgang nicht freigegeben.

* Fazit: 🙁 Der Micro SD Karten Slot sollte nur mit 3,3V Boards (Arduino Due) verwendet werden, damit funktioniert er problemlos, auch mit einem W5500 Modul als zweites SPI Bus Peripheral. Mit 5V Boards wie dem Arduino UNO oder dem Arduino Mega 2560, sollte man den SD Karten Slot überhaupt nicht verwenden! Er funktioniert nicht mit einem W5500 Modul oder kann die SD Karte zerstören.


### Ethernet Shield 1 mit W5100 und SD Karten Slot
Dieses Ethernet Shield sollte man komplett meiden und ein W5500 Modul verwenden.
Auch die 3V für die SD Karte werden über Spannungsteiler als Pegelwandler bereitgestellt.
Es ist Glücksache ob es funktioniert oder nicht.

* Fazit: 🙁 Besser nicht verwenden!


## Ethernet Modul

### W5500 Modul mit 3V Spannungsregler

Dieses Modul verwendet einen Wiznet W5500 Chip der auch ein Link  off (Ethernet Kabel abgezogen) erkennt. Es funktioniert zusammen mit einem SD Karten Modul. Am Besten man verwendet immer den 5V Pin als Spannungsversorgung. Der MISO Ausgang ist Tristate und hat einen Pegel von 3,3V.
Ein zusätzlicher Pullup für das CS (Chip Select) Signal ist nicht notwendig. Das Board sollte beim Start über den RST Pin mit einem eigenen Reset Signal resetiert werden.

* Fazit: ✅ Dieses Modul funktioniert für 3V und 5V Boards und ist für kleines Geld bei Amazon zu kaufen. Nachteil, es muss über Jumperwire angeschlossen werden.

### Ethernet Shield 1 für Arduino UNO mit W5100 Chip.

Dieses Shield hat mehrere Probleme. Der einzige Vorteil ist, das es als Schield direkt auf das Arduino Uno oder Mega2560 gesteckt werden kann. Ohne Umbau funktioniert das Schild aber nach dem Einschalten nicht, da muss erst die Reset Taste gedrückt werden. Um das zu beheben gibt es einen RC Umbau. Dabei wird der Reset Pin umgebogen, ein 10K Widerstand auf +3,3V gelötet und ein 1uF Kondensator auf GND gelötet. Zusätzlich muss noch eine Verbindung von den unteren zwei Pads links neben den Reset Taster gelötet werden. Mit diesem Umbau funktioniert das Shield auch direkt nach dem einschalten , der W5100 wird automatisch resetet. Allerdings nur nach dem Einschalten. Nach einem Reset funktioniert die Ethernet Verbindung nicht mehr. Der W5100 Chip erkennt zusätzlich kein Link OFF und kann nur 4 Socket Verbindungen betreiben. Der SD Karten Slot funktioniert auch nicht zuverlässig.

* Fazit: ❌ Dieses Board sollte man nicht verwenden.

### Ethernet Modul mit ENC Chip

Die EthernetENC Library funktioniert nur mit dem Arduino Core. Es wird nur Ethernet unterstützd, dadurch ist zusätzliches RAM für die Netzwekbuffer notwendig. Dadurch ist es für Arduino UNO und Mega 2560 unbrauchbar da viel zu wenig RAM zur Verfügung steht. Es darf nur mit 3,3V betrieben werden. Schließt man es versehentlich an 5V an ist es sofort defekt.

* Fazit: ❌ Dieses Board sollte man nicht verwenden.

## Weitere wichtige Hardware Hinweise

### Arduino UNO R4: SPI-Pegel-Problem (MISO Pull-up)
Das **Arduino UNO R4** arbeitet intern mit **5 V Logikpegel** und benötigt für ein zuverlässiges `HIGH`-Signal mindestens **3,6 V**.

Ein **WIZnet W5500-Modul** oder **Micro SD-Karten Modul** wird zwar über den 5V-Pin versorgt, besitzt aber einen eigenen 3,3V-Spannungsregler für den W5500-Chip. Dadurch liefert das Modul auf der **MISO-Leitung** nur **3,3 V** als `HIGH`-Pegel, was vom UNO R4 nicht sicher als `HIGH` erkannt wird. Bei klassischen AVR-Boards liegt die Schaltschwelle deutlich niedriger, weshalb dort kein Problem auftritt.
* **Abhilfe am UNO R4:** Einen **10 kΩ Pull-up-Widerstand** zwischen der **MISO-Leitung** und **5 V** schalten.


### Ethernet W5500: Reset-Leitung (`RST`) richtig beschalten
Die `RST`-Leitung eines externen W5500-Moduls darf **nicht** an den `RESET`-Pin des Arduino-Boards (bzw. des 6-poligen ICSP/SPI-Steckers) angeschlossen werden. Ein interner Watchdog- oder Software-Reset des Mikrocontrollers zieht den äußeren `RESET`-Pin nicht auf `LOW`, sodass der W5500-Chip nicht zurückgesetzt wird und nach einem Absturz in einem undefinierten Zustand hängen bleiben kann.
* **Korrekter Anschluss:** Den `RST`-Pin des W5500-Moduls mit einem **freien digitalen IO-Pin** des Arduinos verbinden.
* **Initialisierung im `setup()`:** Den IO-Pin beim Starten vor `Ethernet.begin()` für **50 ms auf `LOW`** ziehen, anschließend wieder auf `HIGH` setzen und **200 ms** auf den stabilisierten Takt des W5500-Moduls warten.


### Stromversorgung (Arduino Power Supply)

Die interne 5V-Versorgung der Arduino-Boards (Uno, Mega 2560, Due usw.) – sowohl über USB als auch über die Hohlsteckerbuchse – ist **nur für das Board selbst** ausgelegt.
Selbst bei einem 5V/2A-USB-Netzteil bricht die Spannung am 5V-Pin des Arduinos bereits bei 200–300 mA Last auf **4,6 V bis 4,4 V** (oder weniger) ein.

* Sobald zusätzliche Verbraucher wie ein **Ethernet-Modul (WIZnet)**, ein **2,8" oder 3,5" TFT-Shield** oder **Relais** angeschlossen werden, muss eine **separate, stabilisierte 5V-Spannungsversorgung direkt am 5V-Pin** (nicht an `Vin`!) angeschlossen werden.
* **Typische Fehlerbilder bei Unterspannung:** Das WIZnet-Ethernet-Modul wird nur sporadisch erkannt oder 5V-Relais schalten nicht zuverlässig.


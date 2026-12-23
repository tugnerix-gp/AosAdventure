# Kermit-Mega

[Zurück](../README.md)

Wetterstation für den Innenbereich. Es werden Temperatur, Luftdruck, Luftfeuchte und Licht erfasst und auf SD Karte gespeichert. Die Messwerte können mittels Webbrowser angesehen werden.

---

## 📊 Speicher- und Hardwaredaten (Build-Status)

* **Mikrocontroller:** ATmega2560 (Arduino Mega)
* **Programmspeicher (Flash):** `134754` von `253952` Bytes genutzt (**53%**)
* **Dynamischer Speicher (RAM):** `3929` von `8192` Bytes genutzt (**47%**, verbleibend: 4263 Bytes)

---

## 📦 Verwendete Bibliotheken & Abhängigkeiten

### **MaikOS-Komponenten (Custom, werden mit Installskript installiert)**
* `MaikOS-SD` (v0.1)
* `MaikOS` (v0.1)
* `MaikOS-NET` (v0.1)
* `MaikBS-AVR` (v0.1)
* `MaikAP-Kermit-Sensor` (v0.1)
* `MaikAP-Kermit` (v0.1)
* `MaikOS-CLI` (v0.1)

### **Externe Bibliotheken (müssen im `libraries` Ordner installiert sein)**
* **SdFat** (v2.3.0)
* **PubSubClient** (v2.8) - MQTT-Kommunikation
* **ArduinoJson** (v6.21.6) - JSON-Verarbeitung
* **Bounce2** (v2.71) - Entprellung von Tastern/Buttons
* **Grove Temperature And Humidity Sensor** (v2.0.2)
* **Adafruit BMP085 Library** (v1.2.4) - Luftdruck- und Temperatursensor
* **Adafruit BusIO** (v1.17.4)
* **Ethernet** (v2.0.2)
* **Timezone** (v1.3.2)
* **Time** (v1.6.1)

### **Arduino Core-Bibliotheken**
* `SPI` (v1.0)
* `Wire` (v1.0) - I2C-Kommunikation
* `EEPROM` (v2.0)

---

## ⚠️ Bekannte Warnungen (Hinweis)
Beim Kompilieren wurde mehrfach die Bibliothek `Ethernet.h` gefunden:
* **Verwendet:** `/home/maik/Arduino/libraries/Ethernet`
* *Nicht verwendet:* `.arduino15/libraries/Ethernet` und `EthernetENC`

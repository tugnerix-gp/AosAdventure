# Lalinea

[Zurück](../README.md)

Dieses Repository fasst die Sketches und Bibliotheken für drei verschiedene Hardware-Versionen des Linienfolger-Roboters **Lalinea** zusammen.

---

## 1. Version: Makeblock mit WLAN, SD-Karte und QTR-Liniensensor 
Diese erweiterte Version teilt die Aufgaben auf zwei Mikrocontroller auf und benötigt die Sketche [Lalinea-A-ESP](Lalinea-A-ESP/README.md) und [Lalinea-A-Mega](Lalinea-A-Mega/README.md) sowie die Bibliothek **MaikAP-Lalinea**.

* **Hardware & Aufbau:**
  * **Controller:** Statt eines Arduino Uno kommt ein **Arduino Mega 2560** zum Einsatz.
  * **Motortreiber:** Verwendet wird das klassische *Makeblock Me-Base Shield v2.0* (aus den ersten Makeblock-Roboter-Sets), das sich direkt auf den Arduino Mega stecken lässt.
  * **Sensoren:** Als Liniensensor dient ein **Pololu QTR-Sensor**, der bei Bedarf aber auch durch einen standardmäßigen *Makeblock Line Sensor* ersetzt werden kann.
* **Architektur & Kommunikation:**
  * **Lalinea-A-ESP (ESP8266):** Zuständig für WLAN-Kommunikation, Webserver/MQTT und den Zugriff auf die SD-Karte.
  * **Lalinea-A-Mega (Arduino Mega):** Übernimmt die Echtzeit-Motorsteuerung und das Auslesen der Sensoren.
  * **HCOM-Protokoll:** Da auf dem ESP8266 nur *SoftwareSerial* genutzt wird (was lediglich **Half-Duplex**-Kommunikation erlaubt, also nur eine Richtung zur gleichen Zeit), kommunizieren beide Controller über das eigene Master-Slave-Protokoll **HCOM**. Der **ESP8266 fungiert als Master** und fordert beim Mega2560 Daten an oder erteilt Befehle. Der **Mega2560 (Slave)** antwortet ausschließlich auf diese Anfragen und sendet niemals unaufgefordert Daten.

---

## 2. Version: Makeblock Standard 
Die klassische Basis-Version des Linienverfolgers ohne WLAN-Erweiterung.

* **Sketch:** [Lalinea-Uno](Lalinea-Uno/README.md)
* **Hardware:** Arduino Uno in Kombination mit dem *Makeblock Me-Base Shield v2.0* und den zugehörigen Makeblock-Sensoren.

---

## 3. Version: Osoyoo 
Eine kostengünstigere Variante ("Low-Cost") mit einfacherer Mechanik und schwächeren Motoren.

* **Sketch:** [LalineaLC-Uno](LalineaLC-Uno/README.md)
* **Hardware & Aufbau:**
  * **Controller & Treiber:** Ein Arduino Uno mit einem speziellen Osoyoo-Shield (inklusive integriertem **ESP12S**-Modul) sowie einer separaten kleinen Platine mit einer **L298N Doppel-H-Brücke** als Motortreiber.



## Gemeinsamkeiten

Bei allen 3 Varianten gibt es immer 2 Antriebsräder und eine Rolle. Einen Ultra Schall Entfernungsmesser, einen IR Empfänger mit Fernsteuerung, einen RC-Servo um den Entfernungsmesser um 120 Grad drehen zu können sowie einen Line Sensor, einen Motor Treiber und ein Akku oder Batterie Fach. 
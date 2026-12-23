# Kermit

[Zurück](../README.md)

Ein Sketch für eine Wetterstation.
Es werden Messwerte von Temperatur, Luftdruck, Luftfeuchtigkeit mittels BMP085 und DHT12 erfasst.
Für den Außenbereich gibt es noch einen Windsensor der 0-10V liefert.
Lichtwerte werden über einen Lichtempfindlichen Widerstand erfasst. Luftfeuchtigkeit und Kondeswasser im Sensor verfälscht aber den Widerstand massiv. Einen funktionierenden Regensensor habe ich noch nicht. Was hier so angeboten wird korridiert innehalb kürzester Zeit und ist unbrauchbar.  

Es wurden vorerst 2 Varianten realisiert:

## 1.Variante für Innenbereich mit Arduino Mega2560, Wiznet W5000 Modul und SD Karten Modul

* Sketch [Kermit-Mega](Kermit-Mega/README.md)

## 2.Variante mit ESP8266, SD Karten Modul und Arduino UNO als Sensorboard

* Sketch [Kermit-A-ESP](Kermit-A-ESP/README.md)
* Sketch [Kermit-A-Uno](Kermit-A-Uno/README.md)
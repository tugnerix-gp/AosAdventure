/**
 * NTP Server liefert Zeit im Sekunden seit 1900 in UTC
 * NTP Client zieht davon 70 Jahre ab und liefert Unix Zeit (Sekunden seit 1970)
 * (Sekunden seit 1970)
 * TimeLib.h setTime() benoetigt UNIX Zeit!
 * Die Zeit wird auch in UTC gesetzt!
 * now() gibt UNIX time in UTC zurueck!
 * Arduino avr newlib <time.h> localtime()
 * berechnet Datum und Zeit Parameter von einem Zeitstempel mit
 * Y2K Zeit, also Sekunden seit 2000.
 * daher müssen wir 30 Jahre von der UNIX Zeit abziehen.
 * Und fuer local time muss die Zeitzone und Sommerzeit (DST) beruecksichtigt werden.
 * --------
 * Die time(NULL) und set_system_time() Funktionen von <time.h>
 * koennen nicht verwendet werden da sie die aktuellen millis() nich beruecksichtigen!
 * Deshalb ist TimeLib.h notwendig! (Time Library in Arduino)
 * TimeLib.h kann aber gegen eine RTC ausgetauscht werden!
 * --------
 * Die NTP Client Library NTP die auch selbst die Zeit und Zeitzonen mit DST verwaltet,
 * hat einen Fehler und zeigt beim AVR wenige Tage vor der Umstellung auf die Sommerzeit
 * bereits die Sommerzeit an, bei den ESP8266 Boards zeigt sie die richtige Zeit an.
 * Sie wurde daher gegen NTPCLient, Time (TimeLib.h) und Timezone ersetzt!
 * Dadurch ist es auch einfacher die TimeLib.h durch eine RTC zu ersetzen!
 * --------
 * Auf die Elemente von struct tm kann direkt zugegriffen werden,
 * dabei ist aber zu bruecksichtigen:
 * tm_year = year since 1900, tm_mon 0-11.
 * Werden die einzelnen Elemente benötigt verwenden wir nicht TimeLib.h
 * oder RTCLib.h, da deren Funktionen UTC liefern und die Timezone und DST 
 * nicht berücksichtigen.
 * Wir verwenden struct tm und stellen Funktionen zum Extrahieren der Elemente
 * zur Verfuegung.  
 */

/**
 * Wird ie TimeLib.h durch RTCLib ersetzt:
 * Die RTCLib verwendet Y2K, zieht aber selber 30 Jahre bei setzen der Zeit ab
 * Bei der Funktion now() muessen die 30 Jahre nicht mehr abgezogen werden
 * Wir setzen die RTC auch auf UTC time!
 */

#if (defined AVR) || (defined ARDUINO_ARCH_RENESAS)

#include "M_RTC.h"

M_RTC::M_RTC()
    :
    tz(dstRule, stdRule)
{
}

struct tm M_RTC::getDateTime(uint32_t time)
{
    const time_t t = time;
    struct tm *tp = localtime(&t);
    return *tp;
}

struct tm M_RTC::getDateTime()
{
    return getDateTime(tz.toLocal(get_time()));
}

struct tm M_RTC::getDateTimeUTC()
{
    return getDateTime(get_time());
}

int16_t M_RTC::year(struct tm *date_time)
{
    return date_time->tm_year + 1900;
}

int8_t M_RTC::month(struct tm *date_time)
{
    return date_time->tm_mon + 1;
}

int8_t M_RTC::day(struct tm *date_time)
{
    return date_time->tm_mday;
}

int8_t M_RTC::hour(struct tm *date_time)
{
    return date_time->tm_hour;
}

int8_t M_RTC::minute(struct tm *date_time)
{
    return date_time->tm_min;
}

int8_t M_RTC::second(struct tm *date_time)
{
    return date_time->tm_sec;
}

#endif

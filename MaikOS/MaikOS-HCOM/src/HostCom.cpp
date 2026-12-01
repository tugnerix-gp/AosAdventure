// Software Serial On ESP8266:
// At 80MHz runs up 57600bps, and at 160MHz CPU frequency up to 115200bps with only negligible errors.

// SWAP Serial funktioniert nicht weil GPIO15, D8, TX UART2 nicht verwendet werden kann,
// da der  PIN als Eingang beschaltet sein muss, Pulldown Widerstand,
// Pin muss beim Startup auf LOW gezogen werden da sonst der Software Upload nicht mehr funktioniert.

// Die USB Serial RX TX kann für die Host Kommunikation (Kommunikation ESP <-> Arduino)
// nicht verwendet werden, da der RX Pin als Output vom USB Chip beschaltet ist.

// Über SPI kann nur ein Slave betrieben werden da es sonst zu Problemen
// mit den Signalen MISO, MOSI, CLK kommt, Tristate ?
// Eine SPI Slave Library gibt es nur für den ESP, es gibt keine für den Arduino Mega!
// Für SPI Hostkommunikation muss Master Arduino <-> Slave ESP verwendet werden,
// eine SD Karte kann dann nicht am ESP und auch nicht am Arduino betrieben werden.
// Aus diesem Grund wird die SPI Hostkommunikation auch nicht verwendet!
// Das muss aber noch ausprobiert werden!

// Daher wird für die Host Kommunikation (ESP<->Arduino) die Software Serielle
// auf D1 und D2 verwendet. Durch Ethernet Interrups kommt es leider zu Übertragungsfehler
// vor allem beim Empfang von Daten am ESP.
// Mit diesen Fehlern muss irgendwie umgegangen werden.
// Als Baudrate ist 57600bps zu verwenden um Übertragunsfeler geringer zu halten.
// Übertragungsfehler werden durch lange Ethernet Interrups verursacht.
// Vorteil: SPI - SD Card kann am ESP verwendet werden, USB Debug funktioniert problemlos!
// USB Software Upload funktioniert ohne Probleme!

// Eine weiterte Möglichkeit wäre die Verwendung des ESP 01 Moduls,
// Das über Uart RX TX und FTDI Chip programmiert wird, dieser wird nach der Programmierung
// entfernt und die Hardware Serielle steht für die Host Kommunikation zur Verfügung.
// Nachteil, für die Programmierung ist ein FTDI Chip nötig, DEBUG Uart Messages sind nicht möglich,
// Für den ESP 01 sind 3V Versorgung notwendig, SD Karte kann am ESP 01 nicht verwendet werden.
// Vorteil: Hardware Serielle für Host Kommunikation (ohne Übertragungsfehler)
// SD Karte am Arduino möglich.

//#define DEBUG

#include <Arduino.h>
#include <DebugPrint.h>
#include "HostCom.h"
#include "HcomHandler.h"

#define TASK_INTERVAL_HCOM (20L)   // 20ms

HostCom::HostCom(Stream *serial,  HcomHandler *handler)
    :Task(TASK_INTERVAL_HCOM)
{
    this->serial = serial;
    this->handler = handler;
    status_TX = HCOM_OFF;
    status_RX = HCOM_OFF;
    sequenz_TX = 0;
    sequenz_RX = 0;
    reset_TX();
    index_RX = 0;
}

void HostCom::reset_TX()
{
    timeout_TX = 0;
    retries_TX = 0;
    len_TX = 0;
}

void HostCom::setup()
{
    while (serial->available()){
        serial->read();
    }
}

void HostCom::run()
{
        while (receive()){
            if (!check_checksum()){
                DEBUGP_LN("HC->E:CHECKSUM");
                while (serial->available()){
                    serial->read();
                }
                continue;
            }
            uint8_t sequenz = buf_RX[0];
            uint8_t msg = buf_RX[1];
            DEBUGP("HC->");
            DEBUGP_VAR(sequenz);
            DEBUGP(":");
            DEBUGP_VAR(msg);

            switch (status_RX){
            case HCOM_OFF:
            {
                switch (msg){
                case HCOM_SYN:
                {
                    DEBUGP("SYN");
                    index_RX = 0;
                    sequenz_RX = 0;
                    send(sequenz, HCOM_SYN_ACK);
                    status_RX = HCOM_READY;
                    DEBUGP("<-SYN_ACK<RX READY>");
                    break;
                }
                default:
                {
                    DEBUGP("($)<-FIN");
                    send(sequenz, HCOM_FIN);
                    break;
                }
                } // switch (msg)
                break;
            }
            case HCOM_READY:
            {
                switch (msg){
                case HCOM_FIN:
                {
                    DEBUGP("FIN<TX OFF>");
                    status_TX = HCOM_OFF;
                    break;
                }
                case HCOM_SYN:
                {
                    DEBUGP("SYN");
                    index_RX = 0;
                    sequenz_RX = 0;
                    send(sequenz, HCOM_SYN_ACK);
                    DEBUGP("<-SYN_ACK");
                    break;
                }
                case HCOM_SYN_ACK:
                {
                    DEBUGP("SYN_ACK");
                    if (status_TX == HCOM_CONNECT){
                        if (sequenz == 0){
                            reset_TX();
                            status_TX = HCOM_START;
                            DEBUGP("<TX START>");
                        } else {
                            DEBUGP("(§)");
                        }
                    } else {
                        DEBUGP("($)");
                    }
                    break;
                }
                case HCOM_ACK:
                {
                    DEBUGP("ACK");
                    if (status_TX == HCOM_BUSY){
                        if (sequenz == sequenz_TX){
                            reset_TX();
                            status_TX = HCOM_READY;
                            DEBUGP("<TX READY>");
                        } else {
                            DEBUGP("(§)");
                        }
                    } else {
                        DEBUGP("($)");
                    }
                    break;
                }
                case HCOM_DATA:
                case HCOM_COM:
                {
                    DEBUGP("DATA/COM");
                    if(sequenz != sequenz_RX){
                        sequenz_RX = sequenz;
                        send(sequenz_RX, HCOM_ACK);
                        DEBUGP("<-ACK");
                        if (msg == HCOM_DATA){
                            uint8_t type = buf_RX[2];
                            uint8_t len = buf_RX[3] & 0x3F;
                            uint8_t *data = &buf_RX[4];
                            handler->handle_data(type, data, len);
                        } else {
                            uint8_t com = buf_RX[2];
                            handler->handle_com(com);
                        }
                    } else {
                        // double
                        DEBUGP("(%)");
                        send(sequenz, HCOM_ACK);
                    }
                    break;
                }
                default:
                {
                    DEBUGP("($)<RX OFF>");
                    status_RX = HCOM_OFF;
                    break;
                }
                } // switch (msg)
                break;
            }
            default:
            {
                DEBUGP("(#)<RX OFF>");
                status_RX = HCOM_OFF;
                break;
            }
            } // switch (status_RX)
            
            DEBUGP_LN("");
        } // receive



        switch (status_TX){
        case HCOM_OFF:
        {
            sequenz_TX = 0;
            reset_TX();
            send(sequenz_TX, HCOM_SYN);
            status_TX = HCOM_CONNECT;    
            DEBUGP_LN("HC<-SYN:<TX CONNECT>");
            break;
        }
        case HCOM_CONNECT:
        {
            if (timeout_TX++ >= 20){
                DEBUGP_LN("HC(t)<TX OFF>");
                status_TX = HCOM_OFF;
            }
            break;
        }
        case HCOM_BUSY:
        {
            if (timeout_TX++ >= 20){
                if (retries_TX++ >= 5){
                    DEBUGP_LN("HC(max)<TX OFF>");
                    status_TX = HCOM_OFF;
                } else {
                    DEBUGP_LN("HC(r)");
                    timeout_TX = 0;
                    send();
                }
            }
            break;
        }
        case HCOM_START:
        {
            status_TX = HCOM_READY;
            handler->start();
            break;
        }
        case HCOM_READY:
        default:
        {
            break;
        }
        }  // switch
}



uint8_t HostCom::calc_checksum(uint8_t *buf, int len)
{
    uint8_t checksum = 0;
    for (int i = 0; i < len; ++i){
        checksum += buf[i];
    }
    return checksum;
}

void HostCom::send()
{
    serial->write(buf_TX, len_TX);
}

void HostCom::send(uint8_t seq, uint8_t msg)
{
    int i = 0;
    buf_TX[i++] = seq;
    buf_TX[i++] = msg;
    buf_TX[i++] = calc_checksum(buf_TX, 2);
    len_TX = 0;
    serial->write(buf_TX, i);
}

void HostCom::send(uint8_t com)
{
    int i = 0;
    buf_TX[i++] = ++sequenz_TX;
    buf_TX[i++] = HCOM_COM;
    buf_TX[i++] = com;
    buf_TX[i++] = calc_checksum(buf_TX, 3);
    len_TX = i;
    serial->write(buf_TX, len_TX);
}

void HostCom::send(uint8_t type, uint8_t *data, uint8_t len)
{
    uint8_t l = len & 0x3F;
    int i = 0;
    buf_TX[i++] = ++sequenz_TX;
    buf_TX[i++] = HCOM_DATA;
    buf_TX[i++] = type;
    buf_TX[i++] = l;
    for (int j = 0; j < l; ++j){
        buf_TX[i++] = data[j];
    }
    buf_TX[i++] = calc_checksum(buf_TX, 4 + l);
    len_TX = i;
    serial->write(buf_TX, len_TX);
}



bool HostCom::receive()
{
    int rx_cnt = serial->available();

    if (index_RX == 0){
        if (rx_cnt >= 3){
            buf_RX[index_RX++] = serial->read(); // sequenz
            buf_RX[index_RX++] = serial->read(); // msg
            buf_RX[index_RX++] = serial->read(); // checksum || command || type
            rx_cnt -= 3;
        }
    }

    if (index_RX == 3){
        if (buf_RX[1] == HCOM_COM){ // anstatt Datenlaenge haben wir ein Kommando
            if (rx_cnt > 0){
                // read checksum and return
                buf_RX[index_RX++] = serial->read();
                index_RX = 0;
                return true;
            }
        } else if (buf_RX[1] == HCOM_DATA){
            if (rx_cnt > 0){
                // read length
                buf_RX[index_RX++] = serial->read();
                rx_cnt--;
            }
        } else {
            index_RX = 0;
            return true;
        }
    }

    if (index_RX >= 4){
        //if (buf_RX[1] == HCOM_DATA){
            // read data und checksum
        int len = (buf_RX[3] & 0x3F) + 4 + 1; // Datenlaenge + Header + Checksum
        for (int i = 0; i < rx_cnt; ++i){
            buf_RX[index_RX++] = serial->read();
            if (index_RX >= len){
                index_RX = 0;
                return true;
            }
        }
        //}
    }

    // noch zu wenig Daten empfangen!
    return false;
}

bool HostCom::check_checksum()
{
    uint8_t csum;
    if (buf_RX[1] == HCOM_COM)
    {
        // COM Msg besteht aus 4 Bytes inclusive Checksum, keine Datenlänge
        csum = calc_checksum(buf_RX, 3); //Header
        if (csum == buf_RX[3]) {
            return true;
        }
    }
    else if (buf_RX[1] == HCOM_DATA)
    {
        csum = calc_checksum(buf_RX, (buf_RX[3] & 0x3F) + 4); //Datenlaenge + Header
        if (csum == buf_RX[ (buf_RX[3] & 0x3F) + 4]) {
            return true;
        }
    }
    else
    {
        csum = calc_checksum(buf_RX, 2); //Alle anderen Msg bestehen nur aus 3 Bytes incl. Checksumme
        if (csum == buf_RX[2]) {
            return true;
        }
    }
    return false;
}


bool HostCom::send_com(uint8_t com)
{
    if (status_TX != HCOM_READY) return false;
    status_TX = HCOM_BUSY;
    reset_TX();
    send(com);
    return true;
}

bool HostCom::send_data(uint8_t type, uint8_t *data, uint8_t len)
{
    if (status_TX != HCOM_READY) return false;
    if (len > 63) {
        LOGP("E Hcom: illegal len = ");
        LOGP_VAR_LN(len);
    }
    status_TX = HCOM_BUSY;
    reset_TX();
    send(type, data, len);
    return true;
}

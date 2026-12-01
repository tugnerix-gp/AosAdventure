
#include <DebugPrint.h>
#include <WiFi.h>
#include "WifiInfoRP2040.h"

WifiInfo wifiinfo;

static const char *macToString(uint8_t mac[6]) {
  static char s[20];
  sprintf(s, "%02X:%02X:%02X:%02X:%02X:%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  return s;
}

static const char *encToString(uint8_t enc) {
  switch (enc) {
    case ENC_TYPE_NONE: return "NONE";
    case ENC_TYPE_TKIP: return "WPA";
    case ENC_TYPE_CCMP: return "WPA2";
    case ENC_TYPE_AUTO: return "AUTO";
  }
  return "UNKN";
}


WifiInfo::WifiInfo()
{
    wifiinfohandler = this;
}

void WifiInfo::scan_init()
{
  // Set WiFi to station mode
  WiFi.mode(WIFI_STA);

  // Disconnect from an AP if it was previously connected
  WiFi.disconnect();
  delay(100);
}

void WifiInfo::scan(Print &ps)
{
    int n;

    ps.PRINT("Starting WiFi scan...");

    n = WiFi.scanNetworks();

    if (n <= 0) {
        ps.PRINT_LN("No networks found.");
    } else {
        ps.PRINT_VAR(n);
        ps.PRINT_LN(" networks found.");
        ps.PRINTF(PSTR("%32s %5s %17s %2s %4s\n"), "SSID", "ENC", "BSSID        ", "CH", "RSSI");
        for (int i = 0; i < n; ++i) {
            uint8_t bssid[6];
            WiFi.BSSID(i,  bssid);
            ps.PRINTF(PSTR("%32s %5s %17s %2d %4d\n"),
                      WiFi.SSID(i),
                      encToString(WiFi.encryptionType(i)),
                      macToString(bssid),
                      WiFi.channel(i),
                      WiFi.RSSI(i));
        }
    }
}

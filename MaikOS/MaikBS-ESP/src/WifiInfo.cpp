
#include <DebugPrint.h>
#include <ESP8266WiFi.h>
#include "WifiInfoESP.h"


WifiInfo wifiinfo;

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
  String ssid;
  int32_t rssi;
  uint8_t encryptionType;
  uint8_t *bssid;
  int32_t channel;
  bool hidden;
  int scanResult;

  ps.PRINT("Starting WiFi scan...");

  scanResult = WiFi.scanNetworks(/*async=*/false, /*hidden=*/true);

  if (scanResult == 0) {
      ps.PRINT_LN("No networks found.");
  } else if (scanResult > 0) {
      ps.PRINT_VAR(scanResult);
      ps.PRINT_LN(" networks found.");

    // Print unsorted scan results
    for (int8_t i = 0; i < scanResult; i++) {
      WiFi.getNetworkInfo(i, ssid, encryptionType, rssi, bssid, channel, hidden);

      // get extra info
      const bss_info *bssInfo = WiFi.getScanInfoByIndex(i);
      String phyMode;
      const char *wps = "";
      if (bssInfo) {
        phyMode.reserve(12);
        phyMode = F("802.11");
        String slash;
        if (bssInfo->phy_11b) {
          phyMode += 'b';
          slash = '/';
        }
        if (bssInfo->phy_11g) {
          phyMode += slash + 'g';
          slash = '/';
        }
        if (bssInfo->phy_11n) {
          phyMode += slash + 'n';
        }
        if (bssInfo->wps) {
          wps = PSTR("WPS");
        }
      }
      ps.PRINTF(PSTR("  %02d: [CH %02d] [%02X:%02X:%02X:%02X:%02X:%02X] %ddBm %c %c %-11s %3S %s\n"),
                    i, channel, bssid[0], bssid[1], bssid[2], bssid[3], bssid[4], bssid[5],
                    rssi, (encryptionType == ENC_TYPE_NONE) ? ' ' : '*',
                    hidden ? 'H' : 'V',
                    phyMode.c_str(), wps, ssid.c_str());
      yield();
    }
  } else {
      ps.PRINT("WiFi scan error: ");
      ps.PRINT_VAR_LN(scanResult);
  }
}

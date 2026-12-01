
#include <MOS_Boards.h>

#ifdef USE_WIFI

#include <DebugPrint.h>
#include "WifiInfoR4.h"
#include <WiFi.h>

WifiInfo wifiinfo;

WifiInfo::WifiInfo()
{
    wifiinfohandler = this;
}

void WifiInfo::scan(Print &ps)
{
  // scan for existing networks:
  ps.PRINT_LN("Scanning available networks...");
  listNetworks(ps);

  // print your MAC address:
  byte mac[6];
  WiFi.macAddress(mac);
  ps.PRINT("MAC: ");
  printMacAddress(ps, mac);
}

void WifiInfo::listNetworks(Print &ps)
{
  // scan for nearby networks:
  ps.PRINT_LN("** Scan Networks **");
  int numSsid = WiFi.scanNetworks();
  if (numSsid == -1)
  {
    ps.PRINT_LN("Couldn't get a WiFi connection");
    while (true);
  }

  // print the list of networks seen:
  ps.PRINT("number of available networks: ");
  ps.PRINT_VAR_LN(numSsid);

  // print the network number and name for each network found:
  for (int thisNet = 0; thisNet < numSsid; thisNet++) {
    ps.PRINT_VAR(thisNet + 1);
    ps.PRINT(") ");
    ps.PRINT("Signal: ");
    ps.PRINT_VAR(WiFi.RSSI(thisNet));
    ps.PRINT(" dBm");
    ps.PRINT("\tChannel: ");
    ps.PRINT_VAR(WiFi.channel(thisNet));
    byte bssid[6];
    ps.PRINT("\t\tBSSID: ");
    printMacAddress(ps, WiFi.BSSID(thisNet, bssid));
    ps.PRINT("\tEncryption: ");
    printEncryptionType(ps, WiFi.encryptionType(thisNet));
    ps.PRINT("\t\tSSID: ");
    ps.PRINT_VAR_LN(WiFi.SSID(thisNet));
    ps.flush();
  }
  ps.PRINT_LN("");
}

void WifiInfo::printEncryptionType(Print &ps, int thisType) {
  // read the encryption type and print out the name:
  switch (thisType) {
    case ENC_TYPE_WEP:
      ps.PRINT("WEP");
      break;
    case ENC_TYPE_WPA:
      ps.PRINT("WPA");
      break;
    case ENC_TYPE_WPA2:
      ps.PRINT("WPA2");
      break;
    case ENC_TYPE_WPA3:
      ps.PRINT("WPA3");
      break;  
    case ENC_TYPE_NONE:
      ps.PRINT("None");
      break;
    case ENC_TYPE_AUTO:
      ps.PRINT("Auto");
      break;
    case ENC_TYPE_UNKNOWN:
    default:
      ps.PRINT("Unknown");
      break;
  }
}

void WifiInfo::printMacAddress(Print &ps, byte mac[]) {
  for (int i = 0; i < 6; i++) {
    if (i > 0) {
      ps.PRINT(":");
    }
    if (mac[i] < 16) {
      ps.PRINT("0");
    }
    ps.PRINT_FMT(mac[i], HEX);
  }
  ps.PRINT_LN("");
}

#endif // USE_WIFI

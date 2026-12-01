
#include <DebugPrint.h>
#include <WiFi.h>
#include "WifiInfoESP32.h"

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
    ps.PRINT_LN("Scan start");

    // WiFi.scanNetworks will return the number of networks found.
    int n = WiFi.scanNetworks();

    ps.PRINT_LN("Scan done");

    if (n == 0) {
        ps.PRINT_LN("no networks found");
    } else {
        ps.PRINT_VAR(n);
        ps.PRINT_LN(" networks found");
        ps.PRINT_LN("Nr | SSID                             | RSSI | CH | Encryption");
        for (int i = 0; i < n; ++i) {
            // Print SSID and RSSI for each network found
            ps.PRINTF("%2d",i + 1);
            ps.PRINT(" | ");
            ps.PRINTF("%-32.32s", WiFi.SSID(i).c_str());
            ps.PRINT(" | ");
            ps.PRINTF("%4d", WiFi.RSSI(i));
            ps.PRINT(" | ");
            ps.PRINTF("%2d", WiFi.channel(i));
            ps.PRINT(" | ");
            switch (WiFi.encryptionType(i))
            {
            case WIFI_AUTH_OPEN:
                ps.PRINT("open");
                break;
            case WIFI_AUTH_WEP:
                ps.PRINT("WEP");
                break;
            case WIFI_AUTH_WPA_PSK:
                ps.PRINT("WPA");
                break;
            case WIFI_AUTH_WPA2_PSK:
                ps.PRINT("WPA2");
                break;
            case WIFI_AUTH_WPA_WPA2_PSK:
                ps.PRINT("WPA+WPA2");
                break;
            case WIFI_AUTH_WPA2_ENTERPRISE:
                ps.PRINT("WPA2-EAP");
                break;
            case WIFI_AUTH_WPA3_PSK:
                ps.PRINT("WPA3");
                break;
            case WIFI_AUTH_WPA2_WPA3_PSK:
                ps.PRINT("WPA2+WPA3");
                break;
            case WIFI_AUTH_WAPI_PSK:
                ps.PRINT("WAPI");
                break;
            default:
                ps.PRINT("unknown");
            }
            ps.PRINT_LN("");
            delay(10);
        }
    }
 
    // Delete the scan result to free memory for code below.
    WiFi.scanDelete();
}

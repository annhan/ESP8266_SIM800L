#include "Savedata.h"
//*******************
// Hafm tach IP.Gateway
//*******************
void parseBytes(const char* str, char sep, byte* bytes, int maxBytes, int base) {
    for (i = 0; i < maxBytes; i++) {
        bytes[i] = strtoul(str, NULL, base);  // Convert byte
        str = strchr(str, sep);               // Find next separator
        if (str == NULL || *str == '\0') {
            break;                            // No more separators, exit
        }
        str++;                                // Point to next character after separator
    }
}
void parseBytes1(const char* str, char sep, int address, int maxBytes, int base) {
  for (int i = 0; i < maxBytes; i++) {
    if (address == 1) ip10[i] = strtoul(str, NULL, base);  // Convert byte
    else if (address == 2) gateway10[i] = strtoul(str, NULL, base);  // Convert byte
    else if (address == 3) subnet10[i] = strtoul(str, NULL, base);  // Convert byte
   // Serial.println(bytes[i]);
    str = strchr(str, sep);               // Find next separator
    if (str == NULL || *str == '\0') {
      break;                            // No more separators, exit
    }
    str++;                                // Point to next character after separator
  }
}
void connect_wifi(){
  
 // boolean kq=scanWiFireturn();
//  if (kq){
   //  WiFi.begin("mHomeRD", "123789456");
          WiFi.begin(WiFiConf.sta_ssid, WiFiConf.sta_pwd);
          parseBytes1(WiFiConf.sta_ip, '.', 1, 4, 10);
          parseBytes1(WiFiConf.sta_gateway, '.', 2, 4, 10);
          parseBytes1(WiFiConf.sta_subnet, '.', 3, 4, 10);
          WiFi.config(ip10,gateway10,subnet10,DNS);
        //  DEBUG_PRINTLN(WiFiConf.sta_ip);
       //   DEBUG_PRINTLN(WiFiConf.sta_ssid);
 //}

}
boolean scanWiFireturn(void) {
  int founds = WiFi.scanNetworks();
  char ten_wifi[32];
  for (int i = 0; i < founds; ++i)
  {  
    WiFi.SSID(i).toCharArray(ten_wifi, sizeof(ten_wifi));
   if (strstr(ten_wifi,WiFiConf.sta_ssid) != NULL){return true;}   
  }
  return false;
}

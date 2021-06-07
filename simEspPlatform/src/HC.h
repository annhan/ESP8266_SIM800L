#ifndef __HC2_H
#define __HC2_H
#include <Arduino.h>
#include <ArduinoJson.h>

void getvariable_tosendSMS() ;
bool processJson(char* message);
void getHC() ;
void SetVariHC2Save(String vari,String giatri) ;
void SetVariHC(String vari,String giatri);
void parseBytes1(const char* str, char sep, int address, int maxBytes, int base);
void parseBytes(const char* str, char sep, byte* bytes, int maxBytes, int base);
void scanWiFi(void);
unsigned char b64_lookup(char c);
void resetModuleId(void);
void setDefaultModuleId(char* dst) ;
void saveWiFiConf(void);
bool loadWiFiConf();
void printWiFiConf(void) ;

#endif
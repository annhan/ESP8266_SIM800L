#ifndef __SaveData_H
#define __SaveData_H
#include <Arduino.h>

void connect_wifi();
boolean scanWiFireturn(void) ;
long tacksotustring(String kitu);
void parseBytes1(const char* str, char sep, int address, int maxBytes, int base);
void parseBytes(const char* str, char sep, byte* bytes, int maxBytes, int base);
#endif
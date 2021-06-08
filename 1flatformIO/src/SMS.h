#ifndef __SIM_H
#define __SIM_H
#include <Arduino.h>
#include "sTructdata.h"
#define USING_SIM true
int answer;
const int buffer_size = 200;
char aux_string[160];
char buffer[buffer_size+1];          // Data from UART
char response[buffer_size+1];
  byte xbuff=0;
  char uart_tam='\0';
  char phone_number[13];
  unsigned long previous=0;
  byte x=0;
extern WiFiConfStruct WiFiConf;
extern sdt_sendnew sdtnew;
byte statusnaptk=0;
boolean da_kttk=false;
boolean status_sec = false ;
byte guitinnhan=0; 
byte dtmf_sim=10;
 String noidungkiemtratk;
 long sotien;
void receive_uart();
void init_SIM900A();
//******************************************************************************************************
/*void erase_buffer() { 
  memset(buffer, '\0', buffer_size);      // Initialize the string
  memset(response, '\0', buffer_size);
  memset(aux_string, '\0', 150); 
  xbuff=0;
  uart_tam='\0';
 // c1='\0';
  return;
}*/
//******************************************************************************************************
int sendAT(char* ATcommand, char* expected_answer, unsigned int timeout) ;
int sendATSMS(char* ATcommand, char* expected_answer, unsigned int timeout);
void delay_nhan(unsigned int timeout);
//******************************************************************************************************
void power_on();

boolean send_end();
     //////////////////////////////////////////////
     /////////Hàm gửi tin nhắn  //////////////////
     ////////////////////////////////////////////
void send_SMS(String noidungsms,byte khancap) ;
void send_SMS1(String noidungsms) ;
boolean end_cuocgoi();
void goidt(byte khancap);
void goidt_new();
void kttk(String nd);
//////////////////////////////////////////////
/////////Hàm KTTK  //////////////////////////
////////////////////////////////////////////
void kttkcusd();
long tacksotustring(String kitu);
#endif
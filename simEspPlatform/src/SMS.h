#ifndef __SMS_H
#define __SMS_H
#include <Arduino.h>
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
void send_SMS(String noidungsms,byte khancap) ;
void send_SMS1(String noidungsms) ;
boolean end_cuocgoi();
void goidt(byte khancap);
void goidt_new();
void kttk(String nd);
void kttkcusd();
#endif
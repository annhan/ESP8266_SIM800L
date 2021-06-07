#ifndef __SIM_H
#define __SIM_H
#include <Arduino.h>
#define buffer_size 200
#define SMS_NONE 0
#define SMS_USER 1
#define SMS_CUSD 2
#define SMS_CLIP 3
#define SMS_DTMF 4
#define SMS_Ready 5
#define SMS_Begin 6

#define sim_status_none 0
#define sim_status_getsms 1
#define sim_status_getcall 2
#define sim_status_getusdt 3
struct data_sim{
    unsigned long timeout;
    unsigned long time_begin_get_data;
    uint8_t sim_status=SMS_NONE;
    boolean finish_get_data=false;
    boolean getSMSChar= false;
};
struct sim_data_return{
    uint8_t status;
    char noidung[buffer_size+1];
    char sdt[13];
};
class sim
{
public:
    sim(void);
    ~sim(void);
    int xbuff=0;
    char buffer[20];
    char response[buffer_size+1];
    int i_response = 0; 
    data_sim data_sim_t;
    sim_data_return sim_data_return_t;
    uint8_t wait_end_data(char uartchar,char *search_char);
    void clean_data_buffer();
    sim_data_return receive_uart();
    void init_simcard();
    void parseDataIn();
    int sendAT(char* ATcommand, char* expected_answer, unsigned int timeout) ;
    int sendATSMS(char* ATcommand, char* expected_answer, unsigned int timeout);
    void delay_nhan(unsigned int timeout);
    void power_on();
    boolean send_end();
    void send_SMS(String noidungsms,byte khancap) ;
    void send_SMS1(String noidungsms) ;
    boolean end_cuocgoi();
    void goidt(byte khancap);
    void goidt_new();
    void kttk(String nd);
    void kttkcusd();
    long tacksotustring(String kitu);
private:
	Stream *_SIMSERIAL;
    void setStatus(uint8_t status, unsigned long timeout);
};
#endif
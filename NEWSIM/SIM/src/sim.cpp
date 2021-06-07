#include "sim.h"
void sim::clean_data_buffer(){
    xbuff=0;
    i_response = 0;
    memset(buffer, '\0', sizeof(buffer)); 
    memset(sim_data_return_t.noidung, '\0', sizeof(sim_data_return_t.noidung)); 
}
uint8_t sim::wait_end_data(char uartchar,char *search_char){
    uint8_t finish=0;
    sim_data_return_t.noidung[i_response] = uartchar;
    i_response++;
    if (strstr(sim_data_return_t.noidung, search_char) != NULL){data_sim_t.finish_get_data = 1;finish = 1; }                     
    if((millis() - data_sim_t.time_begin_get_data) < data_sim_t.timeout){
        finish = 2;
    }
    return finish;
}
void sim::setStatus(uint8_t status, unsigned long timeout){
        data_sim_t.timeout = timeout;
        data_sim_t.sim_status = status;
        data_sim_t.finish_get_data = 0;
        data_sim_t.time_begin_get_data = millis();
}
void sim::parseDataIn(){
    if (strstr(buffer, "CMT") != NULL) {
        setStatus(SMS_USER,5000);
        clean_data_buffer();
    }   
    else if(strstr(buffer, "CUSD") != NULL){   
        setStatus(SMS_CUSD,2000);
        clean_data_buffer();
    }
    else if(strstr(buffer, "CLIP") != NULL){        
        setStatus(SMS_CLIP,1000);
        clean_data_buffer();
      }
   else if(strstr(buffer, "DTMF:") != NULL){
        setStatus(SMS_DTMF,1000);
        clean_data_buffer();      
    }
   else if(strstr(buffer,"SMS Ready") != NULL){ 
        setStatus(SMS_Ready,1000);
        clean_data_buffer();
    }
   /* else if (uart_tam=='+'){
        data_sim_t.timeout = 1000;
        data_sim_t.sim_status = SMS_Begin; 
        clean_data_buffer();
    }     */
}
sim_data_return sim::receive_uart() { 
  sim_data_return_t.status = sim_status_none;
  if(Serial.available()>0) {
    
    char uart_tam= Serial.read();
    if (data_sim_t.sim_status == SMS_NONE){
        if (xbuff >= buffer_size) {
        xbuff=0;     
        }
        else{ 
        buffer[xbuff++]=uart_tam;
        }
        parseDataIn();
    }
    else if (data_sim_t.sim_status == SMS_USER){
        uint8_t status = wait_end_data(uart_tam,(char*)"\n");
        if(status ==1){
            if (data_sim_t.getSMSChar==false){
                //get sdt gui tin nhan
                char * strtokIndx; // this is used by strtok() as an index
                strtokIndx = strtok(sim_data_return_t.noidung, "\""); 
                strtokIndx = strtok(NULL, "\""); // step
                String SDT=strtokIndx;
                char phone_number[13];
                SDT.toCharArray(phone_number, 13);
                //strncpy(phone_number, phone_number + 3,10);
                strncpy(sim_data_return_t.sdt, phone_number, sizeof(phone_number));
                data_sim_t.getSMSChar=true;
                clean_data_buffer(); 
            }
            else {
                //get nd tin nhan
                sim_data_return_t.status = sim_status_getsms;
                data_sim_t.sim_status = SMS_NONE;   
                data_sim_t.getSMSChar=false;
            }
        }
        else if(status ==2) {
            data_sim_t.getSMSChar=false;
            data_sim_t.sim_status = SMS_NONE;
        }

    }
    else if (data_sim_t.sim_status == SMS_CUSD){
        uint8_t status = wait_end_data(uart_tam,(char*)"\n");
        if(status ==1){
          //strncpy(sim_data_return_t.noidung, response, sizeof(response));
          sim_data_return_t.status = sim_status_getusdt;
          data_sim_t.sim_status = SMS_NONE;
        }
        else if(status ==2){
            data_sim_t.sim_status = SMS_NONE;
        }
    }
    else if (data_sim_t.sim_status == SMS_CLIP){
        uint8_t status = wait_end_data(uart_tam,(char*)"\n");
        if(status ==1){
          char * strtokIndx; // this is used by strtok() as an index
          char phone_number[13];
          strtokIndx = strtok(sim_data_return_t.noidung, "\""); 
          strtokIndx = strtok(NULL, "\""); // step
          String SDT=strtokIndx;
          for(int i=0;i<13;i++){phone_number[i]=0x00;}
          SDT.toCharArray(phone_number, 13);
          strncpy(sim_data_return_t.sdt, phone_number, sizeof(phone_number));
          sim_data_return_t.status = sim_status_getcall;
          data_sim_t.sim_status = SMS_NONE;
        }
        else if(status ==2){
            data_sim_t.sim_status = SMS_NONE;
        }
    }
    else if (data_sim_t.sim_status == SMS_DTMF){
        uint8_t status = wait_end_data(uart_tam,(char*)"\n");
        if(status ==1){
           //strncpy(sim_data_return_t.noidung, response, sizeof(response));
           sim_data_return_t.status = sim_status_getsms;
           data_sim_t.sim_status = SMS_NONE;
        }
        else if(status ==2){
            data_sim_t.sim_status = SMS_NONE;
        }
    }
  }
  return sim_data_return_t;
}

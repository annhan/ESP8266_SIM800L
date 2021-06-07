#include "sim.h"
void sim::clean_data_buffer(){
    xbuff=0;
    i_response = 0;
    memset(buffer, '\0', buffer_size); 
    memset(response, '\0', buffer_size); 
}
uint8_t sim::wait_end_data(char uartchar,char *search_char){
    uint8_t finish=0;
    response[i_response] = uartchar;
    i_response++;
    if (strstr(response, search_char) != NULL){data_sim_t.finish_get_data = 1;finish = 1; }                     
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
void sim::receive_uart() { 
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
        uint8_t status = wait_end_data(uart_tam,"\n");
        if(status ==1){
            if (data_sim_t.getSMSChar==false){
                //get sdt gui tin nhan

            }
            else {
                //get nd tin nhan
                data_sim_t.getSMSChar=false;
                data_sim_t.sim_status = SMS_NONE;
            }
        }
        else if(status ==2) {
            data_sim_t.getSMSChar=false;
            data_sim_t.sim_status = SMS_NONE;
        }

    }
    else if (data_sim_t.sim_status == SMS_CUSD){
        uint8_t status = wait_end_data(uart_tam,"\n");
        if(status ==1){
            String nd_kttk_=response;
            nd_kttk_.trim();
            nd_kttk_.replace("\"", "");
            //noidungkiemtratk=nd_kttk_;
            //sotien=tacksotustring(noidungkiemtratk);
            //noidungkiemtratk = noidungkiemtratk + sotien;
            //SetVariHC("SIM_TK",String(sotien));
            //if (statusnaptk==1){send_SMS(nd_kttk_);}
        }
        else if(status ==2){
            data_sim_t.sim_status = SMS_NONE;
        }
    }
    else if (data_sim_t.sim_status == SMS_CLIP){
        uint8_t status = wait_end_data(uart_tam,"\n");
        if(status ==1){
            char * strtokIndx; // this is used by strtok() as an index
          strtokIndx = strtok(response, "\""); 
          strtokIndx = strtok(NULL, "\""); // step
          String SDT=strtokIndx;
          for(int i=0;i<13;i++){phone_number[i]=0x00;}
          SDT.toCharArray(phone_number, 13);
          if ((strstr(WiFiConf.sta_SDT1,phone_number) != NULL) or (strstr( WiFiConf.sta_SDT2,phone_number) != NULL) or (strstr( WiFiConf.sta_SDT3,phone_number) != NULL) or (strstr(WiFiConf.sta_SDT4,phone_number) != NULL)){           
            Serial.println(F("ATA"));
          }
          else {
            Serial.println(F("ATH"));
          }
        }
        else if(status ==2){
            data_sim_t.sim_status = SMS_NONE;
        }
    }
    else if (data_sim_t.sim_status == SMS_DTMF){
        uint8_t status = wait_end_data(uart_tam,"\n");
        if(status ==1){
            if (strstr(response,"1") != NULL) {
          dtmf_sim=1;
         }
         else if (strstr(response,"2") != NULL) {
          dtmf_sim=2;
         }
                  else if (strstr(response,"3") != NULL) {
                    dtmf_sim=3;
         }
                  else if (strstr(response,"4") != NULL) {
                    dtmf_sim=4;
         }
                  else if (strstr(response,"5") != NULL) {
                    dtmf_sim=5;
         }
                  else if (strstr(response,"6") != NULL) {
                    dtmf_sim=6;
         }
                  else if (strstr(response,"7") != NULL) {
                    dtmf_sim=7;
         }
                  else if (strstr(response,"8") != NULL) {
                    dtmf_sim=8;
         }
                  else if (strstr(response,"9") != NULL) {
                    dtmf_sim=9;
         }
                  else if (strstr(response,"0") != NULL) {
                    dtmf_sim=0;
         }
        }
        else if(status ==2){
            data_sim_t.sim_status = SMS_NONE;
        }
    }
}

#include "DBUS.h"

control con;

void DBUS_receivedata(uint8_t *data){
    con.ch0 = ((int16_t)data[0] | ((int16_t)data[1] << 8)) & 0x07FF; 
    con.ch1 = (((int16_t)data[1] >> 3) | ((int16_t)data[2] << 5)) & 0x07FF;
    con.ch2 = (((int16_t)data[2] >> 6) | ((int16_t)data[3] << 2) |((int16_t)data[4] << 10)) & 0x07FF;
    con.ch3 = (((int16_t)data[4] >> 1) | ((int16_t)data[5]<<7)) & 0x07FF;

    con.s1 = ((data[5] >> 4) & 0x0003);
    con.s2 = ((data[5] >> 6) & 0x0003);

    if(con.ch0&&con.ch1&&con.ch2&&con.ch3){
        con.ch0 -= 1024;
        con.ch1 -= 1024;
        con.ch3 -= 1024;
        con.ch2 -= 1024;
    }
}

void DBUS_offline(){
    con.ch0 = 0;
    con.ch1 = 0;
    con.ch2 = 0;
    con.ch3 = 0;
    con.s1 = 3;
    con.s2 = 3;
}
#ifndef _DBUS_H_
#define _DBUS_H_

#include "main.h"
#include "chassis.h"

typedef struct {
    int16_t ch0;
    int16_t ch1;
    int16_t ch2;
    int16_t ch3;
    int8_t s1;
    int8_t s2;
}control;

extern control con;

void DBUS_receivedata(uint8_t *data);
void DBUS_offline();

#endif
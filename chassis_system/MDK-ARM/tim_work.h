#ifndef __TIM_WORK_H_
#define __TIM_WORK_H_

#include "main.h"
#include "can_work.h"
#include "DBUS.h"
#include "vofa_work.h"
#include "pid_work.h"
#include "can.h"

#define off_line 0
#define on_Line  1

extern uint8_t DBUS_Time;

typedef struct{
	int16_t current_speed;
	int16_t current_angle;
}TIM_PID_rx;

extern TIM_PID_rx rx_date[4];

#endif

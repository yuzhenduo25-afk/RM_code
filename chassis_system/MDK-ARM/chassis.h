#ifndef _CHASSIS_H_
#define _CHASSIS_H_

#include "main.h"
#include "DBUS.h"
#include "can_work.h"

typedef struct {
	float vx;
	float vy;
	float vw;
}ChassisVector;

extern ChassisVector whole_vel;
extern float omega[4];

void chassis_resolve();

#endif
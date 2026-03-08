#include "chassis.h"

#define vx_max 1.0f
#define vy_max 1.0f
#define vw_max 4.0f
#define R 0.075f
#define car_r 0.25f

ChassisVector whole_vel;
float omega[4];
struct Motor motor_control[4];

void chassis_resolve(){
	whole_vel.vx = con.ch2 * (vx_max / 660.0);
	whole_vel.vy = con.ch3 * (vy_max / 660.0);
	whole_vel.vw = con.ch0 * (vw_max / 660.0);
	
	omega[1] = (float)(-whole_vel.vx + whole_vel.vy +(car_r * whole_vel.vw)) / R;
	motor_control[0].speed = (omega[0] * (30 / 3.14)) * 19;
	omega[2] = (float)(-whole_vel.vx - whole_vel.vy +(car_r * whole_vel.vw)) / R;
	motor_control[1].speed = (omega[1] * (30 / 3.14)) * 19;
	omega[3] = (float)( whole_vel.vx - whole_vel.vy +(car_r * whole_vel.vw)) / R;
	motor_control[2].speed = (omega[2] * (30 / 3.14)) * 19;
	omega[0] = (float)( whole_vel.vx + whole_vel.vy +(car_r * whole_vel.vw)) / R;
	motor_control[3].speed = (omega[3] * (30 / 3.14)) * 19;
}

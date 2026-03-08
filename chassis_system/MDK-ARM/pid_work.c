#include "pid_work.h"

extern CAN_HandleTypeDef hcan;
volatile PIDController motorPID;

void PID_Init(volatile PIDController *pid, float kp, float ki, float kd,
             float output_min, float output_max, float anti_windup_limit) {
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->setpoint = 0.0f;
    pid->integral = 0.0f;
    pid->prev_error = 0.0f;
    pid->derivative = 0.0f;
    pid->output = 0.0f;
    pid->output_min = output_min;
    pid->output_max = output_max;
    pid->anti_windup_limit = anti_windup_limit;
}

float PID_Compute(volatile PIDController *pid, float feedback,int16_t target) {
		pid->setpoint = target;
    pid->error = pid->setpoint - feedback;

    pid->integral += pid->error ;
    if (pid->integral > pid->anti_windup_limit) {
        pid->integral = pid->anti_windup_limit;
    }
		else if (pid->integral < -pid->anti_windup_limit) {
        pid->integral = -pid->anti_windup_limit;
    }

    pid->derivative = pid->error - pid->prev_error;

    pid->p_out = pid->kp * pid->error;
    pid->i_out = pid->ki * pid->integral;
    pid->d_out = pid->kd * pid->derivative;

    pid->output = pid->kp * pid->error + pid->ki * pid->integral + pid->kd * pid->derivative;

    if (pid->output > pid->output_max) {
        pid->output = pid->output_max;
    } else if (pid->output < pid->output_min) {
        pid->output = pid->output_min;
    }

    pid->prev_error = pid->error;

    return pid->output;
}

void PIDinit_ALL(){
			PID_Init(&motorPID,
							 10.0f,
							 0.01f,
							 0.0f,
							 -30000,
							 30000,
							 10000);
			motorPID.setpoint = 0;
		}
#ifndef _PID_WORK_H_
#define _PID_WORK_H_

#include "main.h"
#include "tim.h"
#include "can_work.h"

typedef struct {
    float kp;      // 比例系数
    float ki;      // 积分系数
    float kd;      // 微分系数
    float p_out;   // p的计算输出
	float i_out;   // i的计算输出
	float d_out;   // d的计算输出
	float error;   // 误差值
    float setpoint; // 目标值
    float integral; // 积分项
    float prev_error; // 上一次的误差
    float derivative;// 微分项
    float output;   // PID输出
    float output_min; // 输出最小值限制
    float output_max; // 输出最大值限制
    float anti_windup_limit; // 积分抗饱和限制
} PIDController;

extern volatile PIDController motorPID;

void PID_Init(volatile PIDController *pid, float kp, float ki, float kd, float output_min, float output_max, float anti_windup_limit);
void PIDinit_ALL();
float PID_Compute(volatile PIDController *pid, float feedback,int16_t target);

#endif

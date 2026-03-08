#include "tim.h"
#include "tim_work.h"

uint8_t DBUS_status = 0;
uint8_t DBUS_Time   = 100;
TIM_PID_rx rx_date[4]; // Keep the original line for context
int16_t pid_output_speed[4];

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
    if(htim == &htim2){
			int i;
			for(i = 0;i < 4;i++){
				rx_date[i].current_speed = motor[i].speed;
	    pid_output_speed[i] = PID_Compute(&motorPID,rx_date[i].current_speed,motor_control[i].speed);
			}
//	    rx_date[3].current_speed = motor[3].speed;
//	    pid_output_speed[3] = PID_Compute(&motorPID,rx_date[3].current_speed);
        CAN_send(&hcan, 0x200, pid_output_speed[0], pid_output_speed[1],pid_output_speed[2], pid_output_speed[3]);
                 // 离线监测任务
        DBUS_Time++;
        if (DBUS_Time >= 50)
            DBUS_status = off_line;
        else
            DBUS_status = on_Line;
        if (DBUS_status == off_line) {
            DBUS_offline();
        }
    }
	
    

}
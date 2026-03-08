#ifndef _CAN_WORK_H_
#define _CAN_WORK_H_

#include "main.h"

struct Motor{
	int16_t speed;
	int16_t angle;
	uint16_t torque;
	uint16_t tempertur;
};

extern struct Motor motor[4];
extern struct Motor motor_control[4];

void CAN_INIT(CAN_HandleTypeDef *hcan);
void CAN_Transmit_Filter_Init(CAN_HandleTypeDef *hcan);
void CAN_receive(CAN_HandleTypeDef *_hcan,uint8_t DATA[8],uint32_t rx_id);
void CAN_send(CAN_HandleTypeDef *_hcan, int16_t stdid, int16_t num1, int16_t num2, int16_t num3, int16_t num4);
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan);

#endif
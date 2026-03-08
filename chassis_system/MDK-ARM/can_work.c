#include "can_work.h"
#include "can.h"

struct Motor motor[4];

void CAN_INIT(CAN_HandleTypeDef *hcan){
	CAN_FilterTypeDef sFilterConfig;
    sFilterConfig.FilterBank           = 0;
    sFilterConfig.FilterMode           = CAN_FILTERMODE_IDMASK;
    sFilterConfig.FilterScale          = CAN_FILTERSCALE_32BIT;
    sFilterConfig.FilterIdHigh         = 0x0000;
    sFilterConfig.FilterIdLow          = 0x0000;
    sFilterConfig.FilterMaskIdHigh     = 0x0000;
    sFilterConfig.FilterMaskIdLow      = 0x0000;
    sFilterConfig.FilterFIFOAssignment = CAN_RX_FIFO0;
    sFilterConfig.FilterActivation     = ENABLE;
    sFilterConfig.SlaveStartFilterBank = 14;
	  if (HAL_CAN_ConfigFilter(hcan, &sFilterConfig) != HAL_OK) {
        Error_Handler();
    }
	HAL_CAN_Start(hcan);
	HAL_CAN_ActivateNotification(hcan, CAN_IT_RX_FIFO0_MSG_PENDING);
}

void CAN_receive(CAN_HandleTypeDef *_hcan,uint8_t DATA[8],uint32_t rx_id);

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan){
    CAN_RxHeaderTypeDef rx_header;
    uint8_t rx_data[8];
    
    // 获取报文ID和数据
    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rx_header, rx_data);
    
    // 调用接收函数并传入ID
    CAN_receive(hcan, rx_data, rx_header.StdId);
}

void CAN_send(CAN_HandleTypeDef *_hcan, int16_t stdid, int16_t num1, int16_t num2, int16_t num3, int16_t num4)
{
    CAN_TxHeaderTypeDef tx;
    uint8_t Data[8]  = {0};
    uint32_t mailbox = 0;
    tx.DLC           = 8;
    tx.IDE           = CAN_ID_STD;
    tx.RTR           = CAN_RTR_DATA;
    tx.StdId         = stdid;
    tx.ExtId         = 0x000;
    Data[0]          = ((num1) >> 8);
    Data[1]          = (num1);
    Data[2]          = ((num2) >> 8);
    Data[3]          = (num2);
    Data[4]          = ((num3) >> 8);
    Data[5]          = (num3);
    Data[6]          = ((num4) >> 8);
    Data[7]          = (num4);
    HAL_CAN_AddTxMessage(_hcan, &tx, Data, &mailbox);
}

void CAN_receive(CAN_HandleTypeDef *_hcan,uint8_t DATA[8],uint32_t rx_id){

    uint8_t motor_inid = rx_id - 0x201;

    if(motor_inid < 4 && motor_inid >= 0){
        motor[motor_inid].angle     = ((uint16_t)DATA[0] << 8) | DATA[1];
				motor[motor_inid].speed     = ((uint16_t)DATA[2] << 8) | DATA[3];
        motor[motor_inid].torque    = ((uint16_t)DATA[4] << 8) | DATA[5];
        motor[motor_inid].tempertur = DATA[6];
        DATA[7] = 0;
    }
}
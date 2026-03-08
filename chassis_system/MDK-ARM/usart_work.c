#include "USART_WORK.h"
#include "usart.h"
#include "DBUS.h"
#include "tim_work.h"
#include "chassis.h"

uint8_t DBUS_data[18] = {0};

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART3) {
        HAL_UART_Receive_DMA(huart, DBUS_data, 18);
				DBUS_receivedata(DBUS_data);
				DBUS_Time = 0;
				chassis_resolve();
    }
}

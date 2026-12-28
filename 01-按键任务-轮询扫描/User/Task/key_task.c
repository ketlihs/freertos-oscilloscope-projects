/*
 * key_task.c
 *
 *  Created on: Nov 10, 2026
 *      Author: Rain
 */

#include "main.h"
#include <string.h>
#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"

extern UART_HandleTypeDef huart1;

void vkeyTask(void *pvParameters)
{
	GPIO_PinState previous=GPIO_PIN_SET;//记录上一次按钮的值
	GPIO_PinState current=GPIO_PIN_SET;//记录当前按钮的值

	for(;;)
	{
		current=HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin);

		if(previous==GPIO_PIN_RESET&&current==GPIO_PIN_SET)//前面为0并且当前为1
		{
			HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY1 Clicked.\n", strlen("KEY1 Clicked.\n"), HAL_MAX_DELAY);
		}
		previous=current;

		vTaskDelay(pdMS_TO_TICKS(10));
	}
}

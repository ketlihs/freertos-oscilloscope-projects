/*
 * key_task.c
 *
 *  Created on: Nov 10, 2026
 *      Author: Rain
 */



#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "key.h"
#include "main.h"
#include <string.h>


static KeyHandle_TypeDef hkey1;
static void KEY1_ClickedCallback(void);
extern UART_HandleTypeDef huart1;

void vkeyTask(void *pvParameters)
{
	hkey1.GPIO_Port=KEY1_GPIO_Port;
	hkey1.GPIO_Pin=KEY1_Pin;
	hkey1.ClickedCallback=KEY1_ClickedCallback;

	key_Init(&hkey1);

	for(;;)
	{
		key_Scan(&hkey1);

		vTaskDelay(pdMS_TO_TICKS(10));
	}
}

static void KEY1_ClickedCallback(void)
{
	HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY1 Clicked.\n", strlen("KEY1 Clicked.\n"), HAL_MAX_DELAY);
}

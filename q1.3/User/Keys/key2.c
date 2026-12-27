/*
 * key2.c
 *
 *  Created on: Nov 13, 2026
 *      Author: Rain
 */

#include "key.h"
#include <string.h>

static KeyHandle_TypeDef hkey2;

static void KEY2_ClickedCallback(void);

void Key2_Init(void)
{
	hkey2.GPIO_Port = KEY2_GPIO_Port;
	hkey2.GPIO_Pin = KEY2_Pin;
	hkey2.ClickedCallback = KEY2_ClickedCallback;
	Key_Init(&hkey2);
}

void Key2_Scan(void)
{
	Key_Scan(&hkey2);
}

static void KEY2_ClickedCallback(void)
{
	extern UART_HandleTypeDef huart1;

	HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY2 Clicked. \n", strlen("KEY2 Clicked. \n"), HAL_MAX_DELAY);
}

/*
 * key1.c
 *
 *  Created on: Nov 13, 2026
 *      Author: Rain
 */

#include "key.h"
#include <string.h>

static KeyHandle_TypeDef hkey1;

static void KEY1_ClickedCallback(void);

void Key1_Init(void)
{
	hkey1.GPIO_Port = KEY1_GPIO_Port;
	hkey1.GPIO_Pin = KEY1_Pin;
	hkey1.ClickedCallback = KEY1_ClickedCallback;
	Key_Init(&hkey1);
}

void Key1_Scan(void)
{
	Key_Scan(&hkey1);
}

static void KEY1_ClickedCallback(void)
{
	extern UART_HandleTypeDef huart1;

	HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY1 Clicked. \n", strlen("KEY1 Clicked. \n"), HAL_MAX_DELAY);
}

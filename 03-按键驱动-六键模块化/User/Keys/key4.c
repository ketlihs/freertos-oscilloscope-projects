/*
 * key4.c
 *
 *  Created on: Nov 13, 2026
 *      Author: Rain
 */

#include <string.h>
#include "key.h"

static KeyHandle_TypeDef hkey4;
static void KEY4_ClickedCallback(void);

void Key4_Init(void)
{
	hkey4.GPIO_Port = KEY4_GPIO_Port;
	hkey4.GPIO_Pin = KEY4_Pin;
	hkey4.ClickedCallback = KEY4_ClickedCallback;
	Key_Init(&hkey4);
}

void Key4_Scan(void)
{
	Key_Scan(&hkey4);
}

static void KEY4_ClickedCallback(void)
{
	extern UART_HandleTypeDef huart1;

	HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY4 Clicked. \n", strlen("KEY4 Clicked. \n"), HAL_MAX_DELAY);
}

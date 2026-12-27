/*
 * key_down.c
 *
 *  Created on: Nov 13, 2026
 *      Author: Rain
 */

#include <string.h>
#include "key.h"

static KeyHandle_TypeDef hkeyDown;

static void KEY_DOWN_ClickedCallback(void);

void KeyDown_Init(void)
{
	hkeyDown.GPIO_Port = KEY_DOWN_GPIO_Port;
	hkeyDown.GPIO_Pin = KEY_DOWN_Pin;
	hkeyDown.ClickedCallback = KEY_DOWN_ClickedCallback;
	Key_Init(&hkeyDown);
}

void KeyDown_Scan(void)
{
	Key_Scan(&hkeyDown);
}

static void KEY_DOWN_ClickedCallback(void)
{
	extern UART_HandleTypeDef huart1;

	HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY_DOWN Clicked. \n", strlen("KEY_DOWN Clicked. \n"), HAL_MAX_DELAY);
}

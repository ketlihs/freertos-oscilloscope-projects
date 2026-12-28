/*
 * key_up.c
 *
 *  Created on: Nov 13, 2026
 *      Author: Rain
 */

#include <string.h>
#include "key.h"

static KeyHandle_TypeDef hkeyUp;

static void KEY_UP_ClickedCallback(void);

void KeyUp_Init(void)
{
	hkeyUp.GPIO_Port = KEY_UP_GPIO_Port;
	hkeyUp.GPIO_Pin = KEY_UP_Pin;
	hkeyUp.ClickedCallback = KEY_UP_ClickedCallback;
	Key_Init(&hkeyUp);
}

void KeyUp_Scan(void)
{
	Key_Scan(&hkeyUp);
}

static void KEY_UP_ClickedCallback(void)
{
	extern UART_HandleTypeDef huart1;

	HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY_UP Clicked. \n", strlen("KEY_UP Clicked. \n"), HAL_MAX_DELAY);
}

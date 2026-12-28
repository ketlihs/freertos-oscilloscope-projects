/*
 * key.c
 *
 *  Created on: Nov 12, 2026
 *      Author: Rain
 */

#include "main.h"
#include <string.h>
#include "key.h"

//
//@作用 初始化按键句柄，默认按未按下（高电平）处理
//@参数 Handle：按键句柄
//
void Key_Init(KeyHandle_TypeDef *Handle)
{
	Handle->Previous = GPIO_PIN_SET;
	Handle->Current = GPIO_PIN_SET;
}

//
//@作用 扫描一次电平，松开瞬间的上升沿触发点击回调
//@参数 Handle：按键句柄
//
void Key_Scan(KeyHandle_TypeDef *Handle)
{
	Handle->Current = HAL_GPIO_ReadPin(Handle->GPIO_Port, Handle->GPIO_Pin);

	if(Handle->Previous == GPIO_PIN_RESET && Handle->Current == GPIO_PIN_SET)
	{
		Handle->ClickedCallback();
	}

	Handle->Previous = Handle->Current;
}

/*
 * key.c
 *
 *  Created on: Nov 12, 2026
 *      Author: Rain
 */

#include "main.h"
#include <string.h>
#include "key.h"



void key_Init(KeyHandle_TypeDef *Handle)
{
	 Handle->Previous=GPIO_PIN_SET;//记录上一次按钮的值
	 Handle->Current=GPIO_PIN_SET;//记录当前按钮的值
}
void key_Scan(KeyHandle_TypeDef *Handle)
{
	Handle->Current=HAL_GPIO_ReadPin(Handle->GPIO_Port, Handle->GPIO_Pin);

	if(Handle->Previous==GPIO_PIN_RESET&&Handle->Current==GPIO_PIN_SET)//前面为0并且当前为1
	{
		Handle->ClickedCallback();
	}
	Handle->Previous=Handle->Current;
}

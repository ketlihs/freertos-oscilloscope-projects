/*
 * key.h
 *
 *  Created on: Nov 12, 2026
 *      Author: Rain
 */

#ifndef KEY_H_
#define KEY_H_
#include "main.h"

typedef struct
{
	GPIO_PinState Previous;
	GPIO_PinState Current;

	GPIO_TypeDef *GPIO_Port;//按钮的端口号
	uint16_t GPIO_Pin;//按钮的引脚编号

	//按钮点击执行动作
	void (*ClickedCallback)(void);
}KeyHandle_TypeDef;

void key_Init(KeyHandle_TypeDef *Handle);
void key_Scan(KeyHandle_TypeDef *Handle);


#endif /* KEY_H_ */

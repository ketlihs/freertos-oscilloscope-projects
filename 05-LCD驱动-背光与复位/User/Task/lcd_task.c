/*
 * lcd_task.c
 *
 *  Created on: Nov 14, 2026
 *      Author: Rain
 */

#include "main.h"
#include "lcd_task.h"

static void BacklightControl(uint8_t on);
static void Reset(void);

//
//@作用：LCD 初始化，点亮背光并复位屏幕
//@参数：无
//
void LCDTask_Init(void)
{
	BacklightControl(1);//点亮背光
	Reset();//复位屏幕
}

//
//@作用：控制LCD屏幕的背光
//@参数：on  0-熄灭背光，1-点亮背光
//
static void BacklightControl(uint8_t on)
{
	if(on==0)
	{
		HAL_GPIO_WritePin(LCD_BL_GPIO_Port, LCD_BL_Pin, GPIO_PIN_RESET);//熄灭背光
	}
	else
	{
		HAL_GPIO_WritePin(LCD_BL_GPIO_Port, LCD_BL_Pin, GPIO_PIN_SET);//点亮背光
	}
}

//
//@作用：对LCD屏幕进行复位
//@参数：无
//
static void Reset(void)
{
	HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_RESET);//拉低，复位开始
	HAL_Delay(1);//保持1ms（要求>=10us）
	HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_SET);//拉高，复位结束
	HAL_Delay(5);//等待芯片加载内部参数（要求>=5ms）
}

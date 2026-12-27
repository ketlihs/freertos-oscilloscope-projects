/*
 * key4.c
 *
 *  Created on: Nov 13, 2026
 *      Author: Rain
 */

#include <string.h>
#include "key.h"
#include "buzzer_task.h"
#include "generator_panel.h"
#include "run_mode_panel.h"
#include "scale_panel.h"
#include "cursor_panel.h"


static KeyHandle_TypeDef hkey4;
static void KEY4_ClickedCallback(void);

//
//@作用 绑定 KEY4 的引脚与点击回调，初始化句柄
//@参数 无
//
void Key4_Init(void)
{
	hkey4.GPIO_Port = KEY4_GPIO_Port;
	hkey4.GPIO_Pin = KEY4_Pin;
	hkey4.ClickedCallback = KEY4_ClickedCallback;
	Key_Init(&hkey4);
}

//
//@作用 扫描 KEY4（触发时执行其回调）
//@参数 无
//
void Key4_Scan(void)
{
	Key_Scan(&hkey4);
}

//
//@作用 KEY4 点击回调：触发蜂鸣器鸣叫一次
//@参数 无
//
static void KEY4_ClickedCallback(void)
{
	GeneratorPanel_Select();
	RunModePanel_Deselect();
	ScalePanel_Deselect();
	CursorPanel_Deselect();
	//Buzzer_Beep();
}

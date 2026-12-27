/*
 * key3.c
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

static KeyHandle_TypeDef hkey3;
static void KEY3_ClickedCallback(void);

//
//@作用 绑定 KEY3 的引脚与点击回调，初始化句柄
//@参数 无
//
void Key3_Init(void)
{
	hkey3.GPIO_Port = KEY3_GPIO_Port;
	hkey3.GPIO_Pin = KEY3_Pin;
	hkey3.ClickedCallback = KEY3_ClickedCallback;
	Key_Init(&hkey3);
}

//
//@作用 扫描 KEY3（触发时执行其回调）
//@参数 无
//
void Key3_Scan(void)
{
	Key_Scan(&hkey3);
}

//
//@作用 KEY3 点击回调：触发蜂鸣器鸣叫一次
//@参数 无
//
static void KEY3_ClickedCallback(void)
{
	GeneratorPanel_Deselect();
	RunModePanel_Deselect();
	ScalePanel_Deselect();
	CursorPanel_Select();
	//Buzzer_Beep();
}

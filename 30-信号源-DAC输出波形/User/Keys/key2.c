/*
 * key2.c
 *
 *  Created on: Nov 13, 2026
 *      Author: Rain
 */

#include "key.h"
#include <string.h>
#include "buzzer_task.h"
#include "generator_panel.h"
#include "run_mode_panel.h"
#include "scale_panel.h"
#include "cursor_panel.h"

static KeyHandle_TypeDef hkey2;

static void KEY2_ClickedCallback(void);

//
//@作用 绑定 KEY2 的引脚与点击回调，初始化句柄
//@参数 无
//
void Key2_Init(void)
{
	hkey2.GPIO_Port = KEY2_GPIO_Port;
	hkey2.GPIO_Pin = KEY2_Pin;
	hkey2.ClickedCallback = KEY2_ClickedCallback;
	Key_Init(&hkey2);
}

//
//@作用 扫描 KEY2（触发时执行其回调）
//@参数 无
//
void Key2_Scan(void)
{
	Key_Scan(&hkey2);
}

//
//@作用 KEY2 点击回调：触发蜂鸣器鸣叫一次
//@参数 无
//
static void KEY2_ClickedCallback(void)
{
	GeneratorPanel_Deselect();
	RunModePanel_Deselect();
	ScalePanel_Select();
	CursorPanel_Deselect();

	//Buzzer_Beep();
}

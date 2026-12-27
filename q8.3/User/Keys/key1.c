/*
 * key1.c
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

static KeyHandle_TypeDef hkey1;

static void KEY1_ClickedCallback(void);

//
//@作用 绑定 KEY1 的引脚与点击回调，初始化句柄
//@参数 无
//
void Key1_Init(void)
{
	hkey1.GPIO_Port = KEY1_GPIO_Port;
	hkey1.GPIO_Pin = KEY1_Pin;
	hkey1.ClickedCallback = KEY1_ClickedCallback;
	Key_Init(&hkey1);
}

//
//@作用 扫描 KEY1（触发时执行其回调）
//@参数 无
//
void Key1_Scan(void)
{
	Key_Scan(&hkey1);
}

//
//@作用 KEY1 点击回调：触发蜂鸣器鸣叫一次
//@参数 无
//
static void KEY1_ClickedCallback(void)
{
	GeneratorPanel_Deselect();
	RunModePanel_Select();
	ScalePanel_Deselect();
	CursorPanel_Deselect();
	//Buzzer_Beep();

}

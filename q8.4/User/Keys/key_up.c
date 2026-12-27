/*
 * key_up.c
 *
 *  Created on: Nov 13, 2026
 *      Author: Rain
 */

#include <string.h>
#include "key.h"
#include "buzzer_task.h"
#include "generator_panel.h"
#include "cursor_panel.h"

static KeyHandle_TypeDef hkeyUp;

static void KEY_UP_ClickedCallback(void);

//
//@作用 绑定 KEY_UP 的引脚与点击回调，初始化句柄
//@参数 无
//
void KeyUp_Init(void)
{
	hkeyUp.GPIO_Port = KEY_UP_GPIO_Port;
	hkeyUp.GPIO_Pin = KEY_UP_Pin;
	hkeyUp.ClickedCallback = KEY_UP_ClickedCallback;
	Key_Init(&hkeyUp);
}

//
//@作用 扫描 KEY_UP（触发时执行其回调）
//@参数 无
//
void KeyUp_Scan(void)
{
	Key_Scan(&hkeyUp);
}

//
//@作用 KEY_UP 点击回调：触发蜂鸣器鸣叫一次
//@参数 无
//
static void KEY_UP_ClickedCallback(void)
{
	//Buzzer_Beep();
	GeneratorPanel_Adjust(+1);
	ScalePanel_Adjust(+1);
	CursorPanel_Adjust(+1);
}

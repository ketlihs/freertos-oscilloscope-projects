/*
 * key_down.c
 *
 *  Created on: Nov 13, 2026
 *      Author: Rain
 */

#include <string.h>
#include "key.h"
#include "buzzer_task.h"
#include "generator_panel.h"
#include "cursor_panel.h"
#include "scale_panel.h"

static KeyHandle_TypeDef hkeyDown;

static void KEY_DOWN_ClickedCallback(void);

//
//@作用 绑定 KEY_DOWN 的引脚与点击回调，初始化句柄
//@参数 无
//
void KeyDown_Init(void)
{
	hkeyDown.GPIO_Port = KEY_DOWN_GPIO_Port;
	hkeyDown.GPIO_Pin = KEY_DOWN_Pin;
	hkeyDown.ClickedCallback = KEY_DOWN_ClickedCallback;
	Key_Init(&hkeyDown);
}

//
//@作用 扫描 KEY_DOWN（触发时执行其回调）
//@参数 无
//
void KeyDown_Scan(void)
{
	Key_Scan(&hkeyDown);
}

//
//@作用 KEY_DOWN 点击回调：触发蜂鸣器鸣叫一次
//@参数 无
//
static void KEY_DOWN_ClickedCallback(void)
{
	//Buzzer_Beep();
	GeneratorPanel_Adjust(-1);
	ScalePanel_Adjust(-1);
	CursorPanel_Adjust(-1);
}

/*
 * key_task.c
 *
 *  Created on: Jun 24, 2026
 *      Author:
 */

#include "FreeRTOS.h"
#include "task.h"
#include "key.h"
#include "main.h"
#include <string.h>
#include "key.h"
#include "key1.h"
#include "key2.h"
#include "key3.h"
#include "key4.h"
#include "key_up.h"
#include "key_down.h"

//
//@作用 初始化 6 颗按键后，每 10ms 轮询扫描一轮
//@参数 pvParameters：任务参数（未使用）
//
void KeyTask(void *pvParameters)
{
	Key1_Init();
	Key2_Init();
	Key3_Init();
	Key4_Init();
	KeyUp_Init();
	KeyDown_Init();

	for(;;)
	{
		Key1_Scan();
		Key2_Scan();
		Key3_Scan();
		Key4_Scan();
		KeyUp_Scan();
		KeyDown_Scan();

		vTaskDelay(pdMS_TO_TICKS(10));
	}
}

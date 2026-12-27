/*
 * dmm.c
 *
 *  Created on: Nov 17, 2026
 *      Author: Rain
 */

#include "FreeRTOS.h"
#include "main.h"
#include "queue.h"
#include "dmm.h"

static QueueHandle_t xMailboxForDMM;//创建邮箱句柄

//
//@作用：对DMM模块进行初始化
//
void DMM_Init(void)
{
	xMailboxForDMM=xQueueCreate(1,sizeof(DMMData_t));

	DMMData_t data={.Range=1,.Value=4.4};

	//将数据覆写到邮箱
	xQueueOverwrite(xMailboxForDMM,&data);
}

//
//@作用：获取DMM模块的测量结果
//
DMMData_t DMM_GetData(void)
{
	DMMData_t data={0};
	//窥探邮箱里面的数据
	xQueuePeek(xMailboxForDMM, &data, 0);

	return data;
}

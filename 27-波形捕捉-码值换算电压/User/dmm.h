/*
 * dmm.h
 *
 *  Created on: Nov 17, 2026
 *      Author: Rain
 */

#ifndef DMM_H_
#define DMM_H_

#include <stdint.h>

//结构体用于容纳dmm的数据
typedef struct
{
	uint8_t Range;//电压档：0-50V，1-10V，2-2V，电阻档：3-1k，4-10k，5-100k，6-1M
	float Value;//具体测量结果
	float Vdda;//供电电压
	float Vpwr;//稳压电源的当前电压值
	float Trigger;//触发电压
}DMMData_t;

void DMM_Init(void);
DMMData_t DMM_GetData(void);
DMMData_t DMM_GetDataFromISR(void);
#endif /* DMM_H_ */

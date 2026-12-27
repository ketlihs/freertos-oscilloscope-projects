/*
 * buzzer_task.h
 *
 *  Created on: Nov 14, 2026
 *      Author: Rain
 */

#ifndef TASK_BUZZER_TASK_H_
#define TASK_BUZZER_TASK_H_

void Buzzer_Init();
void vBuzzerTask(void *pvParameters);
void Buzzer_Beep();

#endif /* TASK_BUZZER_TASK_H_ */

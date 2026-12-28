/*
 * lcd_task.c
 *
 *  Created on: Nov 14, 2026
 *      Author: Rain
 */

#include "main.h"
#include "FreeRTOS.h"
#include "lcd_task.h"
#include "task.h"
#include "semphr.h"
#include "lcd.h"
#include "dmm_label.h"
#include "pwr_label.h"
#include "event_groups.h"
#include "generator_panel.h"
#include "run_mode_panel.h"
#include "scale_panel.h"
#include "scale_label.h"
#include "cursor_panel.h"
#include "waveform_panel.h"
#include "cursor_label.h"

static SemaphoreHandle_t xSemphrForDMA;//DMA发送完成信号量，初值0（没信号）
EventGroupHandle_t xEventGroupForLCD;//事件组句柄，用于按需重绘面板，避免时刻重绘增大压力
extern SPI_HandleTypeDef hspi1;//SPI1句柄，定义在main.c

static void BacklightControl(uint8_t on);
static void Reset(void);
static void SendCommand(uint8_t Cmd);
static void SendData(uint8_t *pData, uint16_t Size);



//
//@作用：LCD 初始化，创建信号量、点亮背光、复位屏幕
//@参数：无
//@说明：初始化命令不能在调度器启动前发（SendData 要等信号量），全挪到 vLCDTask 里
//
void LCDTask_Init(void)
{
	xSemphrForDMA=xSemaphoreCreateBinary();//创建二进制信号量，初始无信号

	LCD_InitTypeDef LCD_InitStrcut={0};

	LCD_InitStrcut.back_light_control_callback=BacklightControl;
	LCD_InitStrcut.reset_callback=Reset;
	LCD_InitStrcut.send_command_callback=SendCommand;
	LCD_InitStrcut.send_data_callback=SendData;

	lcd_init(&LCD_InitStrcut);

	xEventGroupForLCD=xEventGroupCreate();//创建事件组
}

//
//@作用：LCD 任务
//@参数：pvParameters-任务参数
//
void vLCDTask(void *pvParameters)
{

	lcd_clear();

	//将时间组所有的比特位设置为1a
	xEventGroupSetBits(xEventGroupForLCD, ALL_REPAINT_BITS);

	for(;;)
	{

		//等待事件组比特位
		EventBits_t bits=xEventGroupWaitBits(xEventGroupForLCD, ALL_REPAINT_BITS, pdTRUE, pdFALSE, portMAX_DELAY);

		if(bits&DMM_LABEL_REPAINT_BIT)
		{
			//接收到DMM_LABEL_REPAINT_BIT
			DMMLabel_Repaint();
		}
		if(bits&PWR_LABEL_REPAINT_BIT)
		{
			//接收到PWR_LABEL_REPAINT_BIT
			PwrLabel_Repaint();
		}
		if(bits&GEN_PANEL_REPAINT_BIT)
		{
			//接收到GEN_PANEL_REPAINT_BIT
			GeneratorPanel_Repaint();
		}
		if(bits&RUN_MODE_PANEL_REPAINT_BIT)
		{
			//接收到RUN_MODE_PANEL_REPAINT_BIT
			RunModePanel_Repaint();
		}
		if(bits&SCALE_PANEL_REPAINT_BIT)
		{
			//接收到SCALE_PANEL_REPAINT_BIT
			ScalePanel_Repaint();
		}
		if(bits&SCALE_LABEL_REPAINT_BIT)
		{
			//接收到SCALE_LABEL_REPAINT_BIT
			ScaleLabel_Repaint();
		}
		if(bits&CURSOR_PANEL_REPAINT_BIT)
		{
			//接收到CURSOR_PANEL_REPAINT_BIT
			CursorPanel_Repaint();
		}
		if(bits&WAVEFORM_PANEL_REPAINT_BIT)
		{
			//接收到WAVEFORM_PANEL_REPAINT_BIT
			WaveformPanel_Repaint();
		}
		if(bits&CURSOR_LABEL_REPAINT_BIT)
		{
			//接收到CURSOR_LABEL_REPAINT_BIT
			CursorLabel_Repaint();
		}

	}
}

//
//@作用：控制LCD屏幕的背光
//@参数：on  0-熄灭背光，1-点亮背光
//
static void BacklightControl(uint8_t on)
{
	if(on==0)
	{
		HAL_GPIO_WritePin(LCD_BL_GPIO_Port, LCD_BL_Pin, GPIO_PIN_RESET);//熄灭背光
	}
	else
	{
		HAL_GPIO_WritePin(LCD_BL_GPIO_Port, LCD_BL_Pin, GPIO_PIN_SET);//点亮背光
	}
}

//
//@作用：对LCD屏幕进行复位
//@参数：无
//
static void Reset(void)
{
	HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_RESET);//拉低，复位开始
	HAL_Delay(1);//保持1ms（要求>=10us）
	HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_SET);//拉高，复位结束
	HAL_Delay(5);//等待芯片加载内部参数（要求>=5ms）
}

//
//@作用：发送命令
//@参数：Cmd-要发送的命令字节
//
static void SendCommand(uint8_t Cmd)
{
	HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_RESET);//RS拉低：本次传的是命令
	HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_RESET);//片选拉低，选中屏幕
	HAL_SPI_Transmit(&hspi1, &Cmd, 1, HAL_MAX_DELAY);//SPI发送1字节
	HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_SET);//片选拉高，一帧结束
}

//
//@作用：发送数据（交给DMA搬，发完才返回）
//@参数：pData-要发送的数据数组
//@参数：Size-数组的长度
//
static void SendData(uint8_t *pData, uint16_t Size)
{
	HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_SET);//RS拉高：本次传的是数据
	HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_RESET);//片选拉低，选中屏幕

	if(HAL_SPI_Transmit_DMA(&hspi1, pData, Size)==HAL_OK)
	{
		xSemaphoreTake(xSemphrForDMA, portMAX_DELAY);//取信号：在这儿等DMA把数据搬完
	}
	else
	{
		HAL_SPI_Transmit(&hspi1, pData, Size, HAL_MAX_DELAY);//DMA没启动成功就退回轮询发送，别死等
	}

	HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_SET);//片选拉高，一帧结束
}

//
//@作用：DMA发送完成回调（DMA1通道3中断里被调用）
//@参数：hspi-触发回调的SPI句柄
//
void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
	if(hspi->Instance==SPI1)
	{
		BaseType_t xHigherPriorityTaskWoken=pdFALSE;//记录中断返回后是否需要切任务

		xSemaphoreGiveFromISR(xSemphrForDMA, &xHigherPriorityTaskWoken);//DMA搬完，给信号

		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);//唤醒的任务优先级更高就立刻切过去
	}
}

//
//@作用：SPI出错回调，出错时HAL只调这个、不调TxCplt，这里也把信号补上，免得死等
//@参数：hspi-触发回调的SPI句柄
//
void HAL_SPI_ErrorCallback(SPI_HandleTypeDef *hspi)
{
	if(hspi->Instance==SPI1)
	{
		BaseType_t xHigherPriorityTaskWoken=pdFALSE;

		xSemaphoreGiveFromISR(xSemphrForDMA, &xHigherPriorityTaskWoken);

		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
	}
}

//


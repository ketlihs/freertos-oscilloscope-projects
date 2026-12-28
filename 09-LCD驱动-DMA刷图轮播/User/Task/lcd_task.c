/*
 * lcd_task.c
 *
 *  Created on: Nov 14, 2026
 *      Author: Rain
 */

#include "main.h"
#include "lcd_task.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

static SemaphoreHandle_t xSemphrForDMA;//DMA发送完成信号量，初值0（没信号）

static void BacklightControl(uint8_t on);
static void Reset(void);
static void SendCommand(uint8_t Cmd);
static void SendData(uint8_t *pData, uint16_t Size);
static void SetRowRange(uint16_t Start,uint16_t End);
static void SetColumnRange(uint16_t Start,uint16_t End);
static void ShowImage(const uint16_t pImage[],uint16_t Size);
static void ShowImage1(void);
static void ShowImage2(void);

//占位图像：视频里用的是 image1.h / image2.h 的取模数据，这里先用两块纯色顶着
static const uint16_t image1[14400]={[0 ... 14399]=0xF800};//120×120 纯红
static const uint16_t image2[14400]={[0 ... 14399]=0x07E0};//120×120 纯绿

extern SPI_HandleTypeDef hspi1;//SPI1句柄，定义在main.c

//
//@作用：LCD 初始化，创建信号量、点亮背光、复位屏幕
//@参数：无
//@说明：初始化命令不能在调度器启动前发（SendData 要等信号量），全挪到 vLCDTask 里
//
void LCDTask_Init(void)
{
	xSemphrForDMA=xSemaphoreCreateBinary();//创建二进制信号量，初始无信号

	BacklightControl(1);//点亮背光
	Reset();//复位屏幕
}

//
//@作用：LCD 任务，先发初始化命令，再循环显示两幅图像
//@参数：pvParameters-任务参数（未用到）
//
void vLCDTask(void *pvParameters)
{
	uint8_t dataToSend[10];//存放待发送数据的缓冲区

	SendCommand(0x11);//退出睡眠模式
	HAL_Delay(125);//等芯片唤醒，手册要求>=120ms

	SendCommand(0x3a);//设置像素格式
	dataToSend[0]=0x55;//16位/像素，即RGB565
	SendData(dataToSend, 1);//格式只占1个字节，长度传1

	SendCommand(0x29);//打开显示

	for(;;)
	{
		ShowImage1();//显示第一幅
		vTaskDelay(pdMS_TO_TICKS(200));//停留200ms
		ShowImage2();//显示第二幅
		vTaskDelay(pdMS_TO_TICKS(200));//停留200ms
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
//@作用：设置行范围
//@参数：Start-起始行号
//@参数：End-结束行号
//
static void SetRowRange(uint16_t Start,uint16_t End)
{
	uint8_t dataToSend[4];
	SendCommand(0x2b);

	dataToSend[0]=(Start >> 8) & 0xff;
	dataToSend[1]=Start & 0xff;
	dataToSend[2]=(End >> 8) & 0xff;
	dataToSend[3]=End & 0xff;

	SendData(dataToSend, 4);

}

//
//@作用：设置列范围
//@参数：Start-起始列号
//@参数：End-结束列号
//
static void SetColumnRange(uint16_t Start,uint16_t End)
{
	uint8_t dataToSend[4];
	SendCommand(0x2a);

	dataToSend[0]=(Start >> 8) & 0xff;
	dataToSend[1]=Start & 0xff;
	dataToSend[2]=(End >> 8) & 0xff;
	dataToSend[3]=End & 0xff;

	SendData(dataToSend, 4);

}

//
//@作用：显示图像
//@参数：pImage - 要显示的图像的数据
//@参数：Size - 图像的尺寸(像素点的数量)
//
static void ShowImage(const uint16_t pImage[],uint16_t Size)
{
	SendCommand(0x2c);
	SendData((uint8_t *)pImage, Size*2);
}

//
//@作用：显示第一幅图像（屏幕正中 120×120）
//@参数：无
//
static void ShowImage1(void)
{
	SetRowRange(100, 219);//行：上下各留100/100
	SetColumnRange(60, 179);//列：左右各留60/60
	ShowImage(image1, 14400);//120×120=14400个像素
}

//
//@作用：显示第二幅图像（屏幕正中 120×120）
//@参数：无
//
static void ShowImage2(void)
{
	SetRowRange(100, 219);
	SetColumnRange(60, 179);
	ShowImage(image2, 14400);
}

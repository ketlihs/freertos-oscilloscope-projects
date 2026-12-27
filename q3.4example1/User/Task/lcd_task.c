/*
 * lcd_task.c
 *
 *  Created on: Nov 14, 2026
 *      Author: Rain
 */

#include "main.h"
#include "lcd_task.h"

static void BacklightControl(uint8_t on);
static void Reset(void);
static void SendCommand(uint8_t Cmd);
static void SendData(uint8_t *pData, uint16_t Size);
static void SetRowRange(uint16_t Start,uint16_t End);
static void SetColumnRange(uint16_t Start,uint16_t End);
static void ShowImage(uint16_t pImage[],uint16_t Size);


extern SPI_HandleTypeDef hspi1;//SPI1句柄，定义在main.c

//
//@作用：LCD 初始化，点亮背光、复位后发送初始化命令
//@参数：无
//
void LCDTask_Init(void)
{
	BacklightControl(1);//点亮背光
	Reset();//复位屏幕

	uint8_t dataToSend[10];//存放待发送数据的缓冲区

	SendCommand(0x11);//退出睡眠模式
	HAL_Delay(125);//等芯片唤醒，手册要求>=120ms

	SendCommand(0x3a);//设置像素格式
	dataToSend[0]=0x55;//16位/像素，即RGB565
	SendData(dataToSend, 1);//格式只占1个字节，长度传1

	SendCommand(0x29);//打开显示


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
//@作用：发送数据
//@参数：pData-要发送的数据数组
//@参数：Size-数组的长度
//
static void SendData(uint8_t *pData, uint16_t Size)
{
	HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_SET);//RS拉高：本次传的是数据
	HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_RESET);//片选拉低，选中屏幕
	HAL_SPI_Transmit(&hspi1, pData, Size, HAL_MAX_DELAY);//整块数据一次发完
	HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_SET);//片选拉高，一帧结束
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
static void ShowImage(uint16_t pImage[],uint16_t Size)
{
	SendCommand(0x2c);
	SendData((uint8_t *)pImage, Size*2);
}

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
static void LCD_Clear(uint16_t color);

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
	LCD_Clear(0xFFFF);//先把整屏刷白，清掉上电/上次留下的乱码
	//设置行范围
	SendCommand(0x2b);

	dataToSend[0]=0x00;
	dataToSend[1]=0x9b;
	dataToSend[2]=0x00;
	dataToSend[3]=0xa4;
	SendData(dataToSend, 4);

	//设置列范围
	SendCommand(0x2a);

	dataToSend[0]=0x00;
	dataToSend[1]=0x73;
	dataToSend[2]=0x00;
	dataToSend[3]=0x7c;
	SendData(dataToSend, 4);

	//显示彩色小方块
	SendCommand(0x2c);

	const uint16_t image[100]={[0 ... 49]=0x00f8,[50 ... 99]=0xe007};

	SendData((uint8_t *)image, 200);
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
//@作用：用单色填满整个屏幕，清掉 GRAM 里残留的旧画面
//@参数：color-RGB565 颜色值，如 0xFFFF 白色、0x0000 黑色
//
static void LCD_Clear(uint16_t color)
{
	static uint8_t lineBuf[480];//一行240像素，每像素2字节；static避免占用任务栈

	for(uint16_t i=0;i<240;i++)
	{
		lineBuf[i*2]  =(uint8_t)(color>>8);//RGB565高字节先发
		lineBuf[i*2+1]=(uint8_t)(color&0xff);//低字节后发
	}

	SendCommand(0x2a);//设置列范围：0~239
	uint8_t col[4]={0x00,0x00,0x00,0xef};
	SendData(col, 4);

	SendCommand(0x2b);//设置行范围：0~319
	uint8_t row[4]={0x00,0x00,0x01,0x3f};
	SendData(row, 4);

	SendCommand(0x2c);//开始写显存
	for(uint16_t y=0;y<320;y++)
	{
		SendData(lineBuf, 480);//写一整行，显存地址自动递增
	}
}

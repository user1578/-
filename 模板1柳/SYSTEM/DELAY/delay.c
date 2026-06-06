#include "delay.h"

//===================================================
//函数名称：void delay_ms(uint xms)
//函数功能：延时xms 毫秒       12MHZ
//入口参数：xms
//出口参数：无
//===================================================
void delay_ms(uint xms)		//@12.000MHz
{
	unsigned char i, j;
	while(xms--)
	{
		i = 12;
		j = 169;
		do
		{
			while (--j);
		} while (--i);
	 }
}

//===================================================
//函数名称：void delay_us(uint xus)
//函数功能：延时xus 微秒       12MHZ
//入口参数：xms
//出口参数：无
//===================================================
void delay_us(uint xus)		//@12.000MHz
{
	while(xus--)
	{
		_nop_();
		_nop_();
		_nop_();
		_nop_();
	 }
}

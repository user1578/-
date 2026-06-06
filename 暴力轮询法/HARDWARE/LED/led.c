#include "led.h"

//===================================================
//函数名称：void led(uchar * temp,uchar i)
//函数功能：led显示
//入口参数：temp(led显示数组首地址)  index(数组索引号)
//出口参数：无
//===================================================
void led(uchar * LED,uchar pos)
{
	static uchar temp=0xff;
	if(LED[pos])
		temp &= ~(0x01<<pos);
	else
		temp |= 0x01<<pos;		
	P0=temp;
	hc573(4);
}

void relay(state_relay)
{
	uchar temp;
	if(state_relay)
		temp |= 0x10;
	else
		temp &= ~0x10;
	P0=temp;
	hc573(5);
}

void beep(state_beep)
{
	uchar temp;
	if(state_beep)
		temp |= 0x40;
	else
		temp &= ~0x40;
	P0=temp;
	hc573(5);
}
#include "u.h"

sbit TX = P1^0;
sbit RX = P1^1;

void u_init()
{
	CMOD = 0x00;
	CL = 0xf3;
	CH = 0xff;
	CF = 0;
	CR = 0;
}
void Delay10us(void)	//@12.000MHz
{
	unsigned char data i;

	i = 27;
	while (--i);
}

uchar u_read()
{
	uint wave;
	
	TX = 0;         // 确保初始为低
	TX = 1;         // 拉高
	Delay10us();    // 至少 10us
	TX = 0;         // 拉低，此时模块内部开始发射声波
	
	while(!RX);
	CL = CH =0;
	CR = 1;
	while(!CF && RX);
	CR = 0;
	if(CF)
	{
		wave = 255;
		CF = 0;
	}
	else 
		wave = (CH<<8|CL)*0.017;
	return wave;
}
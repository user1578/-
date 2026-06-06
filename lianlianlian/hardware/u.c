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
void Delay12us(void)	//@12.000MHz
{
	unsigned char data i;

	i = 33;
	while (--i);
}
uchar u_read()
{
	uint wave;
	TX = 0;
	TX = 1;
	Delay12us();
	TX = 0;
	while(!RX);
	CH = CL =0;
	CR = 1;
	while(!CF&&RX);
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
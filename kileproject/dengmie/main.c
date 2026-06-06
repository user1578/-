#include <REGX52.H>

void Init(void)
{
	P2=0x80;
	P0=0xFF;

	P2=0xA0;
	P0=0X00;

	P2=0XC0;
	P0=0XFF;
	P2=0XE0;
}

void main(void)
{
	Init();
	
}




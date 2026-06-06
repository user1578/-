#include <REGX52.H>
#include <intrins.h>

#define uint unsigned int
#define uchar unsigned char

void Delay(uint xms)	//@12.000MHz
{
	for( ; xms > 0;xms--)
	{
		 unsigned char data i, j;
		i = 12;
		j = 169;
		do
		{
			while (--j);
		} while (--i);
	}
}
void init()
{
	P2 = P2 &0x1f|0xA0;
	P0 = 0x00;
	P2 = P2&0x1f;
	P2 = P2 & 0x1f|0x80;
	P0 = 0xff;
	P2 = P2 & 0x1f;
}

void main()
{
	uchar ucled= 0xfe; 
	init();
	while(1)
	{
		P2 = P2 & 0x1f|0x80;
		P0 = ucled ;
		P2 = P2 & 0x1f;
		Delay(500);
		
		ucled= _crol_(ucled,1);
	}
}

#include <REGX52.H>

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

void led()
{
	P2 = P2 & 0X1F | 0X80;
	P0 = P0 << 1;
	P2 = P2 & 0X1F;
	Delay(500);
}
void init()
{
	P2 = P2 & 0X1F | 0X80;
	P0 = 0XFF;
	P2 = P2& 0X1F;
}
void main()
{
	init();
	while(1)
	{
		led();
	}
}

#include <REGX52.H>

#define uint unsigned int
#define uchar unsigned char
	

void Delay(unsigned int xms)	//@12.000MHz
{
	unsigned char data i, j;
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

void led()
{
	P2 = P2 & 0X1F | 0X80;
	P0 = 0XFF;
	Delay(500);
	
	P0 = 0X00;
	Delay(500);
	P2 = P2 & 0X1F;
}
void main()
{
	while(1)
	{
		led();
	}
}
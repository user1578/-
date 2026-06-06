#include <REGX52.H>

void main()
{
	P2 = P2 & 0x1F | 0x80;
	P0 = 0xFE;
	P2 = P2 & 0x1F;
	while(1)
	{
	
	}
}

#include "led.h"

uchar temp1=0xff;
uchar temp2 = 0x00;

void led(uchar * LED,uchar pos)
{	
	if(LED[pos])	
		temp1 &= ~(0x01<<pos);	
	else	
		temp1 |= 0x01<<pos;		
	P0=temp1;	
	hc573(4);
}

void relay(state_relay)
{	
	if(state_relay)	
		temp2 |= 0x10;
	else	
		temp2 &= ~0x10;
	P0=temp2;	
hc573(5);
}

void beep(state_beep)
{	
		if(state_beep)	
		temp2 |= 0x40;	
	else	
		temp2 &= ~0x40;
	P0=temp2;	
	hc573(5);
}
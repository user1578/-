#include "led.h"

 uchar temp_hc573led = 0xff;
 uchar temp_hc5 = 0x00;

void led(uchar*LED,uchar pos)
{

	if(LED[pos])
		temp_hc573led &= ~(0x01<<pos);
	else
		temp_hc573led |= (0x01<<pos);
	P0 = temp_hc573led;
	hc573(4);
}
void relay(state_relay)
{
	if(state_relay)
		temp_hc5 |= 0x10;
	else
		temp_hc5 &= ~0x10;
	P0 = temp_hc5;
	hc573(5);
}
void beep(state_beep)
{
	if(state_beep)
		temp_hc5 |= 0x40;
	else
		temp_hc5 &= ~0x40;
	P0 = temp_hc5;
	hc573(5);
}
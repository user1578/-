#include "led.h"

uchar led_te = 0xff;
uchar rb_te = 0x00;

void led(uchar*LED,uchar pos)
{
	if(LED[pos])
		led_te &= ~(0x01<<pos);
	else
		led_te |= (0x01<<pos);
	P0 = led_te;
	hc573(4);
}
void relay(relay_state)
{
	if(relay_state)
		rb_te |= 0x10;
	else
		rb_te &= ~0x10;
	P0 = rb_te;
	hc573(5);
}
void beep(beep_state)
{
	if(beep_state)
		rb_te |= 0x40;
	else
		rb_te &= ~0x40;
	P0 = rb_te;
	hc573(5);
}
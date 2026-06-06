#include "timer.h"

unsigned long system_ms;
uint fre;
uint count;
uint display_dly,collect_dly;
uchar pos;
uchar key_dly;
uchar beep_stste;
uchar relay_beep;
uchar key_val,key_old,key_down,key_up;

void Timer0_Init(void)		//100微秒@12.000MHz
{
	TMOD &= 0xF0;			//设置定时器模式
	TMOD |= 0x05;
	TL0 = 0;				//设置定时初始值
	TH0 = 0;				//设置定时初始值
	TF0 = 0;				//清除TF0标志
	TR0 = 1;				//定时器0开始计时
	ET0 = 1;
}
void Timer1_Init(void)		//1毫秒@12.000MHz
{
	AUXR &= 0xBF;			//定时器时钟12T模式
	TMOD &= 0x0F;			//设置定时器模式
	TL1 = 0x18;				//设置定时初始值
	TH1 = 0xFC;				//设置定时初始值
	TF1 = 0;				//清除TF1标志
	TR1 = 1;				//定时器1开始计时
	ET1 = 1;
}
void timer0() interrupt 1
{

}
void timer1() interrupt 3
{
	if(++count == 1000)
	{
		fre = TH0<<8|TL0;
		TH0 = TL0 = 0;
		count = 0;
	}
system_ms++;
display_dly++;
collect_dly++;
if( ++pos == 8) pos = 0;
smg(SMG,dot,pos);
led(LED,pos);
key_dly++;
beep(beep_stste);
relay(relay_beep);
}
#include "timer.h"

unsigned long systick_ms;//在定时器里每 1ms 加 1 的变量,可以用来写流水灯，闪烁什么的

uint fre;         //频率变量
uint count;       //1s计时

uchar Key_Val,Key_Down,Key_Old,Key_Up;//按键专用变量
uchar key_dly;//按键消抖

uchar state_relay;//继电器控制
uchar state_beep;//继电器控制
uchar pos;       //数码管led扫描

uint display_dly,collect_dly; //显示调度，采集调度

//void Timer0Init(void)		//100微秒@12.000MHz用了下面的，就不要用上面的
//{
//	AUXR &= 0x7F;		//定时器时钟12T模式
//	TMOD &= 0xF0;		//设置定时器模式
//	TL0 = 0x9C;		//设置定时初值
//	TH0 = 0xFF;		//设置定时初值
//	TF0 = 0;		//清除TF0标志
//	TR0 = 1;		//定时器0开始计时
//	ET0 = 1;
//}

void Timer1Init(void)		//1毫秒@12.000MHz
{
	AUXR &= 0xBF;		//定时器时钟12T模式
	TMOD &= 0x0F;		//设置定时器模式
	TL1 = 0x18;		//设置定时初值
	TH1 = 0xFC;		//设置定时初值
	TF1 = 0;		//清除TF1标志
	TR1 = 1;		//定时器1开始计时
	ET1 = 1;
}
void Timer0Init_Count(void)
{
    TMOD &= 0xF0;   
    TMOD |= 0x05;   // 设置定时器0为16位计数模式 (C/T=1)
    TL0 = 0;        
    TH0 = 0; 
		TF0 = 0;
    TR0 = 1;        // 开始计数
    ET0 = 1;        // 【重要】关闭定时器0中断，我们只读值，不进中断
}
void timer0()  interrupt 1
{

}

void timer1()  interrupt 3
{
 if(++count == 1000) // 1秒到
{
		fre = (TH0 << 8) | TL0; // 合并高八位和低八位
		TH0 = TL0 = 0;        //初始值归零      
		count = 0;
	}
	key_dly++;
  systick_ms++;
  display_dly++;//显示
  collect_dly++;//采集
	smg(SMG,dot,pos);//数码管
	led(LED,pos);//led
	if(++pos == 8) pos = 0;//数码管显示专用
	relay(state_relay);
	beep(state_beep);
}

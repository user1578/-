#ifndef  __TIMER_H
#define __TIMER_H

#include "sys.h"
#include "SMG.h"
#include "led.h"

extern uchar Key_Val,Key_Down,Key_Old,Key_Up;//按键专用变量
extern uchar key_dly;//按键消抖

extern unsigned long systick_ms;
extern uint display_dly,collect_dly;
extern uint fre;
extern uchar state_relay;
extern uchar state_beep;

extern uchar SMG[];
extern uchar dot[];
extern uchar LED[];

void Timer0Init(void);
void Timer0Init_Count(void);
void Timer1Init(void);
	
#endif

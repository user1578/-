#ifndef __TIMER_H
#define __TIMER_H	

#include "sys.h"
#include "SMG.h"
#include "led.h"
void Timer0Init(void);
void Timer0Init_Count(void);
void Timer1Init(void)	;
extern unsigned long systick_ms;
extern uchar key_dly;
extern uint display_dly,collect_dly;
extern uint fre;
extern uchar state_relay;
extern uchar SMG[];
extern uchar dot[];
extern uchar LED[];
#endif
#ifndef  __TIMER_H
#define __TIMER_H

#include "sys.h"
#include "smg.h"
#include "led.h"

void Timer0_Init(void);
void Timer1_Init(void);

extern unsigned long system_ms;
extern uint fre;
extern uchar key_val,key_old,key_down,key_up;
extern uchar key_dly;
extern uchar pos;
extern uchar state_beep;
extern uchar state_relay;
extern uint collect_dly,display_dly;

extern uchar LED[];
extern uchar SMG[];
extern uchar dot[];

#endif

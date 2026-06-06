#ifndef  __TIMER_H
#define __TIMER_H

#include "sys.h"
#include "led.h"
#include "smg.h"


extern unsigned long system_ms;
extern uint fre;
extern uint display_dly,collect_dly;
extern uchar pos;
extern uchar key_dly;
extern uchar beep_stste;
extern uchar relay_beep;
extern uchar key_val,key_old,key_down,key_up;

extern uchar LED[];
extern uchar dot[];
extern uchar SMG[];

#endif

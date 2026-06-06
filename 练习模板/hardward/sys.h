#ifndef  __SYS_H
#define __SYS_H

#define uint unsigned int
#define uchar unsigned char
	
#include <STC15F2K60S2.H>
#include "intrins.h"
#include "stdio.h"//串口要用到里面的函数

void hc573(uchar channel);
void system_init();

#endif



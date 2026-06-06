#include "led.h"

//===================================================
//函数名称：void led(uchar * temp,uchar i)
//函数功能：led显示
//入口参数：temp(led显示数组首地址)  index(数组索引号)
//出口参数：无
//===================================================
void led(uchar * temp,uchar index)
{
	P0 = temp[index];
	hc573(4);
}
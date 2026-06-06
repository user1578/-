#include "SMG.h"

code uchar segment[]={                       //标准字库共阴数码管
//   0    1    2    3    4    5    6    7    8    9    A    B    C    D    E    F
    0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F,0x00};

//===================================================
//函数名称：void SMG(uchar seg,pos,dot)
//函数功能：数码管显示
//入口参数：pos(位)   seg(段)    dot(小数点)
//出口参数：无
//===================================================
void smg(uchar * temp,uchar *dot,uchar pos)
{
	P0=0xff;
	hc573(7);
	P0=0x01<<pos;
	hc573(6);
	if(dot[pos]==0)
		P0=~segment[temp[pos]];   
	else
		P0=(~segment[temp[pos]]) & 0x7f;
	hc573(7);
}

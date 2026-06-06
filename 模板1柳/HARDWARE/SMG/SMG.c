#include "SMG.h"

code uchar segment[]={                       //标准字库
//   0    1    2    3    4    5    6    7    8    9    A    B    C    D    E    F
    0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F,0x00};

//===================================================
//函数名称：void SMG(uchar seg,pos,dot)
//函数功能：数码管显示
//入口参数：pos(位)   seg(段)    dot(小数点)
//出口参数：无
//===================================================
void SMG(uchar seg,pos,dot)
{
	P0 = 0xff;
	hc573(7);
	P0 = 0x01 << (pos - 1);
	hc573(6);
	if(dot == 0)
	  P0 = ~segment[seg];
	else 
		P0 = (~segment[seg]) & 0x7f;
	hc573(7);
	delay_ms(1);
}	

//===================================================
//函数名称：void display(uchar * temp,uchar * dot)
//函数功能：数码管动态显示
//入口参数：temp(段码索引数组的首地址)  dot(小数点数组的首地址)
//出口参数：无
//===================================================
void display(uchar * temp,uchar * dot)
{
	SMG(temp[0],1,dot[0]);
	SMG(temp[1],2,dot[1]);
	SMG(temp[2],3,dot[2]);
	SMG(temp[3],4,dot[3]);
	SMG(temp[4],5,dot[4]);
	SMG(temp[5],6,dot[5]);
	SMG(temp[6],7,dot[6]);
	SMG(temp[7],8,dot[7]);
}
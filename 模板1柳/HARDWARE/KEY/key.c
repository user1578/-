#include "key.h"

uchar key_up = 1;    //按键松手标志位

//===================================================
//函数名称：uchar key_scan1()
//函数功能：独立按键扫描
//入口参数：无
//出口参数：键值
//===================================================
uchar key_scan1()
{
	if(key_up == 1 && (P30 == 0 || P31 == 0 || P32 == 0 || P33 == 0))
	{
		key_up = 0;
		delay_ms(20);
		if(P30 == 0)          return 1;
		else if(P31 == 0)     return 2;
		else if(P32 == 0)     return 3;
		else if(P33 == 0)     return 4;
	}
	else if(P30 == 1 && P31 == 1 && P32 == 1 && P33 == 1)
		key_up = 1;
	return 0;	
}

//===================================================
//函数名称：uchar key_scan2()
//函数功能：矩阵按键扫描
//入口参数：无
//出口参数：键值
//===================================================
uchar key_scan2()
{
	uchar key;
	P44 = P42 = P35 = P34 = 1;
	P30 = P31 = P32 = P33 = 0;
	if(key_up == 1 &&(P44 == 0 || P42 == 0 || P35 == 0 || P34 == 0))
	{
		delay_ms(20);
		if(P44 == 0)       key = 1;
		else if(P42 == 0)  key = 2;
		else if(P35 == 0)  key = 3;
		else if(P34 == 0)  key = 4;
		else               return 0;
			P44 = P42 = P35 = P34 = 0;
	    P30 = P31 = P32 = P33 = 1;
		  key_up = 0;
		  if(P30 == 0)       return key;
		  else if(P31 == 0)  return key + 4;
		  else if(P32 == 0)  return key + 8;
		  else if(P33 == 0)  return key + 12;
	}
	else if(P44 == 1 && P42 == 1 && P35 == 1 && P34 == 1)
		key_up = 1;
	return 0;
}
#include "key.h"

uchar keyscan1()//uchar类型，还有记得是33对应s4，32-s5，31-s6，30-s7，从上到下竖着下来
{
	uchar key = 0;//这里要赋值为0
	P44 =0; P42 = 1; P35 = 1; //P34 = 1;//这个顺序也要注意
	if(P33 == 0)	key = 4;
	if(P32 == 0)	key = 5;
	if(P31 == 0)	key = 6;
	if(P30 == 0)	key = 7;
	P44 = 1; P42 = 0; P35 = 1; //P34 = 1;//因为P34要输出ne555
	if(P33 == 0)	key = 8;
	if(P32 == 0)	key = 9;
	if(P31 == 0)	key = 10;
	if(P30 == 0)	key = 11;
	P44 = 1; P42 = 1; P35 = 0;// P34 = 1;
	if(P33 == 0)	key = 12;
	if(P32 == 0)	key = 13;
	if(P31 == 0)	key = 14;
	if(P30 == 0)	key = 15;
//	P44 = 1; P42 = 1; P35 = 1; P34 = 0;
//	if(P33 == 0)	key = 16;
//	if(P32 == 0)	key = 17;
//	if(P31 == 0)	key = 18;
//	if(P30 == 0)	key = 19;
	P3 = 0xff;
	return key;
}
//uchar keyscan2()//独立
//{
//    unsigned char temp = 0;
//    if(P33 == 0) temp = 4;
//    if(P32 == 0) temp = 5;
//    if(P31 == 0) temp = 6;
//    if(P30 == 0) temp = 7;
//    return temp;
//}
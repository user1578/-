#include "smg.h"

code uchar segment[] =
{
0xc0, //0
0xf9, //1
0xa4, //2
0xb0, //3
0x99, //4
0x92, //5
0x82, //6
0xf8, //7
0x80, //8
0x90, //9
0xff,//灭
0xbf,// -
0x88, //A
0x83, //b
0xc6, //C
0xa1, //d
0x86, //E
0x8e //F
};
void smg(uchar *temp,uchar *dot,uchar pos)
{	
    P0 = 0xff;	
    hc573(7);	
	
    P0 = 0x01 << pos;
    hc573(6);	
	
    if(temp[pos] < 17) //这里是限制了数码管最多扫几位数，所以要注意数组里数的个数
    {
        if(dot[pos] == 0)	
            P0 = segment[temp[pos]];  
        else	
            P0 = segment[temp[pos]] & 0x7f; // 显示小数点
    }
    
    hc573(7);
}
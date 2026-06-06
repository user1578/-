#include "chuan.h"

uchar chuan_Rxindex;
uchar chuan_Rxbuf[20];//接收数据的数组	main里有Txbuf是发送数据数组


void Uart1_Init(void)	//9600bps@12.000MHz 	isp串口波特率弄的波特率选了9600的，然后定时器2，1T，串口1
{
	SCON = 0x50;		//8位数据,可变波特率
	AUXR |= 0x01;		//串口1选择定时器2为波特率发生器
	AUXR |= 0x04;		//定时器时钟1T模式
	T2L = 0xC7;			//设置定时初始值
	T2H = 0xFE;			//设置定时初始值
	AUXR |= 0x10;		//定时器2开始计时
	ES = 1;//自己加上
}
void chuan_send(uchar *str)//发送函数，里面是指针类型变量，要来发送地址的
{
	while(*str != '\0')//判断里面是不是0，不是0就发数据
	{
		SBUF = *str;		//传数据过去
		while(TI == 0); //等待发送完成
		TI = 0;
		str++;//地址加1
	}
}
void chuan0() interrupt 4//接收完成 触发中断服务函数
{
	if(RI)
	{
 		chuan_Rxbuf[chuan_Rxindex++] = SBUF;//接收完以后里面的值加一
		RI = 0;
	}
}
char putchar(char ch)//因为要用到prindf函数，所以要改一下,是把要传的数据传进来
{
		SBUF = ch;		//传数据过去
		while(TI == 0);//等待发送完成
		TI = 0;				//发送完标志位置0
		return ch;
}
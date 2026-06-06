#include "sys.h"
#include "led.h"
#include "SMG.h"
#include "key.h"
#include "timer.h"
#include "onewire.h"
#include "iic.h"
#include "ds1302.h"

/******************************************变量区******************************************************/
uchar SMG[] = {10,10,10,10,10,10,10,10};        //数码管段码
uchar dot[] = {0,0,0,0,0,0,0,0};								//数码管小数点显示
uchar LED[] = {0xff};														//led显示							
uchar position;																	//led移位变量
uchar temp;			


/******************************************函数区******************************************************/

//led处理函数
void led_pro()
{
	led(LED,0);
}

//数码管数据处理函数
void smg_pro()
{
	SMG[0] = 10;
	SMG[1] = 10;
	SMG[2] = 10;
	SMG[3] = 10;
	SMG[4] = 10;
	SMG[5] = 10;
	SMG[6] = 10;
	SMG[7] = 10;
	display(SMG,dot);
}

//键值处理函数
void key_pro()
{
	uchar key;
	key = key_scan1();
	switch (key)
		{
			case 1:  
				break;
			case 2:  
				break;
			case 3: 
				break;
			case 4:  
				break;
		}
}

void main()
{
	system_init();
	Timer1Init();
	EA = 1;
	while(1)
	{
		led_pro();
		key_pro();
		smg_pro();
	}
}
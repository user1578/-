#include "sys.h"
#include "led.h"
#include "SMG.h"
#include "key.h"
#include "timer.h"
#include "onewire.h"
#include "iic.h"
#include "ds1302.h"
#include "uart.h"
/******************************************变量区******************************************************/
uchar SMG[] = {10,10,10,10,10,10,10,10};        //数码管段码
uchar dot[] = {0,0,0,0,0,0,0,0};								//数码管小数点显示
uchar LED[] = {0,0,0,0,0,0,0,0};								//led显示							
uchar num;	
uint temp;   //温度变量
uchar distance; //距离变量
//uchar Time[3]; //时间变量
uchar adc;     //ADC值
uchar dat;     //EEPROM值
uchar display_state = 6,collect_state = 6;  //显示状态与采集状态
/******************************************函数区******************************************************/



//显示任务
void display_task()
{
	/*LED任务*/
		if(display_dly<500)return;
		display_dly = 0;	
		LED[0] = 0;
		LED[1] = 1;
		LED[2] = 0;
		LED[3] = 1;
		LED[4] = 0;
		LED[5] = 1;
		LED[6] = 0;
		LED[7] = 1;
		
	
	/*数码管任务*/
		switch(display_state)
		{
			case 0:        /*温度显示*/
				SMG[0] = 10;
				SMG[1] = 10;
				SMG[2] = 10;
				SMG[3] = 10;
				SMG[4] = 10;
				SMG[5] = 10;
				SMG[6] = temp/10;
				SMG[7] = temp%10;
				break;
			case 1:      /*距离显示*/
				SMG[0] = 10;
				SMG[1] = 10;
				SMG[2] = 10;
				SMG[3] = 10;
				SMG[4] = 10;
				SMG[5] = distance/100;
				SMG[6] = distance%100/10;
				SMG[7] = distance%10;
				break;
			case 2:    /*时间显示*/
				SMG[0] = Time[2]/16;
				SMG[1] = Time[2]%16;
				SMG[2] = 10;
				SMG[3] = Time[1]/16;
				SMG[4] = Time[1]%16;
				SMG[5] = 10;
				SMG[6] = Time[0]/16;
				SMG[7] = Time[0]%16;
				break;
			case 3:    /*ADC显示*/
				SMG[0] = 10;
				SMG[1] = 10;
				SMG[2] = 10;
				SMG[3] = 10;
				SMG[4] = 10;
				SMG[5] = adc/100;
				SMG[6] = adc%100/10;
				SMG[7] = adc%10;
				break;
			case 4:    /*EEPROM显示*/
				SMG[0] = 10;
				SMG[1] = 10;
				SMG[2] = 10;
				SMG[3] = 10;
				SMG[4] = 10;
				SMG[5] = dat/100;
				SMG[6] = dat%100/10;
				SMG[7] = dat%10;
				break;
			case 5:    /*频率显示*/
				SMG[0] = 10;
				SMG[1] = 10;
				SMG[2] = 10;
				SMG[3] = fre/10000;
				SMG[4] = fre/1000%10;
				SMG[5] = fre/100%10;
				SMG[6] = fre/10%10;
				SMG[7] = fre%10;
				break;
				case 6:    /*键值显示*/
				SMG[0] = 10;
				SMG[1] = 10;
				SMG[2] = 10;
				SMG[3] = 10;
				SMG[4] = 10;
				SMG[5] = 10;
				SMG[6] = num/10;
				SMG[7] = num%10;
				break;
		}
}
//采集任务
void collect_task()
{
		if(collect_dly<500)return;
		collect_dly = 0;	
		switch(collect_state)
		{
			case 0:      //温度采集
			temp = rd_temperature(0);
			printf("温度是：%d°\r\n",(uint)temp);
			break;
			case 1:   //距离采集
			distance = read_distance();
			printf("距离是：%dcm\r\n",(uint)distance);
			break;
			case 2:   //时间采集
			ds1302_read();
			printf("时间是：%d:%d:%d\r\n",(uint)(SMG[0]*10+SMG[1]),(uint)(SMG[3]*10+SMG[4]),(uint)(SMG[6]*10+SMG[7]));
			break;
			case 3:   //AD采集
			adc = PCF8591_Read(0x01);
			printf("ADC值是：%d\r\n",(uint)adc);
			break;
			case 4:   //EEPROM采集
			dat = AT24C02_Read(0x01);
			printf("存储值是：%d\r\n",(uint)dat);
			break;
			case 5:   //频率采集
			printf("频率是：%fHZ\r\n",(float)fre);
			break;
			case 6:   //键值采集
			printf("键值是：%d\r\n",(uint)num);
			break;
		}
}

//按键处理任务
void key_task()
{
		uchar key;
		if(key_dly<10)return;
		key_dly = 0;
		key = key_scan1();
		switch (key)
		{
			case 1:  num++;
				break;
			case 2:  num--;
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
		Timer0Init_Count();    //频率计数初始化
		Timer1Init();
	  UartInit();
		ds1302_init();
		EA = 1;
		AT24C02_Write(1,123);
		while(1)
		{
			key_task();
			display_task();
			collect_task();
		}
}
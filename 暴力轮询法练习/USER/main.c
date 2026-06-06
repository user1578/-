#include "sys.h"
#include "led.h"
#include "SMG.h"
#include "key.h"
#include "timer.h"
#include "onewire.h"
#include "iic.h"
#include "ds1302.h"
#include "uart.h"
void PCF8591_DAC(dac_out);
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

float temp_real = 0;    // 实时温度(℃，保留两位小数)
 uchar param_temp = 25;   // 温度参数(整数，初始25℃)
 uchar param_temp_buf = 25; // 温度参数缓存（退出参数界面生效）
 uchar mode = 0;          // 0:模式1 1:模式2
 float dac_out = 0;       // DAC输出电压(V)
/******************************************函数区******************************************************/



//显示任务
void display_task()
{
	unsigned int temp_int;
	unsigned int dac_int;
	/*LED任务*/
		if(display_dly<500)return;
		display_dly = 0;	
		LED[0] = 0;
		LED[1] = 0;
		LED[2] = 0;
		LED[3] = 0;
		LED[4] = 0;
		LED[5] = 0;
		LED[6] = 0;
		LED[7] = 0;
		
	
	/*数码管任务*/
//		switch(display_state)
//		{
//			case 0:        /*温度显示*/
//				SMG[0] = 10;
//				SMG[1] = 10;
//				SMG[2] = 10;
//				SMG[3] = 10;
//				SMG[4] = 10;
//				SMG[5] = 10;
//				SMG[6] = temp/10;
//				SMG[7] = temp%10;
//				break;
//			case 1:      /*距离显示*/
//				SMG[0] = 10;
//				SMG[1] = 10;
//				SMG[2] = 10;
//				SMG[3] = 10;
//				SMG[4] = 10;
//				SMG[5] = distance/100;
//				SMG[6] = distance%100/10;
//				SMG[7] = distance%10;
//				break;
//			case 2:    /*时间显示*/
//				SMG[0] = Time[2]/16;
//				SMG[1] = Time[2]%16;
//				SMG[2] = 10;
//				SMG[3] = Time[1]/16;
//				SMG[4] = Time[1]%16;
//				SMG[5] = 10;
//				SMG[6] = Time[0]/16;
//				SMG[7] = Time[0]%16;
//				break;
//			case 3:    /*ADC显示*/
//				SMG[0] = 10;
//				SMG[1] = 10;
//				SMG[2] = 10;
//				SMG[3] = 10;
//				SMG[4] = 10;
//				SMG[5] = adc/100;
//				SMG[6] = adc%100/10;
//				SMG[7] = adc%10;
//				break;
//			case 4:    /*EEPROM显示*/
//				SMG[0] = 10;
//				SMG[1] = 10;
//				SMG[2] = 10;
//				SMG[3] = 10;
//				SMG[4] = 10;
//				SMG[5] = dat/100;
//				SMG[6] = dat%100/10;
//				SMG[7] = dat%10;
//				break;
//			case 5:    /*频率显示*/
//				SMG[0] = 10;
//				SMG[1] = 10;
//				SMG[2] = 10;
//				SMG[3] = fre/10000;
//				SMG[4] = fre/1000%10;
//				SMG[5] = fre/100%10;
//				SMG[6] = fre/10%10;
//				SMG[7] = fre%10;
//				break;
//				case 6:    /*键值显示*/
//				SMG[0] = 10;
//				SMG[1] = 10;
//				SMG[2] = 10;
//				SMG[3] = 10;
//				SMG[4] = 10;
//				SMG[5] = 10;
//				SMG[6] = num/10;
//				SMG[7] = num%10;
//				break;
	switch(display_state)
     {
         case 0: { // 温度显示界面：C + 温度值(保留两位小数)
             SMG[0] = 12; // 'C'
             SMG[1] = 10; // 熄灭
             SMG[2] = 10; // 熄灭
             SMG[3] = 10; // 熄灭
            temp_int = (unsigned int)(temp_real * 100); // 24.25 → 2425
             SMG[4] = temp_int / 1000;    // 十位
             SMG[5] = temp_int / 100 % 10;// 个位
             SMG[6] = temp_int / 10 % 10; // 小数第一位
             SMG[7] = temp_int % 10;     // 小数第二位
             dot[5] = 1; // 小数点在SMG[5]后
             break;
         }
         case 1: { // 参数设置界面：P + 参数值(整数)
             SMG[0] = 15; // 'P'
             SMG[1] = 10; // 熄灭
             SMG[2] = 10; // 熄灭
             SMG[3] = 10; // 熄灭
             SMG[4] = 10; // 熄灭
             SMG[5] = 10; // 熄灭
             SMG[6] = param_temp / 10; // 参数十位
             SMG[7] = param_temp % 10; // 参数个位
             dot[5] = 0; // 无小数点
             break;
         }
         case 2: { // DAC输出界面：R + 电压值(保留两位小数)
             SMG[0] = 20; // 'R'
             SMG[1] = 10; // 熄灭
             SMG[2] = 10; // 熄灭
             SMG[3] = 10; // 熄灭
             dac_int = (unsigned int)(dac_out * 100); // 3.25 → 325
             SMG[4] = dac_int / 100;    // 整数部分
             SMG[5] = dac_int / 10 % 10;// 小数第一位
             SMG[6] = dac_int % 10;     // 小数第二位
             SMG[7] = 21; // 'S'（可选，题目没要求可省略）
             dot[4] = 1; // 小数点在SMG[4]后
             break;
		}
}
		 }
//采集任务
void collect_task()
{
		if(collect_dly<500)return;
		collect_dly = 0;	
//		switch(collect_state)
//		{
//			case 0:      //温度采集
//			temp = rd_temperature(0);
//			printf("温度是：%d°\r\n",(uint)temp);
//			break;
//			case 1:   //距离采集
//			distance = read_distance();
//			printf("距离是：%dcm\r\n",(uint)distance);
//			break;
//			case 2:   //时间采集
//			ds1302_read();
//			printf("时间是：%d:%d:%d\r\n",(uint)(SMG[0]*10+SMG[1]),(uint)(SMG[3]*10+SMG[4]),(uint)(SMG[6]*10+SMG[7]));
//			break;
//			case 3:   //AD采集
//			adc = PCF8591_Read(0x01);
//			printf("ADC值是：%d\r\n",(uint)adc);
//			break;
//			case 4:   //EEPROM采集
//			dat = AT24C02_Read(0x01);
//			printf("存储值是：%d\r\n",(uint)dat);
//			break;
//			case 5:   //频率采集
//			printf("频率是：%fHZ\r\n",(float)fre);
//			break;
//			case 6:   //键值采集
//			printf("键值是：%d\r\n",(uint)num);
//			break;
//		}
temp_real = rd_temperature(0); // 你的温度读取函数，返回float类型
     // DAC输出计算
     if(mode == 0) { // 模式1：温度 < 参数→0V，否则→5V
         if(temp_real < param_temp_buf)
             dac_out = 0.0;
         else
             dac_out = 5.0;
     } else { // 模式2：按折线输出
         if(temp_real < 20)
             dac_out = 1.0;
         else if(temp_real < 40)
             dac_out = 1.0 + (temp_real - 20) * (3.0 / 20.0); // 1V→4V
         else
             dac_out = 4.0;
     }
     // DAC输出(PCF8591)
     PCF8591_DAC(dac_out); // 你的DAC输出函数，将电压转成0-255输出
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
		case 4: // S4: 切换界面
             display_state = (display_state + 1) % 3;
             // 退出参数界面时，参数生效
             if(display_state != 1)
                 param_temp_buf = param_temp;
             break;
         case 5: // S5: 切换模式
             mode = !mode;
             break;
         case 8: // S8: 参数界面-减1（仅在参数界面有效）
             if(display_state == 1 && param_temp > 0)
                 param_temp--;
             break;
         case 9: // S9: 参数界面-加1（仅在参数界面有效）
             if(display_state == 1 && param_temp < 99)
                 param_temp++;
             break;
		}
}

//void main()
//{
//		system_init();
//		Timer0Init_Count();    //频率计数初始化
//		Timer1Init();
//	  UartInit();
//		ds1302_init();
//		EA = 1;
//		AT24C02_Write(1,123);
//		while(1)
//		{
//			key_task();
//			display_task();
//			collect_task();
//		}
//}
void main()
 {
     system_init();
     Timer1Init();
     UartInit();
     ds18b20_init();
     PCF8591_Init();
     EA = 1;
     // 初始状态
     display_state = 0; // 温度显示界面
     mode = 0;          // 模式1
     param_temp = 25;   // 温度参数25℃
     param_temp_buf = 25;
     while(1)
     {
         key_task();
         display_task();
         collect_task();
     }
 }
#include "onewire.h"
#include "iic.h"
#include "ds1302.h"
#include "sys.h"
#include "key.h"
#include "led.h"
#include "smg.h"
#include "timer.h"



uchar SMG[] = {10,10,10,10,10,10,10,10};//数码管
uchar dot[] = {0,0,0,0,0,0,0,0};//小数点
uchar LED[] = {0,0,0,0,0,0,0,0};	//led
uint temp;   //温度变量
uchar dat;		//存储器
//uchar num;		//键值
uchar Time[]; //时间变量
uchar adc;     //ADC值
uchar num = 123;

uchar display_state = 1,collect_state = 1;  //显示状态与采集状态

//显示任务
void display_task()
{
	/*LED任务*/
		printf("你好呀%d",num);
	
		if(display_dly<100)return;//根据题目要求改，最好不要临界
		display_dly = 0;	
		

	/*数码管任务*/
		switch(display_state)//这个display_state等于几就执行哪个任务
		{
			case 0:        /*温度显示*/
						dot[6] = 0;//如果温度保留小数，这里显示小数点，不显示就=0
						SMG[0] = 10;//模式转换时候，如果前面显示了，后面也要灭掉去，不然会一直在
						SMG[1] = 10;
						SMG[2] = 10;
						SMG[3] = 10;
						SMG[4] = 10;
						SMG[5] = 10;
						SMG[6] = temp/10;
						SMG[7] = temp%10;
						break;

			case 1:    /*时间显示*/
						SMG[0] = Time[2]/10;
						SMG[1] = Time[2]%10;
						SMG[2] = 10;
						SMG[3] = Time[1]/10;
						SMG[4] = Time[1]%10;
						SMG[5] = 10;
						SMG[6] = Time[0]/10;
						SMG[7] = Time[0]%10;
						break;
			
			case 2:    /*ADC显示 pcf8591*/
						SMG[0] = 10;
						SMG[1] = 10;
						SMG[2] = 10;
						SMG[3] = 10;
						SMG[4] = 10;
						SMG[5] = adc/100;
						SMG[6] = adc%100/10;
						SMG[7] = adc%10;
						break;

			case 3: //  /*EEPROM显示,at24c02的*/
						if (systick_ms % 800 < 400) // 400ms 显示，400ms 熄灭，这是让数码管闪烁
						{
								SMG[6] = dat/10; 
								SMG[7] = dat%10;
						}
						else 
						{
								SMG[6] = 10; // 10 代表码表里的“灭”
								SMG[7] = 10;
						}
						break;
			
			case 4:    /*频率显示,nesss*/
						SMG[0] = 10;
						SMG[1] = 10;
						SMG[2] = 10;
						SMG[3] = fre/10000;
						SMG[4] = fre/1000%10;
						SMG[5] = fre/100%10;
						SMG[6] = fre/10%10;
						SMG[7] = fre%10;
						break;
			
			case 5:    /*键值显示*/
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

/*采集任务*/
	
void collect_task()
{
	if(collect_dly < 200) return; // 每200ms采集一次，根据题目要求该
	collect_dly = 0;    
  switch(collect_state)
		{
		case 0: // 温度采集
				temp = rd_temp(); 
		// 采集完后，变量 temp 已经更新，display_task 会自动把它显示出来
				break;
		
		case 1:   //时间采集
				ds1302_read();
				break;
		
		case 2: // AD采集
				adc = pcf8591_read(0x01);//0x01是光敏电阻，0x03是滑动变阻器
				break;
		
    case 3:   //EEPROM采集
			dat = at24c02_read(0x01);//写数据的地址
			break;
		
		case 4:   //频率采集，这个fre在timer里面定义了，fre 是在定时器中断里自动更新的，采集任务里其实不需要额外写代码。
		
			break;
	
    }
}
void Key_Pro()//按键
{
	if(key_dly < 10) return;
	key_dly = 0;//消抖
	Key_Val = keyscan2();
	Key_Down = Key_Val & (Key_Old ^ Key_Val);//捕捉按键下降沿
	Key_Up = ~Key_Val & (Key_Old ^ Key_Val);//捕捉按键上降沿，区分“短按”和“长按”。按下时记录一个时间戳（下降沿），松开时计算时间差（上升沿）
	Key_Old = Key_Val;//辅助扫描变量
	
	
			switch(Key_Down)//keyscan2() 返回值和 Key_Pro()里的 case 必须一一对应
    {
        case 4: // S4 键:
						break;
				
        case 5: // S5 键控制继电器
							state_relay = 1 - state_relay;
            break;
				
        case 6: // S6 键控制蜂鸣器
						state_beep = 1 - state_beep;
            break;
				
        case 7: //s7键：切换显示模式
							display_state++;
							if(display_state > 5) display_state = 0;
							collect_state = display_state; // 同步采集状态，也可不写，看情况来写
						break;
			
    }
}
void Delay750ms(void)	//@12.000MHz
{
	unsigned char data i, j, k;
	
	i = 35;
	j = 51;
	k = 182;
	do
	{
		do
		{
			while (--k);
		} while (--j);
	} while (--i);
}

void main() 
{
	rd_temp(); //温度
	Delay750ms();//解决上电85
	system_init();
	Timer1Init();
	Timer0Init_Count();//用于ne555
	EA = 1; 
	ds1302_write();//显示时间要把时间写上来
	at24c02_write(0x01,123);//前面意思是存储单元格选1，后面是里面的数据
	while(1) 
	{
		Key_Pro();
		display_task();
		collect_task();
	}
}
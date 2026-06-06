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


uint fre_cao = 2000;//超限参数
int fre_max = 0;//最大频率值
long fre_real =0;//真实频率测量值，也是有符号的
int fre_jiao = 0;//校准值参数,用int变量，因为是有符号数值
uchar dac;     //ADC值
bit mode_hui = 0;//回显子界面
uchar mode_can = 0;//参数子界面
uchar last_shi,last_fen,last_miao;//记录最大频率时候的时间

uchar display_state = 1;  //显示状态

//显示任务
void display_task()
{	
		if(display_dly<100)return;//根据题目要求改，最好不要临界
		display_dly = 0;	
	
	/*LED任务*/
	fre_real = fre + fre_jiao;
	

	if(fre_real <= 500)	dac = 51;//dac = 51,表示输出1v电压
	else if(fre_real>500 && fre_real<2000)	dac = ((17*fre_real)/125)-17;//必须先乘后除，利用整数运算模拟浮点运算
	else if(fre_real>= 2000)								dac = 255;//输出5v电压
	else if(fre_real < 0)										dac = 0;
	
		if(display_state == 0)
		{
			if(system_ms%400<200)			LED[0] = 1;
			else											LED[0] = 0;		
		}
		else 												LED[0] = 0;
		
		if(fre_real > fre_cao)
		{
			if(system_ms%400<200)			LED[1] = 1;
			else											LED[1] = 0;		
		}
		else if(fre_real < 0) 			LED[1] = 1;
		else												LED[1] = 0;	
		
		LED[2] = 0;
		LED[3] = 0;
		LED[4] = 0;
		LED[5] = 0;
		LED[6] = 0;
		LED[7] = 0;

	/*数码管任务*/
		switch(display_state)//这个display_state等于几就执行哪个任务
		{
			case 0:    /*频率显示,nesss ,显示五位，位次不足熄灭*/
				if(fre_real >= 0)
				{
						SMG[0] = 14;//F
						SMG[1] = 10;
						SMG[2] = 10;
						if(fre_real > 9999	)	SMG[3] = fre_real/10000;
						else								SMG[3] =  10;//最好写上else
						if(fre_real > 999	) 	SMG[4] = fre_real/1000%10;
						else								SMG[4] =  10;//最好写上else
						if(fre_real > 99	) 	SMG[5] = fre_real/100%10;
						else								SMG[5] =  10;//最好写上else
						if(fre_real > 9	) 		SMG[6] = fre_real/10%10;
						else								SMG[6] =  10;//最好写上else
						SMG[7] = fre_real%10;
				}
				else
				{
						SMG[0] = 14;//F
						SMG[1] = 10;
						SMG[2] = 10;
						SMG[3] = 10;
						SMG[4] = 10;
						SMG[5] = 10;
						SMG[6] = 18;
						SMG[7] = 18;
				}
						break;
			case 1:    /*参数界面*/
				switch(mode_can)
				{
					case 0://超限
						SMG[0] = 15;//P
						SMG[1] = 1;
						SMG[2] = 10;
						SMG[3] = 10;
						SMG[4] = fre_cao/1000;
						SMG[5] = fre_cao/100%10;
						SMG[6] = fre_cao%100/10;
						SMG[7] = fre_cao%10;
					break;
					
					case 1://校准值
						SMG[0] = 15;//P
						SMG[1] = 2;
						SMG[2] = 10;
						SMG[3] = 10;
						if(fre_jiao >= 0)	SMG[4] = 10;
						else							SMG[4] = 11;
					
						if(fre_jiao != 0)	SMG[5] = fre_jiao/100;
						else							SMG[5] = 10;
					
						if(fre_jiao != 0)	SMG[6] = fre_jiao/10%10;
						else							SMG[6] = 10;
					
						if(fre_jiao != 0) SMG[7] = fre_jiao%10;
						else							SMG[7] = 0;
					break;
					
				}
						break;
			case 2:    /*时间显示*/
						SMG[0] = Time[2]/10;
						SMG[1] = Time[2]%10;
						SMG[2] = 11;
						SMG[3] = Time[1]/10;
						SMG[4] = Time[1]%10;
						SMG[5] = 11;
						SMG[6] = Time[0]/10;
						SMG[7] = Time[0]%10;
						break;
			
			case 3:    /*回显界面*/
				if(mode_hui == 0)//最大频率值
					{
						SMG[0] = 16;//H
						SMG[1] = 14;//F
						SMG[2] = 10;
						if(fre_max > 9999	)	SMG[3] = fre_max/10000;
						else							SMG[3] =  10;//最好写上else
						if(fre_max > 999	) SMG[4] = fre_max/1000%10;
						else							SMG[4] =  10;//最好写上else
						if(fre_max > 99	) 	SMG[5] = fre_max/100%10;
						else							SMG[5] =  10;//最好写上else
						if(fre_max > 9	) 	SMG[6] = fre_max/10%10;
						else							SMG[6] =  10;//最好写上else
						SMG[7] = fre_max%10;
					}
					else if(mode_hui == 1)//最大频率值时间
					{
						SMG[0] = 16;//H
						SMG[1] = 17;//A
						SMG[2] = last_shi/10;
						SMG[3] = last_shi%10;
						SMG[4] = last_fen/10;
						SMG[5] = last_fen%10;
						SMG[6] = last_miao/10;
						SMG[7] = last_miao%10;
					}
						break;

	
			}
	}

/*采集任务*/
	
void collect_task()
{
	if(collect_dly < 200) return; // 每200ms采集一次，根据题目要求该
	collect_dly = 0;
	
	ds1302_read();//时间检测
	
	pcf8591_write(dac);//放在采集里，计算以后再写入！！！
	if(fre_max < fre_real)//频率最大值和时间
		{
			fre_max = fre_real;
			last_shi = Time[2];
			last_fen = Time[1];
			last_miao = Time[0];
		}

 }
void Key_Pro()//按键
{
	if(key_dly < 10) return;
	key_dly = 0;//消抖
	Key_Val = keyscan1();
	Key_Down = Key_Val & (Key_Old ^ Key_Val);//捕捉按键下降沿
	Key_Up = ~Key_Val & (Key_Old ^ Key_Val);//捕捉按键上降沿，区分“短按”和“长按”。按下时记录一个时间戳（下降沿），松开时计算时间差（上升沿）
	Key_Old = Key_Val;//辅助扫描变量
	
	
			switch(Key_Down)//keyscan2() 返回值和 Key_Pro()里的 case 必须一一对应
    {
        case 4: // S4 键:切换界面
							display_state++;
							if(display_state > 3)	display_state = 0;
						break;
				
        case 5: // S5 	切换子界面
							if(display_state == 1)
							{
								mode_can = !mode_can;
							}
							else if(display_state == 3)
							{
								mode_hui = !mode_hui;
							}
            break;
				
        case 8: // 
							if(mode_can == 0 && fre_cao < 9000) fre_cao +=1000;
							if(mode_can == 1 && fre_jiao < 900) fre_jiao +=100;
            break;
				
        case 9: //s9键：
							if(mode_can == 0 && fre_cao > 1000) fre_cao -=1000;
							if(mode_can == 1 && fre_jiao > -900) fre_jiao -=100;
							break;
			
    }
}
void main() 
{
	system_init();
	Timer1Init();
	Timer0Init_Count();//用于ne555
	EA = 1; 
	ds1302_write();//显示时间要把时间写上来
	while(1) 
	{
		Key_Pro();
		display_task();
		collect_task();
	}
}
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
uchar dat = 25; 		//参数显示变量
uint v_out ;//存储计算后的电压值，放大 100 倍用于数码管显示（如 325 代表 3.25V）。
uchar dac;     //存储写入 PCF8591 的 0-255 原始数值，用于控制 DA 硬件输出。
bit mode = 0;//s5控制模式切换

uchar display_state = 0,collect_state = 0;  //显示状态与采集状态

//显示任务
void display_task()
{
	/*LED任务*/
		if(display_dly<100)return; // 改为 100ms，反应会非常快
		display_dly = 0;	
	
		if(mode == 0)							LED[0] = 1;//模式1应该是mode = 0的时候
		else 											LED[0] = 0;
	
		if(display_state == 0)    LED[1] = 1; // 温度界面亮 L2	
		else 											LED[1] = 0;
	
    if(display_state == 1) 		LED[2] = 1; // 参数界面亮 L3
		else 											LED[2] = 0;
	
		if(display_state == 2) 		LED[3] = 1; // 电压界面亮 L4
		else 											LED[3] = 0;
	
		LED[4] = 0;
		LED[5] = 0;
		LED[6] = 0;
		LED[7] = 0;

	/*数码管任务*/
		switch(display_state)//这个display_state等于几就执行哪个任务
		{
			case 0:        /*温度显示*/
						dot[5] = 1;//这里显示小数点
						SMG[0] = 13;//c
						SMG[4] = temp/1000;
						SMG[5] = temp/100%10;
						SMG[6] = temp%100/10;
						SMG[7] = temp%10;
						break;

			case 1:    /*参数显示*/
						dot[5] = 0;//这里不显示小数点，所以要关了
						SMG[0] = 14;//p
						SMG[4] = 10;//前面显示了，后面也要灭掉去，不然会一直在
						SMG[5] = 10;
						SMG[6] = dat/10;
						SMG[7] = dat%10;
						break;
			
			case 2:    /*DAC显示 pcf8591*/
						dot[5] = 1;//这里显示小数点
						SMG[0] = 12;
						SMG[4] = 10;
						SMG[5] = v_out / 100;         
						SMG[6] = v_out % 100 / 10;   
						SMG[7] = v_out % 10;         
						break;
			}
	}

/*采集任务*/
	
void collect_task()
{
		float v_temp = 0;// 增加一个局部变量，专门用来算电压，不会冲突
		float t_real;       // 实际温度浮点数
		
		if(collect_dly < 200) return; // 每200ms采集一次，远小于 0.5s 要求
		collect_dly = 0;    

		temp = rd_temp(); // 温度采集,因为就这一个采集的，所以不用case
		t_real = temp / 100.0; // 转换成 25.5,t_real是指真实值
		
		if(mode == 0) // 模式 1：参数控制
			{
				if(t_real < dat) v_temp = 0.0;
				else 						 v_temp = 5.0;
			}
		else // 模式 2：分段函数
			{
				if(t_real < 20.0) 			v_temp = 1.0; 
        else if(t_real > 40.0) 	v_temp = 4.0;
        else									  v_temp = 0.15 * (t_real - 20.0) + 1.0;
			}
			// 计算显示值和 DA 值
		v_out = (uint)(v_temp * 100); // 1. 用于数码管显示的变量 (v_out 必须是 uint, 防止超过 255)
		dac = (uchar)(v_temp * 51); // 5.0V 对应 255，即 1V 对应 51,  用于写入芯片的变量 (dac 是 uchar, 0-255)

		pcf8591_write(dac);             // --- 执行 DA 输出 ---

	// 第四步：如果有其他采集任务再用 switch
				switch(collect_state)
				{
					case 2:
						// adc = pcf8591_read(0x03); 
						break;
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
		case 4: // S4 键:显示界面切换
				display_state++;
				if(display_state > 2) display_state = 0;
//						collect_state = display_state; // 同步采集状态,这里不用同步
				break;
		
		case 5: // S5 键
				mode = !mode; // 0 为模式1，1 为模式2
				break;
		
		case 8: // S8 键：参数减1
				if(display_state == 1)
				{
					if(dat > 0) dat--; // 只要大于0就减，否则不动
				}
				break;
		
		case 9: //s9 键：
					if(display_state == 1)
				{
					if(dat < 99) dat++; // 只要小于99就加，否则不动
				}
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
	rd_temp(); 
	Delay750ms();//解决上电85
	system_init();
	Timer1Init();
	EA = 1; 
	while(1) 
	{
		Key_Pro();
		display_task();
		collect_task();
	}
}
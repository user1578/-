#include "sys.h"
#include "led.h"
#include "smg.h"
#include "timer.h"
#include "onewire.h"
#include "key.h"
#include "iic.h"
#include "u.h"
//#include "ds1302.h"

uchar SMG[] = {10,10,10,10,10,10,10,10};
uchar dot[] = {0,0,0,0,0,0,0,0};
uchar LED[] = {0,0,0,0,0,0,0,0};

uint temp;//温度
uint temp_val = 32;//温度参数
uchar dac;//输出光强
uchar v_dac;//输出电压转换
uchar dengji;//光强等级
uchar yundong;//运动状态
uchar juli;//距离
uchar last2_juli;//要写两个变量才能计算差值
uchar last1_juli;//上一次距离
uchar juli_val = 40;//和距离参数
uint relay_val;//继电器吸合次数
bit mode  = 0;//参数子界面
bit last_relay_state = 0; // 记录上一次继电器的状态
uchar display_state = 0;

void display()
{
	if(display_dly < 100) return;
	display_dly = 0;
	//LED任务
		LED[4] = 0;
		LED[5] = 0;
		LED[6] = 0;
	
	if(juli_val > juli)//触发接近判定
	{
		switch(dengji)
		{
			case 1:
					LED[0] = 1;
					LED[1] = 0;
					LED[2] = 0;
					LED[3] = 0;
				break;
			case 2:
					LED[0] = 1;
					LED[1] = 1;
					LED[2] = 0;
					LED[3] = 0;
				break;
			case 3:
					LED[0] = 1;
					LED[1] = 1;
					LED[2] = 1;
					LED[3] = 0;
				break;
			case 4:
					LED[0] = 1;
					LED[1] = 1;
					LED[2] = 1;
					LED[3] = 1;
				break;
		}
	}
	else
	{
					LED[0] = 0;
					LED[1] = 0;
					LED[2] = 0;
					LED[3] = 0;
	}
	switch(yundong)//运动状态指示灯
	{
		case 0://静止
				LED[7] = 0;
			break;
		case 1://徘徊
				LED[7] = 1;
			break;
		case 2://跑动
				if(system_ms % 200 < 100)	LED[7] = 1;
				else 											LED[7] = 0;
			break;
	}
	
	//数码管任务
	switch (display_state)
  {
  	case 0://环境温度
				SMG[0] = 14;//c
				SMG[1] = temp/10;
				SMG[2] = temp%10;
				SMG[3] = 10;
				SMG[4] = 10;
				SMG[5] = 10;
				SMG[6] = 16;//n
				SMG[7] = dengji%10;
  		break;
  	case 1://运动检测
				SMG[0] = 15;//L
				SMG[1] = yundong%10;
				SMG[2] = 10;
				SMG[3] = 10;
				SMG[4] = 10;
				SMG[5] = juli/100;
				SMG[6] = juli/10%10;
				SMG[7] = juli%10;
  		break;
		case 2://参数
			if(mode == 0)
			{
				SMG[0] = 17;//p
				SMG[1] = 14;//c
				SMG[2] = 10;
				SMG[3] = 10;
				SMG[4] = 10;
				SMG[5] = 10;
				SMG[6] = temp_val/10;
				SMG[7] = temp_val%10;
			}
			else if(mode == 1)
			{
				SMG[0] = 17;//p
				SMG[1] = 15;//L
				SMG[2] = 10;
				SMG[3] = 10;
				SMG[4] = 10;
				SMG[5] = 10;
				SMG[6] = juli_val/10;
				SMG[7] = juli_val%10;
			}
  		break;
			case 3://统计
				SMG[0] = 16;//n
				SMG[1] = 14;//c
				SMG[2] = 10;
				SMG[3] = 10;
				if(relay_val > 999) SMG[4] = relay_val/1000;
				else 								SMG[4] = 10;
				
				if(relay_val > 99) 	SMG[5] = relay_val/100%10;
				else 								SMG[5] = 10;
			
				if(relay_val > 9) 	SMG[6] = relay_val%100/10;
				else 								SMG[6] = 10;
				SMG[7] = relay_val%10;
  		break;
  }
}
void collect()
{
	if(collect_dly < 200) return;
	collect_dly = 0;
	
		temp = re_temp();//有两个，就直接把switch删了，collect_state也不要了
		dac = pcf8591_read(0x01); // 必须赋值给 dac
		v_dac = dac /51;//光敏电压输出分压公式
	
		if(v_dac >= 3) 										dengji = 1;//转换电压的等级
		else if(v_dac < 3 && v_dac >= 2) 	dengji = 2;
		else if(v_dac < 2 && v_dac >= 0.5) dengji = 3;
		else 															dengji = 4;
	
		last2_juli = last1_juli; // 先把旧的传给“老旧”  顺序不要错了！！！
		last1_juli = juli;       // 再把当前的传给“旧”
		juli = u_read();         // 最后读入全新的
	
		if(last1_juli - last2_juli < 5)				yundong = 1;
		else if((last1_juli - last2_juli >= 5)&&(last1_juli - last2_juli < 10))	yundong = 2;
		else														yundong = 3;
		
		if((temp > temp_val) ||(juli_val > juli)) //高温或者接近时，继电器吸合写法
			{
				state_relay = 1;
				if(last_relay_state == 0) 
				{ // 只有从 0 变到 1 的瞬间才计数
					relay_val++;
					last_relay_state = 1;
				}
			}
			else 
			{
					state_relay = 0;
					last_relay_state = 0;
			}

}
void keypro()
{
	static unsigned long key_long;//长按时间，写在里面就用static
	bit flag = 0;//长按标志位
	
	if(key_dly < 10) return;
	key_dly = 0;
	key_val = keyscan1();
	key_down = key_val & (key_old ^ key_val);
	key_up = ~key_val & (key_old ^ key_val);
	key_old = key_val;
	switch (key_down)
  {
  	case 4:
			display_state++;
			if(display_state > 3) display_state = 0;
//			collect_state = display_state;不要这个了，把collect_atste删了，collect()函数变成一个“全速扫描”的函数，每次进来都把所有传感器轮询一遍
  		break;
  	case 5:
			if(display_state == 2)
				mode = !mode;
  		break;
		case 8:
			if(display_state ==2 && mode == 0 )
			{
				if(temp_val < 99)	temp_val++;
			}
			else if(display_state ==2 && mode == 1 )
			{
				if(juli_val < 99)	juli_val += 5;
			}
			break;
		case 9:
			if(display_state ==2 && mode == 0 )
			{
				if(temp_val > 0)	temp_val--;
			}
			else if(display_state ==2 && mode == 1 )
			{
				if(juli_val > 5)	juli_val -= 5;
			}
			break;
  }
	if(display_state == 3)//长按清零
{
	if(key_down == 8 || key_down ==9)
		{
			key_long = system_ms;
			flag = 1;
		}
	else if(key_up == 8 || key_up ==9)
	{
		if(system_ms - key_long >= 2000)
			relay_val = 0;
			flag = 0;
	}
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
	system_init();
	Timer0_Init();
	Timer1_Init();
	EA = 1;
	u_init();
	pcf8591_write(0x01);
	re_temp();
	Delay750ms();
	while(1)
	{
		display();
		collect();
		keypro();
	}
}
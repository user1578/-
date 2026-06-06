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
uchar temp_max;//温度最大值
uint temp_sum;//温度求和，求和的用uint防止溢出
uchar sidu_max;//湿度最大值
uint sidu_sum; //湿度求和,求和的用uint防止溢出
uchar sidu;//湿度，通过关系得 sidu = 2/45*fre+10/9 = （20*fre + 500）/45，又因为要显示一位小数，所以要放大10倍，再点小数点,记住sidu也是放大10倍的

uchar count1 = 0;      // 触发次数
uchar Time[]; //时间变量
uchar adc;     //ADC值
uchar can = 30;//参数显示
uchar mode;//回显模式切换

uchar display_state = 0,collect_state = 0;  //显示状态与采集状态

uchar new_temp;//与上一次存入的温度对比
uchar old_temp,old_sidu;//临时仓库：记录触发前的温度湿度
uint old_fen,old_shi;//临时仓库：记录触发前的时间
uchar last_state = 0;   // 临时仓库：记录触发前的界面

bit flag = 0;      // 锁：1表示正在3秒倒计时中，0表示正常状态,如果不写 auto_flag,只要天黑（adc < 100）
							//程序每一毫秒都会执行 display_state3_timer = systick_ms，时间差永远到不了 3000，界面就会卡死在界面 3 回不来。

//显示任务
void display_task()
{
if(display_dly<100)return;//根据题目要求改，最好不要临界
display_dly = 0;	
	
/*LED任务*/
if(display_state == 0) LED[0] = 1;//时间
else									 LED[0] = 0;

LED[1] = ( display_state == 1) ? 1 : 0;//if else可以写成这种形式

if(display_state == 3) LED[2] = 1;//温湿度
else									 LED[2] = 0;

if(temp > can*10)//如果采集温度大于温度参数 注意：temp 通常是放大10倍后的整数,比如25.5℃ 存储为255,而 can 是30,所以要乘以10
{
	if(systick_ms%200<100)//每100ms的闪烁
	{
		LED[3] = 1;
	}
	else
	{
		LED[3] = 0;
	}
}

if(fre < 200 || fre > 2000) 			LED[4] = 1;//如果不在频率范围内
else 															LED[4] = 0;

LED[5] = ( count1 >= 2 && new_temp > old_temp) ? 1 : 0;//两个条件，一个count1>=2，还有一个是新温度大于老的

LED[6] = 0;
LED[7] = 0;

/*数码管任务*/
switch(display_state)
{	
	case 0:    /*时间显示*/
				dot[6] = 0;
				SMG[0] = Time[2]/10;
				SMG[1] = Time[2]%10;
				SMG[2] = 11;
				SMG[3] = Time[1]/10;
				SMG[4] = Time[1]%10;
				SMG[5] = 11;
				SMG[6] = Time[0]/10;
				SMG[7] = Time[0]%10;
				break;
	
	case 1:       //回显界面 switch里也可写switch
			switch(mode) /*温度显示*/
			{
				case 0:
					SMG[0] = 12;
					SMG[1] = 10;
				if(count1 > 0)
				{
					SMG[2] = temp_max/100;//最大值温度
					SMG[3] = temp_max/10%10;
					SMG[4] = 11;
					SMG[5] = temp_sum/count1/100;//temp_sum/count1是平均温度
					SMG[6] = temp_sum/count1/10%10;
					SMG[7] = temp_sum/count1%10;
					dot[6] = 1;
				}
				else
				{	
					SMG[2] = SMG[3] = SMG[4] = SMG[5] = SMG[6] = SMG[7] = 10;dot[6] = 0;//这里有两句话了，所以要打括号
				}
				break;
				case 1://湿度 sidu = (20*fre + 500)/45,这是放大了10倍的，因为要显示小数
					SMG[0] = 16;
					SMG[1] = 10;
				if(count1 > 0)
				{
					SMG[2] = sidu_max/100;
					SMG[3] = sidu_max/10%10;
					SMG[4] = 11;
					SMG[5] = sidu_sum/count1/100;//平均湿度
					SMG[6] = sidu_sum/count1/10%10;
					SMG[7] = sidu_sum/count1%10;
					dot[6] = 1;
				}
				else
				{
					SMG[2] = SMG[3] = SMG[4] = SMG[5] = SMG[6] = SMG[7] = 10;dot[6] = 0;
				}
				break;
				case 2://时间回显
					dot[6] = 0;
					SMG[0] = 14;
					SMG[1] = count1/10;//触发次数
					SMG[2] = count1%10;
				if(count1 > 0)
				{
					SMG[3] = old_shi/10;//显示时
					SMG[4] = old_shi%10;
					SMG[5] = 11;
					SMG[6] = old_fen/10;//显示分
					SMG[7] = old_fen%10;
				}
				else
				SMG[3] = SMG[4] = SMG[5] = SMG[6] = SMG[7] = 10;//一句话就可以不用打括号
				break;
				}
				break;
	
	case 2:    /*参数显示*/
				dot[6] = 0;//其他界面也记得消小数点，不然子界面切换回来以后会带小数点
				SMG[0] = 15;
				SMG[1] = 10;
				SMG[2] = 10;
				SMG[3] = 10;
				SMG[4] = 10;
				SMG[5] = 10;
				SMG[6] = can/10;
				SMG[7] = can%10;
				break;
	
	case 3:    /*温湿度界面*/
				dot[6] = 0;
				SMG[0] = 13;
				SMG[1] = 10;
				SMG[2] = 10;
				SMG[3] = old_temp/100;//因为只显示整数，而前面的温度和湿度都是保留一位小数
				SMG[4] = old_temp/10%10;
				SMG[5] = 11;
			if( fre > 200 && fre < 2000)//如果频率在范围内，就显示湿度,这个范围不要写错了，同时满足&&，二选一满足||
			{
				SMG[6] = old_sidu/100;
				SMG[7] = old_sidu/10%10;
			}
			else			//如果频率不在范围内，就显示AA
			{
				SMG[6] = 17;
				SMG[7] = 17;
			}
				break;
	}
	}

/*采集任务*/
	
void collect_task()
{
	static unsigned long display_state3_time = 0;//记录切换到温湿度的那一刻
	if(collect_dly < 200) return; // 每200ms采集一次，根据题目要求改
	collect_dly = 0;   
	
	sidu = (20*fre + 500)/45;//推荐把湿度放采集里面，因为是随着测的频率变的	
	adc = pcf8591_read(0x01);//0x01是光敏电阻，这个是一直在采集
	if(adc<100 && flag == 0)
	{
		last_state = display_state; //【存】记住你现在在看哪个界面（0, 1, 或 2）

		new_temp = old_temp; // 把之前的“触发值”变成“上上次值”
    old_temp = temp;      // 抓拍“本次”触发值
		
		old_sidu = sidu; 					 // 记录触发那一刻的湿度
		old_shi = Time[2];				 // 记录触发那一刻的小时
		old_fen = Time[1]; 				 // 记录触发那一刻的分钟
		
		if(temp > temp_max) temp_max = temp;		// 历史极值统计
		if(sidu > sidu_max) sidu_max = sidu;
		
		temp_sum += temp; 				// 累加求和
		sidu_sum += sidu;
		
		display_state = 3;
		collect_state = 3;					//采集温湿度
		flag = 1;              			// 【锁】立个旗子，告诉程序现在进入3秒倒计时了
		display_state3_time = systick_ms; // 记下这一刻的时间
    count1++;                   // 触发次数加1
	}
	
	if(flag == 1) // 【必须加上这个判断】给返回逻辑加上flag == 1的限制，确保只有在倒计时状态下才执行返回操作，不然影响其他按键
	{
    if(systick_ms - display_state3_time >= 3000)
    {
        display_state = last_state; //返回原来界面
        collect_state = last_state;
        flag = 0; // 返回后把旗子放下，这样这段代码就不会再反复执行了
    }
	}
				
  switch(collect_state)
	{
		case 0:   //时间采集
			ds1302_read();
			break;
		
		case 1: // 温度采集和时间回显,还有频率的
			temp = rd_temp(); 
			if(display_state == 1 && mode == 2) ds1302_read();//同时满足就这样写
				break;
/*不用写case2，然后这里的参数是写在at24c02里的，在你的程序中，通常参数只需要在开机（main函数）
		时读取一次，存入变量 can。之后的操作都是通过按键修改 can。*/

			break;
		case 3:   //温湿度界面，采集温度
			temp = rd_temp(); 
			break;
	
    }
}
void Key_Pro()//按键
{
	static unsigned long key_long_time = 0;//记录按下按键的那一刻
	
	if(key_dly < 10) return;
	key_dly = 0;//消抖
	Key_Val = keyscan1();
	
	if(display_state == 3) //界面3下，按键都无效
    {
        Key_Old = Key_Val; // 更新旧键值，防止切回别的界面时产生误触发
        return;            // 直接结束函数，下面的逻辑都不执行
    }
		
	Key_Down = Key_Val & (Key_Old ^ Key_Val);//捕捉按键下降沿
	Key_Up = ~Key_Val & (Key_Old ^ Key_Val);//捕捉按键上降沿，区分“短按”和“长按”。按下时记录一个时间戳（下降沿），松开时计算时间差（上升沿）
	Key_Old = Key_Val;//辅助扫描变量
	
	
	switch(Key_Down)//keyscan2() 返回值和 Key_Pro()里的 case 必须一一对应
{
	case 4: // S4 键:切换显示界面
		if(flag == 1) flag = 0; // 如果正在倒计时，直接取消自动返回
	
		display_state++;
		if(display_state > 2) display_state = 0; // 界面 0,1,2 循环,不是<,是>
		collect_state = display_state;           // 让采集跟着显示走，是把显示赋值给采集，不要写反了！！！

			break;
	
	case 5: // S5 切换参数子界面
			if(display_state == 1)
			{
			 mode++;
			 if(mode > 2)	mode = 0;//不是<,是>
			}
			break;
	
	case 8: //s8键：参数界面加
			if(display_state == 2)
			{
				if(can < 99) can++;
				at24c02_write(0x01, can); // 修改完立刻同步到 EEPROM
			}
			break;
	
	case 9: //s9键：参数界面减
			if(display_state == 2)
			{
				if(can > 0) can--;
				at24c02_write(0x01, can); // 修改完立刻同步到 EEPROM，因为can写在at24c02里面，所以要加个这个
			}
			break;
}

if(Key_Down == 9)//按s9，把长短按和常规按键分开写，时间回显界面下，长按2s后松开，清除已计入数据，触发次数置0
{
		key_long_time = systick_ms; // 记录按下那一刻的时间戳
}

if(Key_Up == 9)// 2. 处理松开时刻 (实现长按 2s 松手触发)
{
	if(display_state == 1 && mode == 2)// // 判断当前界面是否是 时间回显(1) 且 模式(2)
{
		if(systick_ms - key_long_time >= 2000) // 如果按下时间超过 2000ms
		{
			// 1. 核心计数值清零
			count1 = 0;	
			// 2. 统计数据复位
			temp_max = 0; 
			temp_sum = 0; 
			sidu_max = 0;
			sidu_sum = 0;   
			// 3. 抓拍镜像复位
			old_temp = 0;
			new_temp = 0;
			old_sidu = 0;
			old_shi = 0;
			old_fen = 0;
			}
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
	rd_temp(); //温度
	Delay750ms();//解决上电85
	system_init();
	Timer1Init();
	Timer0Init_Count();//用于ne555
	EA = 1; 
	ds1302_write();//显示时间要把时间写上来
	can = at24c02_read(0x01); 
  if(can > 99) can = 30; // 第一次开机的防乱码处理
	while(1) 
	{
		Key_Pro();
		display_task();
		collect_task();
	}
}
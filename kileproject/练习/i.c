#include <STC15F2K60S2.H>//改成蓝桥杯的头文件，这样定时器和矩阵按键都不用再定义声明了

#define uint unsigned int
#define uchar unsigned char

uchar num = 0;
code uchar segment[] = {0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,0xff};

void hc573(uchar channel)//优化过的代码
{
	switch(channel)
	{
		case 4:P2 = P2&0x1f|0x80;break;
		case 5:P2 = P2&0x1f|0xa0;break;
		case 6:P2 = P2&0x1f|0xc0;break;
		case 7:P2 = P2&0x1f|0xe0;break;
	}
	P2 = P2&0x1f;//关锁存器
}
void Delay(uint xms)	//@12.000MHz
{
	unsigned char data i, j;
	while(xms--)
	{
	i = 12;
	j = 169;
		do
		{
			while (--j);
		} while (--i);
	}
}
void init()
{
	P0 = 0x00;//优化过的代码不用再自己关，其·打开锁存器后会自动关上，变化是赋值要写在前面
	hc573(5);

	P0 = 0xff;
	hc573(4);
}
void smg(uchar pos,uchar seg)
{
	P0 = 0xff;
	hc573(7);
	P0 = 0x01<<(pos - 1);
	hc573(6);
	P0 = segment[seg];
	hc573(7);
	Delay(1);
}
void display()//显示按的是第几个按键
{
	smg(7,num/10);
	smg(8,num%10);
}
uchar keyscan()//这是分块的，只保留s4，5，8，9
{
	static uchar key_up = 0;//静态变量，记录按键扫描的状态
	uchar temp = 0;
	P44 = P42 = 1; // 列，把不用的行和列删了
	P32 = P33 = 0; // 行
	if (P44 == 0 || P42 == 0 ) 
		{
        key_up++; // 如果有按键迹象，计数器增加
    } 
	else
		{
			key_up = 0; // 如果信号消失（抖动或松手），计数清零
		}
	if (key_up >= 30) 
		{
      key_up = 30; // 防止溢出,这一步相当于你之前的 key_up 逻辑，但更简洁
 
		if(P44 == 0)		  temp = 1;
		else if(P42 == 0) temp = 2;
		
		P44 = P42 = 0;//把不用的行和列删了
		P32 = P33 = 1;

		if(P32 == 0) temp = temp ;//P32变成第一列，所以是temp=temp
		else if(P33 == 0) temp = temp + 2;
		return temp;
 }
		 return 0;
}
void keypor()//键值处理函数
{
	static uchar last_key = 0; // 记录上一次的状态，用于实现“单次触发”
	uchar key = keyscan();//定义变量，用它来存储键值
	if (key != 0 && key != last_key)//// 只有当当前有按键，且这个按键是“新按下”的（不是一直按着不松）
	{
		switch(key)
		{
			case 1:			num = 1;//只有四个按键，所以只保留4个
				break;
			case 2:			num = 2;
				break;
			case 3:			num = 3;
				break;
			case 4:			num = 4;
				break;
		}
	}
	last_key = key; // 【关键：一定要移到 if 外面】每一圈都记录现在的状态,更新旧状态
}
void main()
{
	init();
	while(1)
	{
		display();
		keypor();//因为矩阵键盘使用了P30和P31两个串口通信引脚，所以此时无法使用串口
	}
}
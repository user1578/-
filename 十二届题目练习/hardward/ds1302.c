/*	# 	DS1302代码片段说明
	1. 	本文件夹中提供的驱动代码供参赛选手完成程序设计参考。
	2. 	参赛选手可以自行编写相关代码或以该代码为基础，根据所选单片机类型、运行速度和试题
		中对单片机时钟频率的要求，进行代码调试和修改。
*/							
#include "ds1302.h"

sbit RST = P1^3;
sbit SCK = P1^7;
sbit SDA = P2^3;

uchar write_addr[] = {0x80,0x82,0x84,0x86,0x88,0x8a,0x8c};
uchar read_addr[] = {0x81,0x83,0x85,0x87,0x89,0x8b,0x8d};
uchar Time[] = {30,34,4,5,4,6,26};

// BCD码转10进制 (例如: 0x25 -> 25)
uchar BCD_to_Decimal(uchar bcd) 
{
    return (bcd >> 4) * 10 + (bcd & 0x0F);
}

// 10进制转BCD码 (例如: 25 -> 0x25)
uchar Decimal_to_BCD(uchar dec) 
{
    return ((dec / 10) << 4) | (dec % 10);
}

//
void Write_Ds1302(unsigned  char temp) 
{
	unsigned char i;
	for (i=0;i<8;i++)     	
	{ 
		SCK = 0;
		SDA = temp&0x01;
		temp>>=1; 
		SCK=1;
	}
}   

//
void Write_Ds1302_Byte( unsigned char address,unsigned char dat )     
{
 	RST=0;	_nop_();
 	SCK=0;	_nop_();
 	RST=1; 	_nop_();  
 	Write_Ds1302(address);	
 	Write_Ds1302(dat);		
 	RST=0; 
}

//
unsigned char Read_Ds1302_Byte ( unsigned char address )
{
 	unsigned char i,temp=0x00;
 	RST=0;	_nop_();
 	SCK=0;	_nop_();
 	RST=1;	_nop_();
 	Write_Ds1302(address);
 	for (i=0;i<8;i++) 	
 	{		
		SCK=0;
		temp>>=1;	
 		if(SDA)
 		temp|=0x80;	
 		SCK=1;
	} 
 	RST=0;	_nop_();
 	SCK=0;	_nop_();
	SCK=1;	_nop_();
	SDA=0;	_nop_();
	SDA=1;	_nop_();
	return (temp);			
}
void ds1302_write()
{
	uchar i;
	Write_Ds1302_Byte(0x8e,0x00);
	for(i = 0; i<7; i++)//里面是分号
	{
		Write_Ds1302_Byte(write_addr[i],Decimal_to_BCD(Time[i]));
	}
	Write_Ds1302_Byte(0x8e,0x80);
}
void ds1302_read()
{
	uchar i;
	for(i = 0;i<7; i++)
	{
	Time[i] =	BCD_to_Decimal(Read_Ds1302_Byte(read_addr[i]));
	}
}
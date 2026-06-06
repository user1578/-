/*
  程序说明: DS1302驱动程序
  软件环境: Keil uVision 4.10 
  硬件环境: CT107单片机综合实训平台 8051，12MHz
  日    期: 2011-8-9
*/

#include "ds1302.h"

sbit SCK=P1^7;		
sbit SDA=P2^3;		
sbit RST = P1^3;   // DS1302复位												

code uchar write_addr[] = {0x80,0x82,0x84,0x86,0x88,0x8a,0x8c};   //写地址
code uchar read_addr[] = {0x81,0x83,0x85,0x87,0x89,0x8b,0x8d};    //读地址

uchar Time[] = {0x00,0x26,0x20,0x12,0x02,0x07,0x23};              //实时时间

void Write_Ds1302(unsigned  char temp) 
{
	unsigned char i;
	for (i=0;i<8;i++)     	
	{ 
		SCK=0;
		SDA=temp&0x01;
		temp>>=1; 
		SCK=1;
	}
}   

void Write_Ds1302_Byte( unsigned char address,unsigned char dat )     
{
 	RST=0;	_nop_();
 	SCK=0;	_nop_();
 	RST=1; 	_nop_();  
 	Write_Ds1302(address);	
 	Write_Ds1302(dat);		
 	RST=0; 
}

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
//===================================================
//函数名称：void ds1302_init()
//函数功能：初始化时间数据
//入口参数：无
//出口参数：无
//===================================================
void ds1302_init()
{
	uchar i;
	Write_Ds1302_Byte(0x8e,0x00);
	for(i = 0;i < 7 ;i++)
	{
		Write_Ds1302_Byte(write_addr[i],Time[i]);
	}
	Write_Ds1302_Byte(0x8e,0x80);
}
//===================================================
//函数名称：void ds1302_read()
//函数功能：读取时间数据
//入口参数：无
//出口参数：无
//===================================================
void ds1302_read()
{
	uchar i;
	for(i = 0;i < 7 ;i++)
	{
		Time[i] = Read_Ds1302_Byte(read_addr[i]);
	}
}

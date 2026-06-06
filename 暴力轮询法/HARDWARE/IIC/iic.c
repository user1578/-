/*
  程序说明: IIC总线驱动程序
  软件环境: Keil uVision 4.10 
  硬件环境: CT107单片机综合实训平台 8051，12MHz
  日    期: 2011-8-9
*/

#include "iic.h"

#define DELAY_TIME 5


//总线引脚定义
sbit sda = P2^1;  /* 数据线 */
sbit scl = P2^0;  /* 时钟线 */

static void I2C_Delay(unsigned char n)
{
    do
    {
        _nop_();_nop_();_nop_();_nop_();_nop_();
        _nop_();_nop_();_nop_();_nop_();_nop_();
        _nop_();_nop_();_nop_();_nop_();_nop_();		
    }
    while(n--);      	
}
//总线启动条件
void IIC_Start(void)
{
    sda = 1;
    scl = 1;
    I2C_Delay(DELAY_TIME);
    sda = 0;
    I2C_Delay(DELAY_TIME);
    scl = 0;	
}

//总线停止条件
void IIC_Stop(void)
{
    sda = 0;
    scl = 1;
    I2C_Delay(DELAY_TIME);
    sda = 1;
    I2C_Delay(DELAY_TIME);
}

//发送应答
void IIC_SendAck(bit ackbit)
{
    scl = 0;
    sda = ackbit;  					// 0：应答，1：非应答
    I2C_Delay(DELAY_TIME);
    scl = 1;
    I2C_Delay(DELAY_TIME);
    scl = 0; 
    sda = 1;
    I2C_Delay(DELAY_TIME);
}

//等待应答
bit IIC_WaitAck(void)
{
    bit ackbit;
	
    scl  = 1;
    I2C_Delay(DELAY_TIME);
    ackbit = sda;
    scl = 0;
    I2C_Delay(DELAY_TIME);
    return ackbit;
}

//通过I2C总线发送数据
void IIC_SendByte(unsigned char byt)
{
    unsigned char i;

    for(i=0; i<8; i++)
    {
        scl  = 0;
        I2C_Delay(DELAY_TIME);
        if(byt & 0x80) sda  = 1;
        else sda  = 0;
        I2C_Delay(DELAY_TIME);
        scl = 1;
        byt <<= 1;
        I2C_Delay(DELAY_TIME);
    }
    scl  = 0;  
}

//从I2C总线上接收数据
unsigned char IIC_RecByte(void)
{
    unsigned char i, da;
    for(i=0; i<8; i++)
    {   
    	scl = 1;
	I2C_Delay(DELAY_TIME);
	da <<= 1;
	if(sda) da |= 1;
	scl = 0;
	I2C_Delay(DELAY_TIME);
    }
    return da;    
}
//===================================================
//函数名称：void AT24C02_Write(uchar addr,dat)
//函数功能：AT24C02字节写
//入口参数：addr(地址)      dat(数据)
//出口参数：无
//===================================================
void AT24C02_Write(uchar addr,dat)
{
	IIC_Start();
	IIC_SendByte(0xa0);
	IIC_WaitAck();
	IIC_SendByte(addr);
	IIC_WaitAck();
	IIC_SendByte(dat);
	IIC_WaitAck();
	IIC_Stop();
}

//===================================================
//函数名称：void AT24C02_Write_Page(uchar * buf,uchar addr,uchar num)
//函数功能：AT24C02页写
//入口参数：buf(指针变量,传递数组的首地址)      addr(内存地址,必须是八的整数倍,可以写十进制)      num(数据个数)
//出口参数：无
//===================================================
void AT24C02_Write_Page(uchar * buf,uchar addr,uchar num)
{
	IIC_Start();
	IIC_SendByte(0xa0);
	IIC_WaitAck();
	IIC_SendByte(addr);
	IIC_WaitAck();
	while(num--)
	{
		IIC_SendByte(*buf++);
		IIC_WaitAck();
	}
	IIC_Stop();
}

//===================================================
//函数名称：uchar AT24C02_Read(uchar addr)
//函数功能：AT24C02字节读
//入口参数：addr(地址)
//出口参数：dat(数据)
//===================================================
uchar AT24C02_Read(uchar addr)
{
	uchar dat;
	IIC_Start();
	IIC_SendByte(0xa0);
	IIC_WaitAck();
	IIC_SendByte(addr);
	IIC_WaitAck();
	IIC_Start();
	IIC_SendByte(0xa1);
	IIC_WaitAck();
	dat = IIC_RecByte();
	IIC_SendAck(1);
	IIC_Stop();
	return dat;
}

//===================================================
//函数名称：void AT24C02_Read_Page(uchar * buf,uchar addr,uchar num)
//函数功能：AT24C02页读
//入口参数：buf(指针变量,传递数组的首地址)      addr(内存地址,必须是八的整数倍,可以写十进制)      num(数据个数)
//出口参数：无
//===================================================
void AT24C02_Read_Page(uchar * buf,uchar addr,uchar num)
{
	IIC_Start();
	IIC_SendByte(0xa0);
	IIC_WaitAck();
	IIC_SendByte(addr);
	IIC_WaitAck();
	IIC_Start();
	IIC_SendByte(0xa1);
	IIC_WaitAck();
	while(num--)
	{
		*buf++ = IIC_RecByte();
		if(num)
		  IIC_SendAck(0);
		else
			IIC_SendAck(1);
	}
	IIC_Stop();
}

//===================================================
//函数名称：void PCF8591_Write(uchar control,dat)
//函数功能：PCF8591 DA输出电压
//入口参数：control(控制字)     dat(数据)
//出口参数：无
//===================================================
void PCF8591_Write(uchar control,dat)
{
	IIC_Start();
	IIC_SendByte(0x90);
	IIC_WaitAck();
	IIC_SendByte(control);
	IIC_WaitAck();
	IIC_SendByte(dat);
	IIC_WaitAck();
	IIC_Stop();
}

//===================================================
//函数名称：uchar PCF8591_Read(uchar control)
//函数功能：PCF8591 AD输入读取输入
//入口参数：control(控制字)
//出口参数：dat(数据)
//===================================================
uchar PCF8591_Read(uchar control)
{
	uchar dat;
	IIC_Start();
	IIC_SendByte(0x90);
	IIC_WaitAck();
	IIC_SendByte(control);
	IIC_WaitAck();
	IIC_Start();
	IIC_SendByte(0x91);
	IIC_WaitAck();
	dat = IIC_RecByte();
	IIC_SendAck(1);
	IIC_Stop();
	return dat;
}
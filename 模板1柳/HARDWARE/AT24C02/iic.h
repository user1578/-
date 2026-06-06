#ifndef __IIC_H
#define __IIC_H

#include "sys.h"
void AT24C02_Write(uchar addr,dat);
uchar AT24C02_Read(uchar addr);
void AT24C02_Write_Page(uchar * buf,uchar addr,uchar num);
void AT24C02_Read_Page(uchar * buf,uchar addr,uchar num);
void PCF8591_Write(uchar control,dat);
uchar PCF8591_Read(uchar control);
#endif
#ifndef  __IIC_H
#define __IIC_H

#include "sys.h"

void pcf8591_write(uchar dat);
uchar pcf8591_read(uchar addr);
void at24c02_write(uchar addr,dat);
void at24c02_write_page(uchar * buf,uchar addr,uchar num);
uchar at24c02_read(uchar addr);
void at24c02_read_page(uchar *buf,uchar addr,uchar num);

#endif

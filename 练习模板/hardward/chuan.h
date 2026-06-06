#ifndef  __CHUAN_H
#define __CHUAN_H

#include "sys.h"
void chuan_send(uchar *str);
void Uart1_Init(void);
extern uchar chuan_Rxbuf[20];

#endif

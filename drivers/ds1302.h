#ifndef _DS1302_H_
#define _DS1302_H_

#include "intrins.h"

#define uchar unsigned char
#define uint unsigned int

void ds1302_write_time(uchar *addr,uchar *dat);
void ds1302_read_time(uchar *addr,uchar *dat);


#endif


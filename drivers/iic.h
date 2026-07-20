#ifndef _IIC_H_
#define _IIC_H_
#include "intrins.h"
#include <STC15F2K60S2.H>
unsigned char pcf8591_read_adc(unsigned char addr);
void pcf8591_write_dac(unsigned char dat);


unsigned char at24c02_read(unsigned char addr);
void at24c02_write(unsigned char addr,dat);

#endif
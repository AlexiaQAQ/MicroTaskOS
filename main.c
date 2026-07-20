#include <STC15F2K60S2.H>
#include <stdio.h>

#define uchar unsigned char
#define uint unsigned int

#define max_task 10

uchar task_now = 0;
data uchar task_this[max_task]={0};
data uint task_time[max_task]={0};

void os_delay(uint t)
{
	task_time[task_now] = t*10;
	task_this[task_now] = 1;//任务挂起
}

void Timer1Init(void)		//100微秒@12.000MHz
{
	AUXR |= 0x40;			//定时器时钟1T模式
	TMOD &= 0x0F;			//设置定时器模式
	TL1 = 0x50;				//设置定时初始值
	TH1 = 0xFB;				//设置定时初始值
	TF1 = 0;				//清除TF1标志
	TR1 = 1;				//定时器1开始计时
	ET1 = 1;				//使能定时器1中断
}

code uchar maduan[]={
0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,//0-9
0x88,0x83,0xc6,0xa1,0x86,0x8e,		//a-f(10-15)
0xff,		//' '16
0xc7,		//L 17
0xc1,		//u 18
0xbf		//- 19
};

uchar led_buf = 0xff;
uchar smg_buf[16]={0},dot_buf=0x00;

uint page = 0;//当前页面
uchar key_val,key_dn,key_up,key_old;

void delay_us(uint t)
{
	t*=12;
	while(t--);
}

void hc138(uchar x,uchar dat)
{
	switch(x)
	{
		case 4:P2&=0x1f;P2|=0x80;//led
			break;
		case 5:P2&=0x1f;P2|=0xa0;//relay
			break;
		case 6:P2&=0x1f;P2|=0xc0;//com
			break;
		case 7:P2&=0x1f;P2|=0xe0;//a-f
			break;
	}
	P0=dat;
}

void show_num(uchar x,dat)
{
	hc138(6,0x01<<x);
	if((dot_buf<<x)&0x80)hc138(7,maduan[dat]&0x7f);
	else hc138(7,maduan[dat]);
	delay_us(20);
	hc138(7,0xff);
}

void smg_flash()
{
	static uchar i;
	for(i=0;i<8;i++)
	{
		if(smg_buf[i]<='9'&&smg_buf[i]>='0')
		{
			show_num(i,smg_buf[i]-'0');
		}
		if(smg_buf[i]<='f'&&smg_buf[i]>='a')
		{
			show_num(i,smg_buf[i]-'a'+10);
		}
		if(smg_buf[i]==' ')
		{
			show_num(i,16);
		}
		if(smg_buf[i]=='l')
		{
			show_num(i,17);
		}
		if(smg_buf[i]=='u')
		{
			show_num(i,18);
		}
		if(smg_buf[i]=='-')
		{
			show_num(i,19);
		}
	}
}

void page_flash()
{
	switch(page)
	{
		case 0:
			sprintf(smg_buf,"c%3dl%3d",(uint)key_val,(uint)key_old);
			dot_buf = 0x20;
			break;
		case 1:
			sprintf(smg_buf,"a%3dl%3d",(uint)999,(uint)666);
			dot_buf = 0x00;
			break;
	}
}

uchar get_key()
{
	uchar rec = 0;
	uint num = 0;
	
	P44=0,P42=1,P35=1,P34=1;
	num=P3;
	P44=1,P42=0;
	num=(num<<4)|(P3&0x0F);
	P42=1,P35=0;
	num=(num<<4)|(P3&0x0F);
	P35=1,P34=0;
	num=(num<<4)|(P3&0x0F);
	
	switch(~num)
	{
		case 0x8000 :rec=4;break;
		case 0x4000 :rec=5;break;
		case 0x2000 :rec=6;break;
		case 0x1000 :rec=7;break;
		case 0x0800 :rec=8;break;
		case 0x0400 :rec=9;break;
		case 0x0200 :rec=10;break;
		case 0x0100 :rec=11;break;
		case 0x0080 :rec=12;break;
		case 0x0040 :rec=13;break;
		case 0x0020 :rec=14;break;
		case 0x0010 :rec=15;break;
		case 0x0008 :rec=16;break;
		case 0x0004 :rec=17;break;
		case 0x0002 :rec=18;break;
		case 0x0001 :rec=19;break;
	}
	
	return rec;
}

void t1_int() interrupt 3
{
	uchar i;
	for(i=0;i<max_task;i++)
	{
		if(task_time[i]>0)
		{
			task_time[i]--;
		}
		else
		{
			task_this[i] = 0;
		}
	}
}

void main()
{
	Timer1Init();//系统时基定时器
	EA = 1;
	
	while(1)
	{
		hc138(4,led_buf);
		smg_flash();
		page_flash();
		
		
		
		task_now = 1;	
		if(!task_this[task_now])
		{	
			led_buf ^= 0x01;
			
			os_delay(100);
		}
		
		task_now = 2;
		if(!task_this[task_now])
		{
			led_buf ^= 0x02;
			
			os_delay(200);
		}
		
		task_now = 3;
		if(!task_this[task_now])
		{
			led_buf ^= 0x04;
			
			os_delay(300);
		}
		
		task_now = 4;
		if(!task_this[task_now])
		{
			led_buf ^= 0x08;
			
			os_delay(400);
		}
		
		task_now = 5;
		if(!task_this[task_now])
		{
			led_buf ^= 0x10;
			
			os_delay(500);
		}
		
		task_now = 6;
		if(!task_this[task_now])
		{
			led_buf ^= 0x20;
			
			os_delay(600);
		}
		
		task_now = 7;
		if(!task_this[task_now])
		{
			led_buf ^= 0x40;
			
			os_delay(700);
		}
		
		task_now = 8;
		if(!task_this[task_now])
		{
			led_buf ^= 0x80;
			
			os_delay(800);
		}
		
		task_now = 9;
		if(!task_this[task_now])
		{
			key_val = get_key();
			key_dn = key_val & (key_val ^ key_old);
			key_up = ~key_val & (key_val ^ key_old);
			key_old = key_val;
			
			if(key_up == 4)
			{
				page = 1;
			}
			os_delay(100);
		}
		
	}
}


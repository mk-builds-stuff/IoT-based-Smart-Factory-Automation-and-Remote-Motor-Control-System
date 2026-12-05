#include<LPC21XX.H>

void delay_seconds(unsigned int);
void delay_milliseconds(unsigned int);
void delay_microseconds(unsigned int);

void delay_seconds(unsigned int seconds)
{
	T0PR=15000000-1;//Setting the TimerTick
	T0TCR=0x01;//Enabling TC and PC (count registers)
	while(T0TC<seconds);//Polling
	T0TCR|=(1<<1);//Resetting counters
	T0TCR=0x00;//Disabling them
}

void delay_milliseconds(unsigned int ms)
{
	T0PR=15000-1;
	T0TCR=0x01;
	while(T0TC<ms);
	T0TCR|=(1<<1);
	T0TCR=0x00;
}

void delay_microseconds(unsigned int mus)
{
	T0PR=15-1;
	T0TCR=0x01;
	while(T0TC<mus);
	T0TCR|=(1<<1);
	T0TCR=0x00;
}


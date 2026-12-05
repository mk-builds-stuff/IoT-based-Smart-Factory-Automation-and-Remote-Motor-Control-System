#include<LPC21XX.h>

void UART0_CONFIG(void)
{
	PINSEL0|=0X05;
	U0LCR=0x83;
	U0DLL=97;//Baud rate: 9600
	U0DLM=0;
	U0LCR=0x03;
}

void UART0_TX(unsigned char ch)
{
	while(((U0LSR>>5)&1)==0);
	U0THR=ch;
}

unsigned char UART0_RX(void)
{
	while((U0LSR&1)==0);
	return U0RBR;
}

void UART0_TX_STR(unsigned char *str)
{
	while(*str){
		UART0_TX(*str++);
	}
}

void UART0_RX_STR(unsigned char *str)
{
    unsigned char i=0,ch;

    while(1){
        ch=UART0_RX();

        if(ch=='\n')
            break;

        if(ch=='\r')
					continue;
				
				if(i<13)
            str[i++]=ch;
    }
    str[i] = '\0';
}

#include<LPC21XX.H>
#include "delay.h"

#define Lcd_d 0xF<<14
#define RS 1<<8
#define E 1<<9

void LCD_INIT(void);
void LCD_COMMAND(unsigned char);
void LCD_DATA(unsigned char);
void LCD_STR(unsigned char *str);
void LCD_INTEGER(int);
void LCD_FLOAT(float);

//4 bit LCD
void LCD_INIT(void)
{
	IODIR0 |= Lcd_d | RS | E;//To set P0.0 to P0.9 as output pins
	LCD_COMMAND(0x01);//To clear the display
	LCD_COMMAND(0x02);//To return the cursor to home position
	LCD_COMMAND(0x0c);//Display ON curser OFF
	LCD_COMMAND(0x28);//To 4 bit interface mode with both lines
}

void LCD_COMMAND(unsigned char cmd)
{
	//Upper nibble
	IOCLR0=Lcd_d;
	IOSET0=(cmd&0xF0)<<10;
	IOCLR0=RS;//RS=0 (Command Register)
	IOSET0=E;
	delay_milliseconds(2);
	IOCLR0=E;
	
	//Lower nibble
	IOCLR0=Lcd_d;
	IOSET0=(cmd&0x0F)<<14;
	IOCLR0=RS;//RS=0 (Command Register)
	IOSET0=E;
	delay_milliseconds(2);
	IOCLR0=E;
}

void LCD_DATA(unsigned char data)
{
	IOCLR0=Lcd_d;
	IOSET0=(data&0xF0)<<10;
	IOSET0=RS;//RS=1 (Data Register)
	IOSET0=E;
	delay_milliseconds(2);
	IOCLR0=E;
	
	//Lower nibble
	IOCLR0=Lcd_d;
	IOSET0=(data&0x0F)<<14;
	IOSET0=RS;//RS=1 (Data Register)
	IOSET0=E;
	delay_milliseconds(2);
	IOCLR0=E;
}

void LCD_STR(unsigned char *str)
{
	unsigned char pos=0;
	while(*str){
		LCD_DATA(*str++);
		pos++;
		if(pos==16)
			LCD_COMMAND(0xc0);
	}
}

void LCD_INTEGER(int n)
{
	signed char i=0;
	unsigned char arr[5];
	if(n==0){
		LCD_DATA('0');
	}
	else{
		if(n<0){
			LCD_DATA('-');
			n=-n;//Converting negative int to positive int
		}
		while(n>0){
			arr[i++]=n%10;
			n=n/10;
		}
		for(i=i-1;i>=0;i--)
			LCD_DATA(arr[i]+48);
	}
}

void LCD_FLOAT(float f)
{
	int n;
	n=f;
	LCD_INTEGER(n);
	LCD_DATA('.');
	
	n=(f-n)*100;
	LCD_INTEGER(n);
}

void LCD_STR_L1(unsigned char *str)
{
    while(*str)
        LCD_DATA(*str++);
}

void LCD_SCROLL_TITLE(void)
{
    unsigned char i;

    LCD_COMMAND(0x80);//1st line

    LCD_STR_L1("IoT-based Smart Factory Automation and Remote Motor Control System");

    for(i=0;i<85;i++){//69 chars + 16
			
        LCD_COMMAND(0x18);//Shift display left
        delay_milliseconds(200);
    }
    LCD_COMMAND(0x01); //Clear display
}
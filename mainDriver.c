#include<LPC21XX.h>
#include<string.h>
#include "lcdHeader4bit.h"
#include "uart0Header.h"

#define led 1<<18
#define buzzer 1<<19

#define IN1 1<<16
#define IN2 1<<17

int main()
{
	unsigned char rxBuffer[14];
	UART0_CONFIG();
	LCD_INIT();
	LCD_SCROLL_TITLE();
	
	IODIR0|=led | buzzer | IN1 | IN2;
	IOSET0=led;//Led OFF
	IOCLR0=buzzer;//Buzzer OFF
	
	//PWM Iniatialization
	PINSEL1|=0x400;//To select P0.21 as PWM funtionality
	
	PWMMR0=15000-1;
	PWMMR5=7500-1;
	
	PWMLER = (1<<0) | (1<<5);
	
	PWMMCR=0X00000002;//Reset PWMTC if PWMTC==PWMMR0
	PWMPCR &= ~(1<<13);// PWM5 initially disabled
	PWMTCR=0x00000009;//PWM and timer enabled
	
	
	
	while(1){
		UART0_RX_STR(rxBuffer);
		if(strcmp((char *)rxBuffer,"ESP_HELLO")==0){
        UART0_TX_STR("LPC_ACK\n");
				LCD_COMMAND(0x01);
				LCD_COMMAND(0x80);
				LCD_STR("ESP CONNECTED");
				LCD_COMMAND(0xC0);
				LCD_STR("SYSTEM READY");
    }
		
		else if(strcmp((char *)rxBuffer,"MOTOR_RUN=1")==0){
			PWMPCR |= (1<<13);//Enable PWM5
			LCD_COMMAND(0x01);
			LCD_STR("Motor Status:");
			LCD_COMMAND(0xc0);
			LCD_STR("Running");
		}

		else if(strcmp((char *)rxBuffer,"MOTOR_RUN=0")==0){
				PWMPCR &= ~(1<<13);//Disable PWM5
				LCD_COMMAND(0x01);
				LCD_STR("Motor Status:");
				LCD_COMMAND(0xc0);
				LCD_STR("Stopped");
		}

		else if(strcmp((char *)rxBuffer,"MOTOR_DIR=0")==0){//Forward Direction
				IOCLR0=IN1|IN2;
				IOSET0=IN1;
				IOCLR0=IN2;
				LCD_COMMAND(0x01);
				LCD_STR("Motor Direction:");
				LCD_COMMAND(0xc0);
				LCD_STR("Forward");
		}
		else if(strcmp((char *)rxBuffer,"MOTOR_DIR=1")==0){//Reverse Direction
				IOCLR0=IN1|IN2;
				IOCLR0=IN1;
				IOSET0=IN2;
				LCD_COMMAND(0x01);
				LCD_STR("Motor Direction:");
				LCD_COMMAND(0xc0);
				LCD_STR("Reverse");
		}
		else if(strncmp((char *)rxBuffer,"MOTOR_SPEED=",12)==0){
				switch(rxBuffer[12]){
						case '1':
								// 25% duty cycle
								PWMMR5=3750-1;
								PWMLER=(1<<5);
								LCD_COMMAND(0x01);
								LCD_STR("Motor Speed:");
								LCD_COMMAND(0xc0);
								LCD_STR("LOW");
								break;

						case '2':
								// 50% duty cycle
								PWMMR5=7500-1;
								PWMLER=(1<<5);
								LCD_COMMAND(0x01);
								LCD_STR("Motor Speed:");
								LCD_COMMAND(0xc0);
								LCD_STR("MEDIUM");
								break;

						case '3':
								// 75% duty cycle
								PWMMR5=11250-1;
								PWMLER=(1<<5);
								LCD_COMMAND(0x01);
								LCD_STR("Motor Speed:");
								LCD_COMMAND(0xc0);
								LCD_STR("HIGH");
								break;
				}
		}
		else if(strcmp((char *)rxBuffer,"LED=1")==0){
			IOCLR0=led;
			LCD_COMMAND(0x01);
			LCD_STR("LED Status:");
			LCD_COMMAND(0xc0);
			LCD_STR("ON");
		}
		else if(strcmp((char *)rxBuffer,"LED=0")==0){
			IOSET0=led;
			LCD_COMMAND(0x01);
			LCD_STR("LED Status:");
			LCD_COMMAND(0xc0);
			LCD_STR("OFF");
		}
		else if(strcmp((char *)rxBuffer,"BUZZER=1")==0){
			IOSET0=buzzer;
			LCD_COMMAND(0x01);
			LCD_STR("Buzzer Status:");
			LCD_COMMAND(0xc0);
			LCD_STR("ON");
		}
		else if(strcmp((char *)rxBuffer,"BUZZER=0")==0){
			IOCLR0=buzzer;
			LCD_COMMAND(0x01);
			LCD_STR("Buzzer Status:");
			LCD_COMMAND(0xc0);
			LCD_STR("OFF");
		}
	}
}


/* ALTERNATE CODE

#include<LPC21XX.h>
#include<string.h>
#include "lcdHeader4bit.h"
#include "uart0Header.h"

#define led 1<<18
#define buzzer 1<<19

#define IN1 1<<16
#define IN2 1<<17

int main()
{
	unsigned char rxBuffer[14];
	unsigned char motorRun=0;
	unsigned char motorDirection=0;

	UART0_CONFIG();
	LCD_INIT();
	LCD_SCROLL_TITLE();
	
	IODIR0|=led | buzzer | IN1 | IN2;
	IOSET0=led;//Led OFF
	IOCLR0=buzzer;//Buzzer OFF
	
	//PWM Initialization
	PINSEL1|=0x400;//To select P0.21 as PWM functionality
	
	PWMMR0=15000-1;
	PWMMR5=7500-1;
	
	PWMLER = (1<<0) | (1<<5);
	
	PWMMCR=0X00000002;//Reset PWMTC if PWMTC==PWMMR0
	PWMPCR &= ~(1<<13);// PWM5 initially disabled
	PWMTCR=0x00000009;//PWM and timer enabled
	
	
	
	while(1){
		UART0_RX_STR(rxBuffer);
		if(strcmp((char *)rxBuffer,"ESP_HELLO")==0){
        UART0_TX_STR("LPC_ACK\n");
				LCD_COMMAND(0x01);
				LCD_COMMAND(0x80);
				LCD_STR("ESP CONNECTED");
				LCD_COMMAND(0xC0);
				LCD_STR("SYSTEM READY");
    }
		
		else if(strcmp((char *)rxBuffer,"MOTOR_RUN=1")==0){
			motorRun=1;
			if(motorDirection==0){
				PINSEL1|=0x400;
				PWMPCR |= (1<<13);
			}
			else{
				IOCLR0=IN1;
				PINSEL1&=~0x400;
				IOSET0=IN2;
			}
			LCD_COMMAND(0x01);
			LCD_STR("Motor Status:");
			LCD_COMMAND(0xc0);
			LCD_STR("Running");
		}

		else if(strcmp((char *)rxBuffer,"MOTOR_RUN=0")==0){
				motorRun=0;
				PWMPCR &= ~(1<<13);
				PINSEL1&=~0x400;
				IOCLR0=IN1|IN2;
				LCD_COMMAND(0x01);
				LCD_STR("Motor Status:");
				LCD_COMMAND(0xc0);
				LCD_STR("Stopped");
		}

		else if(strcmp((char *)rxBuffer,"MOTOR_DIR=0")==0){//Forward Direction
				motorDirection=0;
				PWMPCR &= ~(1<<13);
				PINSEL1&=~0x400;
				IOCLR0=IN1|IN2;
				if(motorRun){
					PINSEL1|=0x400;
					PWMPCR |= (1<<13);
				}
				LCD_COMMAND(0x01);
				LCD_STR("Motor Direction:");
				LCD_COMMAND(0xc0);
				LCD_STR("Forward");
		}
		else if(strcmp((char *)rxBuffer,"MOTOR_DIR=1")==0){//Reverse Direction
				motorDirection=1;
				PWMPCR &= ~(1<<13);
				PINSEL1&=~0x400;
				IOCLR0=IN1;
				IOSET0=IN2;
				LCD_COMMAND(0x01);
				LCD_STR("Motor Direction:");
				LCD_COMMAND(0xc0);
				LCD_STR("Reverse");
		}
		else if(strncmp((char *)rxBuffer,"MOTOR_SPEED=",12)==0){
				switch(rxBuffer[12]){
						case '1':
								// 25% duty cycle
								PWMMR5=3750-1;
								PWMLER=(1<<5);
								LCD_COMMAND(0x01);
								LCD_STR("Motor Speed:");
								LCD_COMMAND(0xc0);
								LCD_STR("LOW");
								break;

						case '2':
								// 50% duty cycle
								PWMMR5=7500-1;
								PWMLER=(1<<5);
								LCD_COMMAND(0x01);
								LCD_STR("Motor Speed:");
								LCD_COMMAND(0xc0);
								LCD_STR("MEDIUM");
								break;

						case '3':
								// 75% duty cycle
								PWMMR5=11250-1;
								PWMLER=(1<<5);
								LCD_COMMAND(0x01);
								LCD_STR("Motor Speed:");
								LCD_COMMAND(0xc0);
								LCD_STR("HIGH");
								break;
				}
		}
		else if(strcmp((char *)rxBuffer,"LED=1")==0){
			IOCLR0=led;
			LCD_COMMAND(0x01);
			LCD_STR("LED Status:");
			LCD_COMMAND(0xc0);
			LCD_STR("ON");
		}
		else if(strcmp((char *)rxBuffer,"LED=0")==0){
			IOSET0=led;
			LCD_COMMAND(0x01);
			LCD_STR("LED Status:");
			LCD_COMMAND(0xc0);
			LCD_STR("OFF");
		}
		else if(strcmp((char *)rxBuffer,"BUZZER=1")==0){
			IOSET0=buzzer;
			LCD_COMMAND(0x01);
			LCD_STR("Buzzer Status:");
			LCD_COMMAND(0xc0);
			LCD_STR("ON");
		}
		else if(strcmp((char *)rxBuffer,"BUZZER=0")==0){
			IOCLR0=buzzer;
			LCD_COMMAND(0x01);
			LCD_STR("Buzzer Status:");
			LCD_COMMAND(0xc0);
			LCD_STR("OFF");
		}
	}
}
*/

#include<LPC21XX.h>
#include<string.h>
#include "lcdHeader4bit.h"
#include "uart0Header.h"

#define led 1<<18 //al_led
#define buzzer 1<<19 // al_buzzer

#define IN1 1<<16
#define IN2 1<<17

int main()
{
unsigned char rxBuffer[14],motorPower=0,motorDir=0;
UART0_CONFIG();
LCD_INIT();
LCD_SCROLL_TITLE();

IODIR0|=led | buzzer | IN1 | IN2;
IOSET0=led;//Led OFF
IOSET0=buzzer;//Buzzer OFF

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
motorPower=1;

if(motorDir==0){
IOSET0=IN1;
IOCLR0=IN2;
}else{
IOCLR0=IN1;
IOSET0=IN2;
}

LCD_COMMAND(0x01);
LCD_STR("Motor Status:");
LCD_COMMAND(0xc0);
LCD_STR("Running");
}

else if(strcmp((char *)rxBuffer,"MOTOR_RUN=0")==0){
motorPower=0;
IOCLR0=IN1|IN2;

LCD_COMMAND(0x01);
LCD_STR("Motor Status:");
LCD_COMMAND(0xc0);
LCD_STR("Stopped");
}

else if(strcmp((char *)rxBuffer,"MOTOR_DIR=0")==0){//Forward Direction
IOCLR0=IN1|IN2;

motorDir=0;

if(motorPower==1){
IOSET0=IN1;
IOCLR0=IN2;
}

LCD_COMMAND(0x01);
LCD_STR("Motor Direction:");
LCD_COMMAND(0xc0);
LCD_STR("Forward");
}
else if(strcmp((char *)rxBuffer,"MOTOR_DIR=1")==0){//Reverse Direction
IOCLR0=IN1|IN2;

  motorDir=1;

if(motorPower==1){
IOCLR0=IN1;
IOSET0=IN2;
}

LCD_COMMAND(0x01);
LCD_STR("Motor Direction:");
LCD_COMMAND(0xc0);
LCD_STR("Reverse");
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
IOCLR0=buzzer;
LCD_COMMAND(0x01);
LCD_STR("Buzzer Status:");
LCD_COMMAND(0xc0);
LCD_STR("ON");
}
else if(strcmp((char *)rxBuffer,"BUZZER=0")==0){
IOSET0=buzzer;
LCD_COMMAND(0x01);
LCD_STR("Buzzer Status:");
LCD_COMMAND(0xc0);
LCD_STR("OFF");
}
}
}

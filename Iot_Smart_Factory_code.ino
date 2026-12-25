#include "thingProperties.h"

bool lpcConnected=false;
char rxBuffer[8];
int rxIndex=0;
unsigned long previousHello=0;

void sendCommand(const char *cmd){
    if(lpcConnected){
        Serial.println(cmd);
    }
}

void setup() {
  // Initialize serial and wait for port to open:
  Serial.begin(9600,SERIAL_8N1);

  pinMode(D4,OUTPUT);
  digitalWrite(D4,HIGH);//LED OFF
  // This delay gives the chance to wait for a Serial Monitor without blocking if none is found
  //delay(1500); 
  

  // Defined in thingProperties.h
  initProperties();
  
  // Connect to Arduino IoT Cloud
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);
}

void loop() {
  
  ArduinoCloud.update();
  
  if(!lpcConnected && millis() - previousHello >= 1000){
        Serial.println("ESP_HELLO");//Connection Request
        previousHello = millis();
    }
  
  
  if(!lpcConnected && Serial.available() > 0){
      char ch = Serial.read();
    
      if(ch=='\n'){
          rxBuffer[rxIndex]='\0';
  
          if(strcmp(rxBuffer,"LPC_ACK") == 0){
              lpcConnected = true;
              digitalWrite(D4,LOW);
  
            //Initial synchronization
            sendCommand("MOTOR_RUN=0");
        
            sendCommand(motorReverse ? "MOTOR_DIR=1" : "MOTOR_DIR=0");
        
            sendCommand(ledState ? "LED=1" : "LED=0");
            sendCommand(buzzerState ? "BUZZER=1" : "BUZZER=0");
        
            if(motorRun)
                sendCommand("MOTOR_RUN=1");
            }
        
            rxIndex = 0;
      }
      else if(ch!='\r' && rxIndex<7){
          rxBuffer[rxIndex++] = ch;
      }
  }

}

/*
  Since MotorRun is READ_WRITE variable, onMotorRunChange() is
  executed every time a new value is received from IoT Cloud.
*/
void onMotorRunChange()  {
  if(motorRun)
    sendCommand("MOTOR_RUN=1");
  else
    sendCommand("MOTOR_RUN=0");
}

/*
  Since MotorReverse is READ_WRITE variable, onMotorReverseChange() is
  executed every time a new value is received from IoT Cloud.
*/
void onMotorReverseChange()  {
  if(motorReverse)
    sendCommand("MOTOR_DIR=1");//Reverse
  else
    sendCommand("MOTOR_DIR=0");//Forward
}

/*
  Since BuzzerState is READ_WRITE variable, onBuzzerStateChange() is
  executed every time a new value is received from IoT Cloud.
*/
void onBuzzerStateChange()  {
  if(buzzerState)
    sendCommand("BUZZER=1");
  else
    sendCommand("BUZZER=0");
}


/*
  Since LedState is READ_WRITE variable, onLedStateChange() is
  executed every time a new value is received from IoT Cloud.
*/
void onLedStateChange()  {
  if(ledState)
    sendCommand("LED=1");
  else
    sendCommand("LED=0");
}



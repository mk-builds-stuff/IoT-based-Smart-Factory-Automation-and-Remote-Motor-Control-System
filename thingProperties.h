#include <ArduinoIoTCloud.h>
#include <Arduino_ConnectionHandler.h>

const char DEVICE_LOGIN_NAME[]  = "your-device-login-name";

const char SSID[]               = SECRET_SSID;    // Network SSID (name)
const char PASS[]               = SECRET_OPTIONAL_PASS;    // Network password
const char DEVICE_KEY[]  = SECRET_DEVICE_KEY;    // Secret device password

void onBuzzerStateChange();
void onLedStateChange();
void onMotorReverseChange();
void onMotorRunChange();

bool buzzerState;
bool ledState;
bool motorReverse;
bool motorRun;

void initProperties(){

  ArduinoCloud.setBoardId(DEVICE_LOGIN_NAME);
  ArduinoCloud.setSecretDeviceKey(DEVICE_KEY);
  ArduinoCloud.addProperty(buzzerState, READWRITE, ON_CHANGE, onBuzzerStateChange);
  ArduinoCloud.addProperty(ledState, READWRITE, ON_CHANGE, onLedStateChange);
  ArduinoCloud.addProperty(motorReverse, READWRITE, ON_CHANGE, onMotorReverseChange);
  ArduinoCloud.addProperty(motorRun, READWRITE, ON_CHANGE, onMotorRunChange);

}

WiFiConnectionHandler ArduinoIoTPreferredConnection(SSID, PASS);

#include <Arduino.h>
#include "GateInterface.h"
#include "pinOut.h"
#include "TimeManager.h"
#include "OtaManager.h"
#include <ArduinoOTA.h>
#include "WebManager.h"
#include "EventLogger.h"



void setup()
{
  
  Serial.begin(115200);

  Serial.println();
    Serial.println("============= BOOT =============");
//
  gateInit(); // Initialize the gate interface
  wifiInit(); // Initialize WiFi connection
  otaInit(); // Initialize OTA updates
  startUpManager(); // Start the gate manager
  webInit(); // Initialize the web server
}


void loop()
{
  ArduinoOTA.handle();
    gateUpdate();
    webUpdate();
    delay(10);
}
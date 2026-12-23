#include <ArduinoOTA.h>
#include "OtaManager.h"
#include <Arduino.h>

// Function to initialize OTA updates
void otaInit()
{
    ArduinoOTA.setHostname("GateKeeper"); // Set the hostname for OTA updates

    ArduinoOTA.onStart([]()
    {
        Serial.println("OTA Update Started"); // Debugging statement to indicate the start of the OTA update
    });

    ArduinoOTA.onEnd([]() // Callback function to handle the end of the OTA update
    {
        Serial.println("\nOTA Update Complete");
    });

    ArduinoOTA.onProgress([](unsigned int progress,
                             unsigned int total) // Callback function to handle the progress of the OTA update
    {
        Serial.printf(
            "Progress: %u%%\r",
            (progress * 100) / total
        );
    });

    ArduinoOTA.onError([](ota_error_t error) // Callback function to handle errors during the OTA update
    {
        Serial.printf(
            "OTA Error[%u]\n",
            error
        );
    });

    ArduinoOTA.begin();

    Serial.println("OTA Ready");
}
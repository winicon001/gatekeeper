#include <Arduino.h>
#include <WiFi.h>
#include <time.h>
#include "TimeManager.h"
#include "config.h"

// #include "WiFi.h"


// Function to initialize WiFi and synchronize time using NTP
void wifiInit()
{
    Serial.println("Connecting to WiFi...");


    if (!WiFi.config(LOCAL_IP, GATEWAY, SUBNET, PRIMARY_DNS, SECONDARY_DNS)) {
        Serial.print("Static IP Config failed. ");
        Serial.println("STA Failed to configure");
    }

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println();
    Serial.print("WiFi Connected");
    Serial.println("  || IP Address: " + WiFi.localIP().toString());

    configTime(
        GMT_OFFSET_SEC,
        DAYLIGHT_OFFSET_SEC,
        NTP_SERVER
    );

    Serial.println("NTP Time Sync Complete");
}



// Function to get the current timestamp as a String
String getTimeStamp()
{
    struct tm timeinfo;

    if(!getLocalTime(&timeinfo))
    {
        return "TIME UNAVAILABLE";
    }

    char buffer[30];

    strftime(
        buffer,
        sizeof(buffer),
        "%Y-%m-%d %H:%M:%S",
        &timeinfo
    );

    return String(buffer);
}
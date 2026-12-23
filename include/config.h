#ifndef CONFIG_H
#define CONFIG_H
#include <WiFi.h>

extern const char* WIFI_SSID;
extern const char* WIFI_PASSWORD;
extern const char* NTP_SERVER;
extern const long GMT_OFFSET_SEC;
extern const int DAYLIGHT_OFFSET_SEC;

extern IPAddress LOCAL_IP;
extern IPAddress GATEWAY;
extern IPAddress SUBNET;

extern IPAddress PRIMARY_DNS;
extern IPAddress SECONDARY_DNS;


#endif // CONFIG_H
#include "config.h"
#include <WiFi.h>

const char* WIFI_SSID = "iHome_EXT";
const char* WIFI_PASSWORD = "2JpEXiVLsiAWP2X";

const char* NTP_SERVER = "pool.ntp.org";

const long GMT_OFFSET_SEC = 0;
const int DAYLIGHT_OFFSET_SEC = 3600;

IPAddress LOCAL_IP(192,168,1,147);

IPAddress GATEWAY(192,168,1,1);

IPAddress SUBNET(255,255,255,0);

IPAddress PRIMARY_DNS(8,8,8,8);

IPAddress SECONDARY_DNS(8,8,4,4);
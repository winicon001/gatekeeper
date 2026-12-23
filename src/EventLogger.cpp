#include "EventLogger.h"
#include <Arduino.h>


String eventLog = "";

void addEvent(String event)
{
    eventLog =
        event + "<br>" + eventLog;

    if(eventLog.length() > 4000)
    {
        eventLog.remove(4000);
    }
}

String getEventLog()
{
    return eventLog;
}
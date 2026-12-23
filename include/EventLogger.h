#ifndef EVENT_LOGGER_H
#define EVENT_LOGGER_H

#include <Arduino.h>

void addEvent(String event);
String getEventLog();

#endif // EVENT_LOGGER_H
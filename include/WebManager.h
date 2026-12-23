#ifndef WEB_MANAGER_H
#define WEB_MANAGER_H

void webInit(); // Initialize the web server and related components
void webUpdate(); // Handle incoming web requests and update the web server state
String getUptime(); // Get the system uptime in a human-readable format
extern bool webOpenCommand; // Handle the command to open the gate
extern bool webCloseCommand; // Handle the command to close the gate

#endif
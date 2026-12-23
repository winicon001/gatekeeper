#include <Arduino.h>
#include "WebManager.h"
#include <WebServer.h>
#include "TimeManager.h"
#include <WiFi.h>
#include "GateInterface.h"
#include "EventLogger.h"

WebServer server(80);

String getEventLog();
void handleOpen();
void handleClose();

bool webOpenCommand = false; // Handle the command to open the gate
bool webCloseCommand = false; // Handle the command to close the gate



////////////////////
//WEBPAGE HANDLER///
///////////////////

void handleRoot()
{
    String page;

    page += "<html>";
    page += "<head>";
    page += "<title>GateKeeper</title>";
    page += "<meta http-equiv='refresh' content='5'>";
    page += "</head>";

    page += "<body>";
    page += "<h1>GateKeeper Dashboard</h1>";

    page += "<h2>Gate Status</h2>";

    page += "<h2>System Time</h2>";
    page += "<p>" + getTimeStamp() + "</p>";

    page += "<h2>Network</h2>";
    page += "<p>";
    page += WiFi.localIP().toString();
    page += "</p>";

    page += "</body>";
    page += "</html>";

    // Check the gate status and display it in the web page
    page += isGateOpen() 
            ? "<p style='color:green'>OPEN</p>"
            : "<p style='color:red'>CLOSED</p>";

    // Uptime tracking section
    page += "<h2>Uptime</h2>"; 
    page += "<p>" + getUptime() + "</p>";

    // Event log section
    page += "<h2>Event Log</h2>";

    page += "<div style='border:1px solid black;padding:10px;'>";

    page += getEventLog();

    page += "</div>";

    page += "<h2>Commands</h2>";

    page += "<a href='/open'>"
            "<button style='padding:10px;'>"
            "OPEN"
            "</button></a>";

    page += "&nbsp;";

    page += "<a href='/close'>"
            "<button style='padding:10px;'>"
            "CLOSE"
            "</button></a>";


    page += R"rawliteral(
        <style>
        body
        {
            font-family: Arial;
            margin: 20px;
        }

        .card
        {
            border: 1px solid #ddd;
            padding: 10px;
            margin-bottom: 10px;
            border-radius: 10px;
        }
        </style>
        )rawliteral";

    server.send(200, "text/html", page);

    // Add buttons to open and close the gate
    server.on("/open", handleOpen); // Add a route for opening the gate
    server.on("/close", handleClose); // Add a route for closing the gate
}

void webInit() // Initialize the web server and related components
{
    server.on("/", handleRoot);
    server.begin();
    Serial.println("Web Server Started");
}

void webUpdate() // Handle incoming web requests and update the web server state
{
    server.handleClient();
}

String getUptime()
{
    unsigned long seconds = millis() / 1000;
    unsigned long days = seconds / 86400;
    seconds %= 86400;
    unsigned long hours = seconds / 3600;
    seconds %= 3600;
    unsigned long minutes = seconds / 60;
    seconds %= 60;
    char buffer[50];

    sprintf(
        buffer,
        "%lu d %lu h %lu m %lu s",
        days,
        hours,
        minutes,
        seconds
    );

    return String(buffer);
}

void handleOpen()
{
    openGate();
    server.sendHeader(
        "Location",
        "/"
    );
    server.send(302);

    bool webOpenCommand = true;
}

void handleClose()
{
    closeGate();

    server.sendHeader(
        "Location",
        "/"
    );

    server.send(302);

    bool webCloseCommand = true;
}

#include <Arduino.h>
#include "GateInterface.h"
#include "pinOut.h"
#include <Preferences.h>
#include "TimeManager.h"
#include "config.h"
#include "EventLogger.h"
#include "WebManager.h"


Preferences prefs;

bool gateOpen = false;
bool previousSignalState = LOW;
unsigned long lastChangedTime ; // Variable to store the time since the last change

void loadGateState()
{
    prefs.begin("gatekeeper", true); // Open preferences in read-only mode
    gateOpen = prefs.getBool("gateState", false); // Load the saved gate state, default to false (closed) if not found
    lastChangedTime = prefs.getULong("lastChangedTime", 0); // Load the time since last change, default to 0 if not found
    prefs.end();
    Serial.print("Saved Gate State: ");
    Serial.print(gateOpen ? "OPEN" : "CLOSED");
    Serial.print(" (  Last changed: ");
    Serial.print(lastChangedTime);
    Serial.println(" ms ago)");
}

void saveGateState()
{
    prefs.begin("gatekeeper", false);
    prefs.putBool("gateState", gateOpen); // Save the current gate state
    prefs.putULong("lastChangedTime", lastChangedTime); // Save the time since last change
    prefs.end();

    Serial.println("Gate state saved"); // Debugging statement to confirm that the state has been saved
}

void OnBoardLEDOpen()
{
    if (!gateOpen) { 
        digitalWrite(OnBoardLED, HIGH);
        delay(1000);
        digitalWrite(OnBoardLED, LOW);
        delay(1000);
    } 
    else {
        digitalWrite(OnBoardLED, HIGH);
        delay(100);
        digitalWrite(OnBoardLED, LOW);
        delay(100);
    }
    
}

void OnBoardLEDClose()
{
    if (gateOpen) {
        OnBoardLEDOpen();
    } 
    else {
        digitalWrite(OnBoardLED, HIGH);
    }
    
}

void OnBoardLEDTransition()
{
    digitalWrite(OnBoardLED, HIGH);
    delay(100);
    digitalWrite(OnBoardLED, LOW);
    delay(100);
    digitalWrite(OnBoardLED, HIGH);
    delay(100);
    digitalWrite(OnBoardLED, LOW);
    delay(100);
}

void openGate()
{
    Serial.println("Opening Gate, please wait...");
    OnBoardLEDTransition(); // Indicate gate opening with LED transition
    digitalWrite(closeOUTPUT, LOW);
    digitalWrite(openOUTPUT, HIGH);
    delay(2000); // Keep the openOUTPUT pin HIGH for 2 seconds to allow the gate to open
    digitalWrite(openOUTPUT, LOW); // Comment out to keep the openOUTPUT pin HIGH for the duration of the gate opening process. Just a test
    OnBoardLEDOpen();
    Serial.println("Gate Opened");
    addEvent(
    getTimeStamp() +
    " Gate Opened");
}

void closeGate()
{
    Serial.println("Closing Gate, please wait...");
    OnBoardLEDTransition(); // Indicate gate closing with LED transition
    digitalWrite(openOUTPUT, LOW);
    digitalWrite(closeOUTPUT, HIGH);
    delay(2000); // Keep the closeOUTPUT pin HIGH for 2 seconds to allow the gate to close
    digitalWrite(closeOUTPUT, LOW);
    OnBoardLEDClose();
    Serial.println("Gate Closed");
    addEvent(
        getTimeStamp() +
        " Gate Closed");
}


void startUpManager()
{
    Serial.println();
    Serial.println("================================");
    Serial.println("GateKeeper Starting");
    Serial.print("IP Address : ");
    Serial.println(WiFi.localIP());
    Serial.print("Gate State : ");
    Serial.println(gateOpen ? "OPEN" : "CLOSED");
    Serial.println("================================");
}

// Initialize the gate interface
void gateInit()
{
    pinMode(HomeKit_Cmd, INPUT_PULLDOWN); // Set the command pin as input with pull-down resistor
    pinMode(openOUTPUT, OUTPUT); // Set the open output pin as output
    pinMode(closeOUTPUT, OUTPUT); // Set the close output pin as output
    pinMode(OnBoardLED, OUTPUT); // Set the LED pin as output
    // pinMode(groundExtVolt1, OUTPUT_OPEN_DRAIN); // Set the ground external voltage pin as input
    // pinMode(groundExtVolt2, OUTPUT); // Set the ground external voltage2 pin as OUTPUT --- Test


    loadGateState(); // Load the saved gate state from preferences

}

// Update the Gate state based on the command pin input
void gateUpdate()
{
    bool currentSignalState = digitalRead(HomeKit_Cmd);
    unsigned long currntSeconds = millis() / 1000; // Get the current time in seconds
    unsigned long elapsed = currntSeconds - lastChangedTime; // Calculate the time since the last change

    // Debugging output to Serial Monitor to monitor the current signal state and gate state
    Serial.print(getTimeStamp()); // Print the current timestamp for debugging
    Serial.print("  || Input = ");
    Serial.print(currentSignalState);
    Serial.print(" Gate State = ");
    Serial.print(gateOpen ? "OPEN" : "CLOSED");
    Serial.print(" (Last changed: ");
    Serial.print(elapsed);
    Serial.println(" s ago)");

    // Check for a rising edge on the command pin (transition from LOW to HIGH)
    if((currentSignalState == HIGH && previousSignalState == LOW) or 
    (webOpenCommand == true) or (webCloseCommand == true))
    {
        Serial.println("COMMAND RECEIVED");
        gateOpen = !gateOpen;
        unsigned long currentseconds = millis() / 1000; // Update the current time in seconds
        lastChangedTime = currentseconds; // Update the last changed time in seconds
        if(gateOpen)
            openGate();
        else
            closeGate();
        saveGateState();
    }

    if (isGateOpen()) {
        OnBoardLEDOpen();
    } else {
        OnBoardLEDClose();
    }
    previousSignalState = currentSignalState;

    delay(500);
}

bool isGateOpen()
{
    return gateOpen;
}

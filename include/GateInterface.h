#ifndef GATE_INTERFACE_H
#define GATE_INTERFACE_H

void gateInit();
void gateUpdate();
void openGate();
void closeGate();
void startUpManager();

bool isGateOpen(); // Function to check if the gate is open

#endif
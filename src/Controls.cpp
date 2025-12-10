#include "Controls.h"
#include <Arduino.h>


Controls::Controls(int pinUp, int pinDown) : pinUp(pinUp), pinDown(pinDown) {
    leftUp = false;
    leftDown = false;
    lastCmdLeft = 0;
    initControls();
}

void Controls::initControls() {
    pinMode(pinUp, INPUT_PULLUP);
    pinMode(pinDown, INPUT_PULLUP);
}


void Controls::readControl(){
    if (digitalRead(pinUp) == LOW) {           // Leer botón UP
        leftUp = true;                  
        leftDown = false;
        lastCmdLeft = millis();
    }
    else if (digitalRead(pinDown) == LOW) {    // Leer botón DOWN
        leftDown = true;
        leftUp = false;
        lastCmdLeft = millis();
    }
    else {                                      // Ningún botón presionado
        leftUp = false;                     
        leftDown = false;
    }
}
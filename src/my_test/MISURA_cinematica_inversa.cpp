#include <Arduino.h>

// FARE IL CLEAN PRIMA DI OGNI COMPILAZIONE
// sporco trucco per accedere ai membri privati di tutto il controller

#define private public
#include "controller.hpp"
#undef private



void setup() {
    Serial.begin();
    delay(500);

    Controller.init();
    Controller.pid_stop();
    //Controller.muovi(0);
}

void loop() {

    float alfa=random(1,100);
    int velocita= random(1,200);
    float omega = random(1,10);
    float vas, vps, vpd, vad;

    unsigned long int prima = micros(),delta;
    Controller.cinematica_inversa(alfa, velocita,omega, vas, vps, vpd, vad);
    delta= micros() - prima;
    Serial.println(vas+vpd+vps+vad);
    Serial.println();
    Serial.println(delta);
    delay (1000);
      
}


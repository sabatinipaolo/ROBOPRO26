#include <Arduino.h>

// FARE IL CLEAN PRIMA DI OGNI COMPILAZIONE
// sporco trucco per accedere ai membri privati di tutto il controller

#define private public
#include "controller.hpp"
#undef private

#ifndef __FPU_USED
#warning "FPU non definito"
#elif __FPU_USED == 0
#warning "FPU non abilitato (__FPU_USED == 0)"
#endif

void setup() {
    Serial.begin();
    delay(500);

    Controller.init();
    Controller.pid_stop();
    //Controller.muovi(0);
}

void loop() {
    const int N = 1000;
    volatile float accum = 0.0f;
    float vas, vps, vpd, vad;

    // Warm-up: 10 chiamate fuori dalla misura
    for (int i = 0; i < 10; i++) {
        float alfa = (float)(i % 100) + 1.0f;
        int velocita = (i % 200) + 1;
        float omega = (float)(i % 10) + 1.0f;
        Controller.cinematica_inversa(alfa, velocita, omega, vas, vps, vpd, vad);
        accum += vas + vps + vpd + vad;
    }

    unsigned long t0 = micros();
    for (int i = 0; i < N; i++) {
        float alfa = (float)(i % 100) + 1.0f;      // input variabile, costo trascurabile
        int velocita = (i % 200) + 1;
        float omega = (float)(i % 10) + 1.0f;
        Controller.cinematica_inversa(alfa, velocita, omega, vas, vps, vpd, vad);
        accum += vas + vps + vpd + vad;            // accumula: impedisce l'eliminazione
    }
    unsigned long delta = micros() - t0;

    Serial.print("tempo per chiamata (us): ");
    Serial.println((float)delta / N, 4);           // media, con 4 decimali

    delay(1000);
}

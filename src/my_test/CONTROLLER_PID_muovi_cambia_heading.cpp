#include <Arduino.h>
#include "oled.hpp"

#define private public
#include "controller.hpp"
#undef private

#include "motori.hpp"

#include "bussola.hpp"

constexpr int DIR_ZERO_GRADI = 0;
constexpr int DIR_90_GRADI = 1;
constexpr int FINITO = 2;

unsigned long int delta_t = 1000;
int stato;

void setup()
{
    Oled.begin();
    // Serial.begin();
    delay(100);

    Controller.init();
    Controller.pid_begin();

    stato = DIR_ZERO_GRADI;
    Controller.muovi(0,80);
    Oled.stampa4float( 0,0,0,0);
}

unsigned long int last_ora = millis();

void loop()
{

    unsigned long int ora = millis();
    if ((ora - last_ora > delta_t) and (stato != FINITO))
    {

        switch (stato)
        {
        case DIR_ZERO_GRADI:
            stato = DIR_90_GRADI;
            Controller.cambia_heading(90);
            last_ora = millis();
            Oled.stampa4float(90,90,90,90);
            break;

        case DIR_90_GRADI:
            stato = FINITO;
            Controller.stop();
            last_ora = millis();
            Oled.stampa4float( -1 ,-1,-1,Controller.heading_target);

            break;

        default:
            break;
        }
    }

    Controller.cose_che_deve_fare_nel_loop();

    // Controller.ISR_PID(); //pre debug, escludi pid()
    // if (!finito)
    // {
    //     Controller.cose_che_deve_fare_nel_loop();
    //     Controller.muovi(0);
    //     delay(1500);

    //     Controller.cambia_heading(45);
    //     Controller.cose_che_deve_fare_nel_loop();
    //     delay(1500);

    //     // Controller.cambia_heading(90);
    //     // Controller.cose_che_deve_fare_nel_loop();
    //     // delay(500);

    //     // Controller.cambia_heading(135);
    //     // Controller.cose_che_deve_fare_nel_loop();
    //     // delay(500);

    //     // Controller.cambia_heading(180);
    //     // Controller.cose_che_deve_fare_nel_loop();
    //     // delay(500);
    //     Controller.stop();
    //     Controller.pid_stop();
    //     finito = true;
    // }
}

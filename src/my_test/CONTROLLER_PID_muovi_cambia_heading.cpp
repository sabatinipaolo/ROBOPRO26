#include <Arduino.h>
#include "oled.hpp"

#define private public
#include "controller.hpp"
#undef private

#include "motori.hpp"

#include "bussola.hpp"

void setup()
{
    Oled.begin();
    Serial.begin();
    delay(100);

    Controller.init();
    Controller.pid_begin();
    Controller.muovi(0);
    delay(1500);

    Controller.cambia_heading(45);
    Controller.cose_che_deve_fare_nel_loop();
    delay(1500);
    Controller.stop();

}
bool finito = false;
void loop()
{ // Controller.ISR_PID(); //pre debug, escludi pid()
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
    Controller.cose_che_deve_fare_nel_loop();
    delay(11);
}

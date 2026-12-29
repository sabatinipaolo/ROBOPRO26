#include <Arduino.h>
#include "oled.hpp"

#define private public
#include "controller.hpp"
#undef private

#include "motori.hpp"

#include "bussola.hpp"
int stato;
unsigned long int ultimo_ora = millis();
void setup()
{
    Oled.begin();
    Serial.begin();
    delay(100);

    Controller.init();
    Controller.pid_begin();

    ultimo_ora = millis();
}
unsigned long int delta_t = 2000;
void loop()
{
    unsigned long int ora = millis();
    unsigned long int t_trascorso = ora - ultimo_ora;

    if ((t_trascorso < delta_t))
    {
        Controller.muovi(0, 50);
    }
    else if ((delta_t <= t_trascorso) && (t_trascorso < 2 * delta_t))
    {
        Controller.muovi(90, 50);
    }
    else if ((delta_t <= 2 * t_trascorso) && (t_trascorso < 3 * delta_t))
    {
        Controller.muovi(180, 50);
    }
    else if ((delta_t <= 3 * t_trascorso) && (t_trascorso < 4 * delta_t))
    {
        Controller.muovi(-90, 50);
    }
    else
    {
        Controller.stop();
        delay(500);
        ultimo_ora = millis();
    }

    Controller.cose_che_deve_fare_nel_loop();
}

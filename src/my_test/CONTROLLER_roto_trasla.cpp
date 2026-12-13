#include <Arduino.h>
#include "controller.hpp"
#include "motori.hpp"
#include "oled.hpp"
void setup()
{
    Oled.begin();
      Controller.roto_trasla_max(0,100);
}

void loop()
{
    Oled.stampa4float(Motore_AS.get_RPM(),Motore_AD.get_RPM(),
                      Motore_PS.get_RPM(),Motore_PD.get_RPM());

    Controller.aggiorna_RPM_dei_quattro_motori();

    delay(11);
}


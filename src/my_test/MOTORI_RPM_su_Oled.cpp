#include <Arduino.h>
#include "motori.hpp"
#include "robopropin.h"
#include "oled.hpp"

void ISR_encoder_Motore_AD()
{
    Motore_AD.ISR_encoder();
}

void ISR_encoder_Motore_PD()
{
    Motore_PD.ISR_encoder();
}

void ISR_encoder_Motore_PS()
{
    Motore_PS.ISR_encoder();
}

void ISR_encoder_Motore_AS()
{
    Motore_AS.ISR_encoder();
}

void setup()
{
    Oled.begin();

    attachInterrupt(digitalPinToInterrupt(PIN_ENC_AD1), ISR_encoder_Motore_AD, RISING);
    attachInterrupt(digitalPinToInterrupt(PIN_ENC_PD1), ISR_encoder_Motore_PD, RISING);
    attachInterrupt(digitalPinToInterrupt(PIN_ENC_PS1), ISR_encoder_Motore_PS, RISING);
    attachInterrupt(digitalPinToInterrupt(PIN_ENC_AS1), ISR_encoder_Motore_AS, RISING);

    for (int i = 0; i < 4; i++)
    {
        Motori[i].muovi(-50);
    }
}

void loop()
{
    Oled.stampa4float(Motore_AS.get_RPM(), Motore_AD.get_RPM(),
                      Motore_PS.get_RPM(), Motore_PD.get_RPM());

    for (int i = 0; i < 4; i++)
    {
        Motori[i].aggiorna_lettura_rpm();
    }
}

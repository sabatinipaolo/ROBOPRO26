#include <Arduino.h>
#define private public
#include "controller.hpp"
#include "motori.hpp"

#undef private

#include "oled.hpp"

#define per4 for (int i = 0; i < 4; i++)

void setup()
{

    Oled.begin();
    Controller.init();
    Controller.pid_stop();
}
constexpr int NUM_LETTURE = 20;
constexpr int PWM_INIZIO = -255;
constexpr int PWM_FINE = 255;
constexpr int PWM_DELTA = 15 ; 
float rpm_m[4][255] = {0.0f};

int pwm = PWM_INIZIO;
int index_pwm = 0;
void loop()
{
    if (pwm <= PWM_FINE)
    {
        Oled.stampa4float(pwm, pwm, pwm, pwm);

        // attua ai 4 motori la pwm
        per4 Motori[i].attua_pwm(pwm);
        delay(500); // per stabilizzare la velocita' dopo rampa

        // somma le rpm per ogni motore
        for (int lettura = 0; lettura < NUM_LETTURE; lettura++)
        {
            Controller.aggiorna_RPM_dei_quattro_motori();

            per4 rpm_m[i][index_pwm] += Motori[i].get_RPM();

            delay(100); // intervallo tra una lettura e l'altra;
        };
        // calcola la media delle letture p.o motore
        per4 rpm_m[i][index_pwm] /= NUM_LETTURE;


        // stoppa i motori per il prossimo passo
        per4 Motori[i].stop();
        delay(1000);
        pwm += PWM_DELTA;
        index_pwm++;
    }
    else
    {
        for (int i_pwm = 0, pwm=PWM_INIZIO ; pwm<=PWM_FINE; i_pwm++ ,pwm += PWM_DELTA ){
            Serial.print(pwm);
            Serial.print("\t");
            per4 {
                Serial.print( rpm_m[i][i_pwm] ,0 );
                Serial.print("\t");
            }
            Serial.println();
        }

        delay(5000);
        Serial.println("\n\n***************************************\n\n");
    }
}

#include <Arduino.h>
#include "controller.hpp"
#include "oled.hpp"
#include "motori.hpp"

void setup()
{   
    Oled.begin();  //BUG collisione su I2C!!
    //Serial.begin();
    delay(10);

    Controller.init();
    Controller.pid_begin();
    Controller.muovi(0);
    //Controller.muovi(0,100);
}
float f=0;
void loop()
{
    
    Oled.stampa4float(Motore_AS.get_RPM(),Motore_AD.get_RPM(),
                      Motore_PS.get_RPM(),Motore_PD.get_RPM());

    Controller.aggiorna_RPM_dei_quattro_motori();
    
    Controller.cose_che_deve_fare_nel_loop();

}


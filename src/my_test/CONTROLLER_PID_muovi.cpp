#include <Arduino.h>
#include "oled.hpp"

//grezzo e sporco trick per accedere ai mebri privati di controller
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
    Controller.muovi(5);
    //Controller.muovi(-0.0f,80.0f);
    //Controller.stop();
   
}
float f=0;
void loop()
{
    
    Oled.stampa4float(Motore_AS.get_RPM(),Motore_AD.get_RPM(),
                      Motore_PS.get_RPM(),Motore_PD.get_RPM());

    Controller.aggiorna_RPM_dei_quattro_motori();
    
    Controller.cose_che_deve_fare_nel_loop();


/*     Serial.print("Heading target = "); Serial.println(Controller.heading_target);
    Serial.print("alfa = "); Serial.println(Controller.alfa);
    Serial.print("velocita = "); Serial.println(Controller.velocita);
    //Serial.print("omega"); Serial.println(Controller.omega);
    
    Serial.print("usa velmax = "); Serial.println(Controller.usa_la_massima_velocita);
    
    Serial.print("output_pid = "); Serial.println(Controller.output_pid_omega);
    Serial.print("angolo     = "); Serial.println(Bussola.get_angolo());
    
    Serial.println("-------------------------"); */
    delay(10);
    

}


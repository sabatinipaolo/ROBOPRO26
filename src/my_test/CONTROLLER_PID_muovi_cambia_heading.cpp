#include <Arduino.h>
#include "oled.hpp"

#include "controller.hpp"

#include "motori.hpp"

#include "bussola.hpp"

void setup()
{   
    Oled.begin();  
    Serial.begin();
    delay(100);

    Controller.init();
    Controller.pid_begin();
    
    delay(2000);
    //Controller.muovi(0);
    //Controller.muovi(0,80.0f);
    //Controller.stop();
    //delay(2000);
    //Controller.cambia_heading(45);
   
}
float f=0;

double normalizza_deg(double a) {
    double r = fmod(a + 180.0, 360.0);
    if (r < 0.0) r += 360.0;
    return r - 180.0;
}
float heading=0;
void loop()
{
    
    delay(2000);
    heading = normalizza_deg (heading+90);

    Controller.cambia_heading( heading );


    Oled.stampa4float(heading,0,0,0);
     
    
    Controller.cose_che_deve_fare_nel_loop();
    

}


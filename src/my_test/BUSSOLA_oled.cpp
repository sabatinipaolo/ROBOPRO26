#include <Arduino.h>
#include "bussola.hpp"
#include "oled.hpp"



void setup(void)
{ Oled.begin();
  Bussola.begin();
}


void loop(void)
{
  Bussola.aggiorna_angolo();
  Oled.stampa4float( Bussola.get_angolo(),0,0,0);
  delay(10);
}
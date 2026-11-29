#include "bussola.hpp"

void Bussola_class::begin()
{
  if (!Adafruit_BNO055::begin())
  {
    pinMode(LED_BUILTIN, OUTPUT);
    /* There was a problem detecting the BNO055 ... check your connections */
    while (1)
    {
      digitalWrite(LED_BUILTIN, HIGH);
      delay(300);
      digitalWrite(LED_BUILTIN, LOW);
      delay(300);
    };
  };

  Bussola.setExtCrystalUse(true);
}

void Bussola_class::aggiorna_angolo()
{
  sensors_event_t event;
  Bussola.getEvent(&event);
  Serial.println(event.orientation.x);
  float beta =  event.orientation.x;
  angolo= (event.orientation.x >180 )? beta - 360.0 : beta ; 
  angolo=-angolo;
}

Bussola_class Bussola;

#include "bussola.hpp"

void Bussola_class::begin()
{
  if (!Adafruit_BNO055::begin(OPERATION_MODE_IMUPLUS))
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

  angolo = -((event.orientation.x > 180) ? event.orientation.x - 360.0 : event.orientation.x);
}

Bussola_class Bussola;

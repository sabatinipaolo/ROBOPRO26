#ifndef BUSSOLA_HPP
#define BUSSOLA_HPP

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>

class Bussola_class : public Adafruit_BNO055
{
public:
    Bussola_class() : Adafruit_BNO055(55, 0x28, &Wire), angolo(0) {}
    void begin();
    float get_angolo() { return angolo;} 
    void aggiorna_angolo();
    // void init();

private:
    float angolo;
};
extern Bussola_class Bussola;
#endif

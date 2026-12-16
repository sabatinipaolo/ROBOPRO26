#include <Arduino.h>
#include "controller.hpp"
#include "bussola.hpp"
#include "oled.hpp"
void setup()
{   Controller.init();
    Oled.begin();  //BUG collisione su I2C!!
    Serial.begin();
    delay(10);
    //Controller.muovi(0);
    Controller.stop();
}
float f=0;
void loop()
{
    
    // Serial.print("attuale=");
    // Serial.println(Bussola.get_angolo());
    // Serial.print("outpid=");
    // Serial.println(Controller.output_pid_omega);
    Oled.stampa4float(Controller.heading_attuale,Bussola.get_angolo(),Controller.output_pid_omega,1); //BUG collisione su I2C!!

    Controller.cose_che_deve_fare_nel_loop();
    delay(10);
}

/* al momento del commit 291e98b892b0522124e1cf75e8c705d67e84a3f0 
   la ISR del pid collegata al timer aggiorna l'angolo della Bussola
   il che significa una lettura su i2c che può avvenire in modo asincrono 
   con l'accesso dell'oled creando una collisisone sul bus
   generando un errore non gestito dal stm32duino:
   I2c negozia poco o niente nel caso di una collisione viene "Trappata" 
   poi sarebbe a carico del programmatore scivere un protocollo MAC (csma/cd !?)
   Migliorie : hardware , multiplexer i2c ?
   software : 
   -1) nell'isr solo calcolo PID e aggiormnamento angolo nel loop principale,
       ma nel pid.compute() perdi "freschezza" del valore dell'angolo,
       inserire flag(s) per gestire la situazione 
          angolo da aggiornare ( usato dal pid.compute )
   -2) gestire la bussola con interrupt!!
          nel suo isr  gestisce un flag angolo_pronto o giù di li'
   -3) Utilizzare DMA per lliberare la cpu dalla lettura del bus i2c (e velociz
       zare la routine (non ne sono sicuro al 100%))
   */
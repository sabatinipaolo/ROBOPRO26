#include <Arduino.h>
#include "controller.hpp"
#include "motori.hpp"
#include "robopropin.h"
#include "bussola.hpp"
#include <functional>

constexpr float pi = 3.14159265358979323846;
constexpr float quarantacinque_rad = 45 * pi / 180.0f;


Controller_class::Controller_class() :
    alfa(0),velocita(0),vas(0),vps(0),vpd(0),vad(0),
    usa_la_velocita_massima(false), 
    heading_attuale(0), heading_target(0), 
    PID_angolo(&heading_attuale, &output_pid_omega, &heading_target)
{
    //init();
};

void Controller_class::init()
{
    Bussola.begin();
    for (int i = 0; i < 4; i++)
        Motori[i].stop();
    // TODO testare Motore_XX.pin_enc1 per eliminare PIN_ENC e include roboproppin.h
    attachInterrupt(digitalPinToInterrupt(PIN_ENC_AD1), ISR_encoder_Motore_AD, RISING);
    attachInterrupt(digitalPinToInterrupt(PIN_ENC_PD1), ISR_encoder_Motore_PD, RISING);
    attachInterrupt(digitalPinToInterrupt(PIN_ENC_PS1), ISR_encoder_Motore_PS, RISING);
    attachInterrupt(digitalPinToInterrupt(PIN_ENC_AS1), ISR_encoder_Motore_AS, RISING);


    PID_angolo.SetSampleTimeUs(INTERVALLO_CAMPIONAMENTO_PID * 1000);
    //PID_angolo.SetOutputLimits(- ZONA_PER_CORREZIONE_ANGOLARE,ZONA_PER_CORREZIONE_ANGOLARE );
    PID_angolo.SetOutputLimits(- 100,100 );
    PID_angolo.SetMode(QuickPID::Control::timer);
    PID_angolo.SetTunings(2.5f, 0.0f, 0.0f); //TODO: fare il tuning preciso
    
    Timer_per_pid = new HardwareTimer(TIM9); // TODO: definire alias per TIM9 e spostare in robopin.h

    Timer_per_pid->setOverflow(1000 / INTERVALLO_CAMPIONAMENTO_PID, HERTZ_FORMAT);
    
    //per passare una funzione non statica si usa il bind (o lambda che cattura this...)  
    Timer_per_pid->attachInterrupt(std::bind(&Controller_class::ISR_PID, this));
    
}

void Controller_class::stop()
{
    velocita = vas = vps = vpd = vad = 0;
    heading_target = heading_attuale; // TODO: e' corretto?? se lo fermo metre e' storto?
    for (int i = 0; i < 4; i++)
        Motori[i].stop();
}

void Controller_class::muovi(float alfa){
    this->alfa=alfa;
    this->velocita=VELOCITA_CROCIERA ;//in realta' non serve, perché poi sara' attua la "massima ruota" 
    usa_la_velocita_massima= true;

    velocita_motori_da_cinematica_inversa_traslazione(alfa,1); 
    normalizza_velocita_motori_al_massimo();
    attua(vas,vps,vpd,vad);
    //TODO: reset pid?!
}

void Controller_class::normalizza_velocita_motori_al_massimo()
{
    float max = std::max({abs(vas), abs(vps), abs(vpd), abs(vad) });

    float k = VELOCITA_CROCIERA / max;
    vad = vad * k;
    vps = vps * k;
    vas = vas * k;
    vpd = vpd * k;
}

void Controller_class::muovi(float alfa, float velocita)
{
    this->alfa=alfa;
    this->velocita=velocita;//in realta' non serve, perché poi sara' attua la "massima ruota" 
    usa_la_velocita_massima=false;

    velocita_motori_da_cinematica_inversa_traslazione(alfa,velocita);
    attua(vas,vps,vpd,vad);
};

void Controller_class::muovi(float alfa, float velocita, float omega)
{   //TODO: disabilitare il pid? certo l'intestazione 
    //      cambia ad una velocità omega,
    //      il pid agisce  
    
    this->velocita = velocita;
    this->alfa=alfa;
    usa_la_velocita_massima=false;

    velocita_motori_da_cinematica_inversa_traslazione_rotazione(alfa, velocita,omega);
    attua(vas, vps, vpd, vad);
    
}
void Controller_class::cambia_heading(float alfa) {
    heading_target= alfa;
};

/* adottata convenzione  ROS vedi: https://control.ros.org/rolling/doc/ros2_controllers/doc/mobile_robot_kinematics.html#omnidirectional-wheeled-mobile-robots
                          ^  x
              alpha >0   =0    alpha<0
                          |
          mot_0    +      |      -    mot_3
                  /       |       \
                 -        |        +
     y                    |
    <---------------------+----------------        
                          |     
                          |        
          mot_1  +        |        -  mot_2
                  \       |       / 
                   -      |      +
*/

void Controller_class::velocita_motori_da_cinematica_inversa_traslazione(float alfa, float velocita)
{
    float alfa_rad = alfa * pi / 180.0f;
    float heading_rad = heading_target * pi /180.0f;
    vas =   velocita * cos(alfa_rad + quarantacinque_rad - heading_rad);
    vpd =  -vas;
    vad =  -velocita * sin(alfa_rad + quarantacinque_rad - heading_rad);
    vps =  -vad;
}

void Controller_class::velocita_motori_da_cinematica_inversa_traslazione_rotazione(float alfa, float velocita, float omega)
{
    velocita_motori_da_cinematica_inversa_traslazione(alfa,velocita);

    vas -=  omega;
    vps -=  omega;
    vpd -=  omega;
    vad -=  omega;
}

void Controller_class::attua(float vas, float vps, float vpd, float vad){   

    Motore_AD.muovi(vad);
    Motore_PD.muovi(vpd);
    Motore_AS.muovi(vas);
    Motore_PS.muovi(vps);
}





void Controller_class::ISR_encoder_Motore_AD()
{
    Motore_AD.ISR_encoder();
}

void Controller_class::ISR_encoder_Motore_PD()
{
    Motore_PD.ISR_encoder();
}

void Controller_class::ISR_encoder_Motore_PS()
{
    Motore_PS.ISR_encoder();
}

void Controller_class::ISR_encoder_Motore_AS()
{
    Motore_AS.ISR_encoder();
}

void Controller_class::aggiorna_RPM_dei_quattro_motori()
{ // dura circa 7 -8  us (microsecondi) //TODO: verificare
    for (int i = 0; i < 4; i++)
    {
        Motori[i].aggiorna_lettura_rpm();
    }
}
void Controller_class::ISR_PID()
{
    heading_attuale= Bussola.get_angolo();

    if ( abs(heading_attuale - heading_target) < 1 )
        output_pid_omega = 0; 
    else
        PID_angolo.Compute();

    velocita_motori_da_cinematica_inversa_traslazione(alfa,velocita);

    if ( usa_la_velocita_massima ){
        normalizza_velocita_motori_al_massimo();    
    }

    attua(vas=vas - output_pid_omega, vps=vps - output_pid_omega, vpd=vpd - output_pid_omega, vad=vad - output_pid_omega);
}

void Controller_class::cose_che_deve_fare_nel_loop()
{   //TODO: una volta che la bussola sara' gestita da un INT 
    //      puoi inserire uno stato per verificare 
    //      se e' veramente necessario leggere su i2c
    //      e sprecare cicli macchina ...
    // VERIFICARE se aggiorna angolo dura sufficientemente poco 
    //      da  essere inerita nell'isr del pid
    //       e risolvere il jitter  
    Bussola.aggiorna_angolo();
}

Controller_class Controller;











///   DEPRECATI 
/*            N
         NO   |   NE
            \   /
       O   --   --   E
            /   \
         SO   |   SE
              S  
*/

void Controller_class::trasla_nord(int pwm){
    Motore_AS.muovi(pwm);
    Motore_PS.muovi(pwm);
    Motore_PD.muovi(-pwm);
    Motore_AD.muovi(-pwm);
};

void Controller_class::trasla_nord_est(int pwm){
    Motore_AS.muovi(pwm);
    Motore_PS.muovi(0);
    Motore_PD.muovi(-pwm);
    Motore_AD.muovi(0);
};

void Controller_class::trasla_est(int pwm){
    Motore_AS.muovi(pwm);
    Motore_PS.muovi(-pwm);
    Motore_PD.muovi(-pwm);
    Motore_AD.muovi(pwm);  
};

void Controller_class::trasla_sud_est(int pwm){
    Motore_AS.stop();
    Motore_PS.muovi(-pwm);
    Motore_PD.stop();
    Motore_AD.muovi(pwm);  
};

void Controller_class::trasla_sud(int pwm)
{
    Motore_AS.muovi(-pwm);
    Motore_PS.muovi(-pwm);
    Motore_PD.muovi(pwm);
    Motore_AD.muovi(pwm);
};

void Controller_class::trasla_sud_ovest(int pwm)
{
    Motore_AS.muovi(-pwm);
    Motore_PS.muovi(0);
    Motore_PD.muovi(pwm);
    Motore_AD.muovi(0);
};

void Controller_class::trasla_ovest(int pwm)
{
    Motore_AS.muovi(-pwm);
    Motore_PS.muovi(pwm);
    Motore_PD.muovi(pwm);
    Motore_AD.muovi(-pwm);
};

void Controller_class::trasla_nord_ovest(int pwm){
    Motore_AS.stop();
    Motore_PS.muovi(pwm);
    Motore_PD.stop();
    Motore_AD.muovi(-pwm);  
};



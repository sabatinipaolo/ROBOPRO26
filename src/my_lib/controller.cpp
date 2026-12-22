#include <Arduino.h>
#include "controller.hpp"
#include "motori.hpp"
#include "robopropin.h"
#include "bussola.hpp"
#include <functional>

constexpr float pi = 3.14159265358979323846;
constexpr float quarantacinque_rad = 45 * pi / 180.0f;


Controller_class::Controller_class() :
    alfa(0),velocita(0),usa_la_massima_velocita(false), 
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
    PID_angolo.SetOutputLimits(- Motore::ZONA_PER_CORREZIONE_ANGOLARE,Motore::ZONA_PER_CORREZIONE_ANGOLARE );
    PID_angolo.SetMode(QuickPID::Control::timer);
    PID_angolo.SetControllerDirection(QuickPID::Action::reverse);
    PID_angolo.SetTunings(1, 0.0, 0.0); //batterie, maxpwm 
    //PID_angolo.SetTunings(0.01, 0.0, 0.0); //batterie, max_pwm 200 : abbastanza bene
    //PID_angolo.SetTunings(0.0250, 0.0, 0.0); //batterie, max_pwm 200 : bene
    
    
    Timer_per_pid = new HardwareTimer(TIM9); // TODO: definire alias per TIM9 e spostare in robopin.h

    Timer_per_pid->setOverflow(1000 / INTERVALLO_CAMPIONAMENTO_PID, HERTZ_FORMAT);
    
    //per passare una funzione non statica si usa il bind (o lambda che cattura this...)  
    Timer_per_pid->attachInterrupt(std::bind(&Controller_class::ISR_PID, this));
    
}

void Controller_class::stop(){
        velocita=0;
        usa_la_massima_velocita=false;
        heading_target=heading_attuale; //TODO: e' corretto?? se lo fermo metre e' storto?
        for (int i=0 ; i<4; i++) 
            Motori[i].stop();
    }

void Controller_class::muovi(float alfa){
    this->alfa=alfa;
    this->velocita=VELOCITA_CROCIERA ;//in realta' non serve, perché poi sara' attua la "massima ruota" 
    this->usa_la_massima_velocita=true;

    float vas,vps,vpd,vad;
    cinematica_inversa_traslazione(alfa,1,vas,vps,vpd,vad); 
    normalizza_al_massimo(vas,vps,vpd,vad);
    attua(vas,vps,vpd,vad);
    //TODO: reset pid?!
}

void Controller_class::normalizza_al_massimo(float &vas, float &vps, float &vpd, float &vad)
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
    this->usa_la_massima_velocita=false;

    float vas,vps,vpd,vad;
    cinematica_inversa_traslazione(alfa,velocita,vas,vps,vpd,vad);
    attua(vas,vps,vpd,vad);
};

void Controller_class::muovi(float alfa, float velocita, float omega)
{   //TODO: disabilitare il pid? certo l'intestazione 
    //      cambia ad una velocità omega,
    //      il pid agisce  
    this->velocita = velocita;
    this->alfa=alfa;
    this->usa_la_massima_velocita = false;

    float vas, vps, vpd, vad;
    cinematica_inversa_traslazione(alfa, velocita, vas, vps, vpd, vad);
    cinematica_inversa_aggiunge_angolare( omega, vas, vps, vpd, vad );

    attua(vas, vps, vpd, vad);
};

void Controller_class::cinematica_inversa_aggiunge_angolare(float omega,float & vas, float & vps, float & vpd, float & vad)
{
    vas += omega;
    vps += omega;
    vpd += omega;
    vad += omega;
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

void Controller_class::cinematica_inversa_traslazione(float alfa, float velocita, float &vas, float &vps, float &vpd, float &vad)
{
    float alfa_rad = alfa * pi / 180.0f;
    vas =   velocita * cos(alfa_rad + quarantacinque_rad);
    vpd =  -vas;
    vad =  -velocita * sin(alfa_rad + quarantacinque_rad);
    vps =  -vad;
}

void Controller_class::attua(float vas, float vps, float vpd, float vad){   

    Motore_AD.muovi(vad);
    Motore_PD.muovi(vpd);
    Motore_AS.muovi(vas);
    Motore_PS.muovi(vps);
}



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
        {output_pid_omega = 0; return;}
   
    PID_angolo.Compute();

    float vas, vps, vpd, vad;
    if (usa_la_massima_velocita)
    {
        cinematica_inversa_traslazione(alfa, 1 , vas, vps, vpd, vad);
        normalizza_al_massimo(vas, vps, vpd, vad);
        cinematica_inversa_aggiunge_angolare(output_pid_omega, vas, vps, vpd, vad);
    }
    else
    {
        cinematica_inversa_traslazione(alfa, velocita, vas, vps, vpd, vad);
        cinematica_inversa_aggiunge_angolare(output_pid_omega, vas, vps, vpd, vad);
    }

    attua(vas, vps, vpd, vad);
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

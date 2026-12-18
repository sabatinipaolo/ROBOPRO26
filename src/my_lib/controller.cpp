#include <Arduino.h>
#include "controller.hpp"
#include "motori.hpp"
#include "robopropin.h"
#include "bussola.hpp"
#include <functional>

constexpr float radice2_su2 = 0.70710678118654752440084436210485;
constexpr float pi = 3.14159265358979323846;
constexpr float quarantacinque_rad = 45 * pi / 180.0f;


Controller_class::Controller_class() :in_moto(0), heading_attuale(0), heading_target(0), PID_angolo(&heading_attuale, &output_pid_omega, &heading_target)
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
    PID_angolo.SetOutputLimits(-255, 255);
    PID_angolo.SetMode(QuickPID::Control::timer);
    PID_angolo.SetControllerDirection(QuickPID::Action::reverse);
    //PID_angolo.SetTunings(0.05, 0.0, 0.0); //batterie, maxpwm 
    //PID_angolo.SetTunings(0.01, 0.0, 0.0); //batterie, max_pwm 200 : abbastanza bene
    //PID_angolo.SetTunings(0.0250, 0.0, 0.0); //batterie, max_pwm 200 : bene
      PID_angolo.SetTunings(0.0265, 0.0, 0.0); //batterie, max_pwm 200 : bene
    //PID_angolo.SetTunings(0.0281, 0.0, 0.0); //batterie, max_pwm 200 : oscilla
    //PID_angolo.SetTunings(0.0312, 0.0, 0.0); //batterie, max_pwm 200 : oscilla
   
    //PID_angolo.SetTunings(0.0375, 0.0, 0.0); //batterie, max_pwm 200 : oscilla
   
    
    Timer_per_pid = new HardwareTimer(TIM9); // TODO: definire alias per TIM9 e spostare in robopin.h

    Timer_per_pid->setOverflow(1000 / INTERVALLO_CAMPIONAMENTO_PID, HERTZ_FORMAT);
    
    //per passare una funzione non statica si usa il bind (o lambda che cattura this...)  
    Timer_per_pid->attachInterrupt(std::bind(&Controller_class::ISR_PID, this));
    
}

void Controller_class::stop(){
        in_moto = 0;
        velocita=0;
        usa_la_massima_velocita=false;
        heading_target=heading_attuale;
        for (int i=0 ; i<4; i++) 
            Motori[i].stop();
    }

void Controller_class::muovi(float alfa){
    in_moto=1;
    velocita=MAX_PWM;//in realta' non serve, perché poi sara' attuata la massima velocita' 
    usa_la_massima_velocita=true;

    float vas,vps,vpd,vad;
    cinematica_inversa_max(alfa,0,vas,vps,vpd,vad);
    attua(vas,vps,vpd,vad);
    //TODO: reset pid?!
}

void Controller_class::muovi(float alfa, int velocita)
{
    muovi(alfa, velocita, 0);
};
void Controller_class::muovi(float alfa, int velocita, float omega)
{   //TODO: disabilitare il pid? certo l'intestazione 
    //      cambia ad una velocità omega,
    //      il pid agisce  
    in_moto = 1;
    this->velocita = velocita;
    usa_la_massima_velocita = false;

    float vas, vps, vpd, vad;
    cinematica_inversa(alfa, velocita, omega, vas, vps, vpd, vad);
    attua(vas, vps, vpd, vad);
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

void Controller_class::cinematica_inversa( float alfa, int velocita, float omega, float & vas, float & vps, float & vpd, float & vad )
{
    float alfa_rad = alfa * pi / 180.0f;

    float coseno = velocita * cos(alfa_rad + quarantacinque_rad) * in_moto;
    float seno   = velocita * sin(alfa_rad + quarantacinque_rad) * in_moto;
    
    vad = -seno + omega;
    vps =  seno + omega;

    vas =  coseno + omega;
    vpd = -coseno + omega;

}
void Controller_class::cinematica_inversa_max(float alfa, float omega, float &vas, float &vps, float &vpd, float &vad)
{
    cinematica_inversa(alfa, 1, omega, vas, vps, vpd, vad);

    float max = std::max({abs(vad), abs(vps), abs(vas), abs(vpd)});
    if (max == 0)
        vad = vps = vas = vpd = 0;
    else
    {
        float k = MAX_PWM / max;
        vad = vad * k;
        vps = vps * k;
        vas = vas * k;
        vpd = vpd * k;
    }
}

void Controller_class::attua(float vas, float vps, float vpd, float vad){   
    Motore_AD.muovi(static_cast<int>(vad));
    Motore_PD.muovi(static_cast<int>(vpd));
    Motore_AS.muovi(static_cast<int>(vas));
    Motore_PS.muovi(static_cast<int>(vps));
}


void Controller_class::trasla(float alfa, int velocita)
{   //TODO: ottimizzare 
    
    float alfa_rad = alfa * pi / 180.0f;

    float cosa = cos(alfa_rad + quarantacinque_rad);
    float sina = sin(alfa_rad + quarantacinque_rad);

    int vad = static_cast<int>(-velocita * radice2_su2 * sina);
    int vps = -vad;

    int vas = static_cast<int>(velocita * radice2_su2 * cosa);
    int vpd = -vas;

    Motore_AD.muovi(vad);
    Motore_PD.muovi(vpd);
    Motore_AS.muovi(vas);
    Motore_PS.muovi(vps);
}

void Controller_class::roto_trasla(float alfa, int velocita, float omega)
{   //TODO: ottimizzare 
    
    float alfa_rad = alfa * pi / 180.0f;

    float cosa = cos(alfa_rad + quarantacinque_rad);
    float sina = sin(alfa_rad + quarantacinque_rad);

    float appo_sina=-velocita * sina;

    int vad = static_cast<int>(appo_sina + omega);
    int vps = static_cast<int>(-appo_sina + omega);

    float appo_cosa=velocita * cosa ;
    int vas = static_cast<int>(appo_cosa+omega);
    int vpd = static_cast<int>(-appo_cosa+omega);

    Motore_AD.muovi(vad);
    Motore_PD.muovi(vpd);
    Motore_AS.muovi(vas);
    Motore_PS.muovi(vps);
}

void Controller_class::trasla_max(float alfa)
{   //TODO: ottimizzare 
    
    float alfa_rad = alfa * pi / 180.0f;

    float cosa = cos(alfa_rad + quarantacinque_rad);
    float sina = sin(alfa_rad + quarantacinque_rad);

    int vad,vas,vps,vpd;

    if (abs(sina) > abs(cosa)) // TODO : trasformare in confronto su angolo ..
    {
        vad = -255;
        vps = -vad;
        vas = static_cast<int>(255 * cosa / sina);
        vpd = -vas;
    }
    else
    {
        vad = static_cast<int>(-255 * sina / cosa);
        vps = -vad;
        vas = 255;
        vpd = -vas;
    }

    Motore_AD.muovi(vad);
    Motore_PD.muovi(vpd);
    Motore_AS.muovi(vas);
    Motore_PS.muovi(vps);
}

void Controller_class::roto_trasla_max(float alfa, float omega)
{   //TODO: ottimizzare 
    
    float alfa_rad = alfa * pi / 180.0f;

    float cosa = cos(alfa_rad + quarantacinque_rad);
    float sina = sin(alfa_rad + quarantacinque_rad);

    float appo_sina= -sina;

    float vad = (appo_sina + omega);
    float vps = (-appo_sina + omega);

    float appo_cosa=  cosa ;
    float vas =(appo_cosa+omega);
    float vpd =(-appo_cosa+omega);

    float max = vad;
    if (  vps > max) max=vps;
    if (  vas > max) max=vas;
    if (  vpd > max) max=vpd;

    float k= 250/max;
    vad *= k;
    vps *= k;
    vas *= k;
    vpd *= k;

    Motore_AD.muovi(static_cast<int>( vad) );
    Motore_PD.muovi(static_cast<int>( vpd) );
    Motore_AS.muovi(static_cast<int>( vas) );
    Motore_PS.muovi(static_cast<int>( vps) );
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
        output_pid_omega = 0;
    else
        PID_angolo.Compute();

    float vas, vps, vpd, vad;
    if (usa_la_massima_velocita)
        // TODO: usare muovi( ..)? che aggiorna i campi in movimento, velocita eccetera ?
        // concettualmente il PID comanda come il programma?
        cinematica_inversa_max(heading_target, output_pid_omega, vas, vps, vpd, vad);
    else
        cinematica_inversa(heading_target, velocita, output_pid_omega, vas, vps, vpd, vad);
    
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

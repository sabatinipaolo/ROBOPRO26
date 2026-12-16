#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP

#include <QuickPID.h>

constexpr int  INTERVALLO_CAMPIONAMENTO_PID = 20; // ms 
constexpr int MAX_PWM=200;

class Controller_class
{
public:
    Controller_class();
    void init();

    void stop();
    void muovi(float alfa);

    void trasla(float alfa, int velocita);
    void roto_trasla(float alfa, int velocita, float omega);
    void trasla_max(float alfa);
    void roto_trasla_max(float alfa, float omega);
   
    void trasla_nord(int pwm);
    void trasla_nord_est(int pwm);
    void trasla_est(int pwm);
    void trasla_sud_est(int pwm);
    void trasla_sud(int pwm);
    void trasla_sud_ovest(int pwm );
    void trasla_ovest(int pwm);
    void trasla_nord_ovest(int pwm);
    
    // 4 ISR static
    static void ISR_encoder_Motore_AD();
    static void ISR_encoder_Motore_PD();
    static void ISR_encoder_Motore_PS();
    static void ISR_encoder_Motore_AS();

    static void aggiorna_RPM_dei_quattro_motori();

    void cose_che_deve_fare_nel_loop();

    float output_pid_omega; //TODO: rendere privata
    float heading_attuale; //TODO: rendere privata
private:
    HardwareTimer *Timer_per_pid;
    void ISR_PID();

    float heading_target;
    QuickPID PID_angolo;

    int in_moto; 
    void cinematica_inversa( float alfa, float omega, float & vas, float & vps, float & vpd, float & vad );
    void attua_max( float vas, float vps, float vpd, float vad );

};

extern Controller_class Controller;

#endif

#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP

#include <QuickPID.h>

constexpr int  INTERVALLO_CAMPIONAMENTO_PID = 10; // ms 
constexpr float VELOCITA_CROCIERA = 80; // velocita di crociera

class Controller_class
{
public:
    Controller_class();
    void init();
    void pid_begin(){ Timer_per_pid->resume();}
    void pid_stop(){Timer_per_pid->pause();}



    void stop();
    void muovi(float alfa);
    void muovi(float alfa, float velocita);
    /**
     * @brief USARE CON PID DISABILITATO
     *  rototrasla il robot
     */
    void muovi(float alfa, float velocita, float omega);

    /**
     * @brief DEPRECATED 
     */
    void trasla_nord(int pwm);

    /**
     * @brief DEPRECATED 
     */
    void trasla_nord_est(int pwm);

    /**
     * @brief DEPRECATED 
     */    void trasla_est(int pwm);
    void trasla_sud_est(int pwm);

    /**
     * @brief DEPRECATED 
     */
    void trasla_sud(int pwm);

    /**
     * @brief DEPRECATED 
     */
    void trasla_sud_ovest(int pwm );

    /**
     * @brief DEPRECATED 
     */
    void trasla_ovest(int pwm);

    /**
     * @brief DEPRECATED 
     */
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

    float velocita=0;
    float alfa=0;
    bool usa_la_massima_velocita=0;
    void cinematica_inversa_traslazione( float alfa, float velocita,float & vas, float & vps, float & vpd, float &vad);
    void normalizza_al_massimo(float &vas, float &vps, float &vpd, float &vad);
    void cinematica_inversa_aggiunge_angolare(float omega,float & vas, float & vps, float & vpd, float & vad );

    void attua(float vas, float vps, float vpd, float vad);

};

extern Controller_class Controller;

#endif

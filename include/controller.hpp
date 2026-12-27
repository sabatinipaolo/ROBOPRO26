#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP

#include <QuickPID.h>

constexpr int  INTERVALLO_CAMPIONAMENTO_PID = 10; // ms 
constexpr float VELOCITA_CROCIERA = 80; // velocita di crociera
constexpr float ZONA_PER_CORREZIONE_ANGOLARE = 20; 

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

    void cambia_heading( float alfa); 
    
    // 4 ISR static
    static void ISR_encoder_Motore_AD();
    static void ISR_encoder_Motore_PD();
    static void ISR_encoder_Motore_PS();
    static void ISR_encoder_Motore_AS();

    static void aggiorna_RPM_dei_quattro_motori();

    void cose_che_deve_fare_nel_loop();


private:
    HardwareTimer *Timer_per_pid;
    void ISR_PID();

    float output_pid_omega; 
    float heading_attuale; 
    float heading_target;
    QuickPID PID_angolo;

    float velocita=0;
    float alfa=0;

    bool usa_la_velocita_massima = false;

    float vas,vps,vpd,vad=0;

    /// @brief calcola e valorizza le velocita' dei quattro motori per traslare il robot
    /// @param alfa angolo di direzione [-180,180]
    /// @param velocita velocita' [ 0,100 ]  
    void velocita_motori_da_cinematica_inversa_traslazione( float alfa, float velocita);
    
    /// @brief calcola e valorizza le velocita' dei quattro motori per roto - traslare il robot
    ///        USARE CON PID DISABILITATO
    /// @param alfa angolo di direzione [-180,180]
    /// @param velocita velocita' [ 0,100 ]
    /// @param omega WIP : da definire l'unita di misura ...//TODO
    void velocita_motori_da_cinematica_inversa_traslazione_rotazione(float alfa, float velocita, float omega);
    
    /// @brief modifica le velocita' dei motori in modo che almeno una vada alla velocita massima
    void normalizza_velocita_motori_al_massimo();
    
    /// @brief fa muovere i motori alle velocita specificate 
    ///         NON modifica le velocita membro 
    /// @param vas,vps,vpd,vad velocita
    void attua(float vas, float vps, float vpd, float vad);

public:   // DEPRECATI //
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
    

};

extern Controller_class Controller;

#endif

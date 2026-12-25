#ifndef MOTORI_HPP
#define MOTORI_HPP

//TODO : trasformare in membri? 
static constexpr int PWM_MIN = 70;
static constexpr int PWM_MAX = 255 ;
static constexpr float ZONA_MORTA = 10;
static constexpr float V_MAX = 100;

//DELTA_T: tempo per evitare che aggiornamento delle rpm sia troppo frequente
static constexpr unsigned long DELTA_T = 10; //ms  //TODO: valutare troppo grande?

static constexpr int IMPULSI_PER_GIRO = ( 30 * 7 ); //30 gear reduction , 7 impulsi per giro albero motore 

class Motore
{

public:
static constexpr float ZONA_PER_CORREZIONE_ANGOLARE = 20; 

    Motore(int pin1, int pin2, int pinpwm, int pin_enc1, int pin_enc2);

    Motore(const Motore &) = delete;            // impedisce copie di oggetti motori, Motore m(m2) (costruttore copia) genera errore
    Motore &operator=(const Motore &) = delete; // m1=m2 genera errore
                                                // vedi qui: https://www.stroustrup.com/C++11FAQ.html#default

    void muovi(float v);
    void stop();
    
    

    float get_RPM() { return rpm; };
    void ISR_encoder();
    void aggiorna_lettura_rpm();

    const int pin1;
    const int pin2;
    const int pinpwm;
    const int pin_enc1;
    const int pin_enc2;

private:
    float rpm = 0;
    
    int v_to_pwm(float v);
    void attua_pwm( int pwm );
    // variabili per calcolo RPM
    volatile unsigned long conta_impulsi_encoder = 0; // dovremmo aver un overflof ogni 600 ore circa ..
    volatile unsigned long ultimo_conteggio_impulsi = 0;
    volatile unsigned long tempo_ultimo_aggiornamento_rpm = 0;
};

extern Motore Motori[]; 
extern Motore & Motore_AS;
extern Motore & Motore_PS;
extern Motore & Motore_PD;
extern Motore & Motore_AD;

#endif // MOTORI_HPP

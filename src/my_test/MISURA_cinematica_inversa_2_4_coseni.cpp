#include <Arduino.h>

constexpr float pi = 3.14159265358979323846;
constexpr float quarantacinque_rad = 45 * pi / 180.0f;
int in_moto=1;
void cinematica_inversa_storica(float alfa, float velocita, float omega, float & vas, float & vps, float & vpd, float & vad){
    float vx = velocita * cos(radians(alfa));
    float vy =  velocita * sin(radians(alfa));
       
    vas = -vx * sin(radians(315) ) + vy * cos(radians(315) ) + omega;
    vpd = -vx * sin(radians(45)  ) + vy * cos(radians(45)  ) + omega;
    vad = -vx * sin(radians(135) ) + vy * cos(radians(135) ) + omega;
    vps = -vx * sin(radians(225) ) + vy * cos(radians(225) ) + omega;
        
    

 };
   
 void cinematica_inversa_smart(float alfa, float velocita, float omega, float & vas, float & vps, float & vpd, float & vad){

    float alfa_rad = alfa * pi / 180.0f;
    vas =   velocita * cos(alfa_rad + quarantacinque_rad);
   // vpd =  -velocita * cos(alfa_rad + quarantacinque_rad);;
   vpd = -vas;
    vad =  -velocita * sin(alfa_rad + quarantacinque_rad);
   vps= -vad; 
    //vps =   velocita * sin(alfa_rad + quarantacinque_rad);

    vas += omega;
    vps += omega;
    vpd += omega;
    vad += omega;


 };

void setup() {
    Serial.begin(9600);
    delay(100);

}

void loop() {
    const int N = 1000;
    volatile float accum = 0.0f;
    float vas, vps, vpd, vad;

    // Warm-up: 10 chiamate fuori dalla misura
    for (int i = 0; i < 10; i++) {
        float alfa = (float)(i % 100) + 1.0f;
        float velocita = (i % 200) + 1;
        float omega = (i % 200) + 1;

        cinematica_inversa_storica(alfa, velocita,omega, vas, vps, vpd, vad);
        cinematica_inversa_smart(alfa, velocita, omega, vas, vps, vpd, vad);

        accum += vas + vps + vpd + vad;
    }

    unsigned long t0 = micros();
    for (int i = 0; i < N; i++) {
        float alfa = (float)(i % 100) + 1.0f;      // input variabile, costo trascurabile
        float velocita = (i % 200) + 1;
        float omega = (i % 200) + 1 ;
        cinematica_inversa_storica(alfa, velocita,omega,vas, vps, vpd, vad);
        accum += vas + vps + vpd + vad;            // accumula: impedisce l'eliminazione
    }
    unsigned long delta = micros() - t0;

    Serial.print("tempo per chiamata storica (us): ");
    Serial.println((float)delta / N, 4);           // media, con 4 decimali

    t0 = micros();
    for (int i = 0; i < N; i++) {
        float alfa = (float)(i % 100) + 1.0f;      // input variabile, costo trascurabile
        float velocita = (i % 200) + 1;
        float omega = (i % 200) + 1;

        cinematica_inversa_smart(alfa, velocita,omega,vas, vps, vpd, vad);
        accum += vas + vps + vpd + vad;            // accumula: impedisce l'eliminazione
    }
    delta = micros() - t0;

    Serial.print("tempo per chiamata smart (us): ");
    Serial.println((float)delta / N, 4);   
    delay(1000);
}

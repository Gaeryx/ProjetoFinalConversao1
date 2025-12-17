#include "rpm.h"
#include <Arduino.h>


//Código para fazer a lógica de funcionamento do sensor IR
// MH-Series Flying Fish, 
static volatile unsigned long pulsos = 0;
static unsigned long ultimaLeitura = 0;
static int pinoRPM;


void IRAM_ATTR contarPulso() {
    pulsos++;
}

void setupRPM(int pino) {
    pinoRPM = pino;

    pinMode(pino, INPUT_PULLUP); 
    attachInterrupt(digitalPinToInterrupt(pinoRPM), contarPulso, RISING);
}

float lerRPM() {
    // Calcula RPM baseada na contagem desde a última chamada
    unsigned long agora = millis();
    unsigned long tempoDecorrido = agora - ultimaLeitura;
    
    if (tempoDecorrido == 0) return 0;

    noInterrupts();
    unsigned long p = pulsos;
    pulsos = 0;
    interrupts();

    ultimaLeitura = agora;

    float rpm = ((float)p / (float)tempoDecorrido) * 60000.0;
    
    return rpm;
}
#include <Arduino.h>
#include "temperatura.h"
#include "rpm.h"

/* //Filtro média móvel utilizado anteriormente
const int NUM_LEITURAS = 5;  
float leiturasRPM[NUM_LEITURAS]; 
int indiceLeitura = 0;        
float somaRPM = 0;             
bool bufferCheio = false;    

// Timers
unsigned long timerLeitura = 0;
const int intervaloLeitura = 1000;

void setup() {
    Serial.begin(115200);
    
    setupTemperatura();
    setupRPM(4);
//Para zerar o valor do filtro a cada leitura
    for (int i = 0; i < NUM_LEITURAS; i++) {
        leiturasRPM[i] = 0;
    }
}

// A função serve como uma forma de filtrar valores e não ter algo "instântaneo"
//basicamente, atuando como um uma média entres os valores lidos pelo sensor
//e entregando na saída esse resultado
float filtrarRPM(float novoValor) {
    somaRPM = somaRPM - leiturasRPM[indiceLeitura];
    leiturasRPM[indiceLeitura] = novoValor;
    somaRPM = somaRPM + novoValor;
    
    indiceLeitura++;

    if (indiceLeitura >= NUM_LEITURAS) {
        indiceLeitura = 0;
        bufferCheio = true;
    }

    if (bufferCheio) {
        return somaRPM / NUM_LEITURAS;
    } else {
        return somaRPM / indiceLeitura;
    }
}

void loop() {
    if ((millis() - timerLeitura) > intervaloLeitura) {
        
        float tempRaw = lerTemperatura();
        float rpmRaw = lerRPM();

        float rpmFiltrado = filtrarRPM(rpmRaw);

        Serial.print("{\"temp\":");
        Serial.print(tempRaw, 1);
        Serial.print(",\"rpm\":");
        Serial.print(rpmFiltrado, 0);
        Serial.println("}");

        timerLeitura = millis();
    }
    
    delay(100);
} */


//VARIÁVEIS DA INTERRUPÇÃO

volatile int contadorPulsos = 0;
unsigned long ultimaInterrupcao = 0;

// Configuração do pino do sensor
const int PINO_RPM = 4; 

// Timers de envio
unsigned long timerEnvio = 0;
const int intervaloEnvio = 1000; 

//FUNÇÃO DA INTERRUPÇÃO
void IRAM_ATTR contarRotacao() {
    unsigned long tempoAtual = millis();
    

    if (tempoAtual - ultimaInterrupcao > 10) {
        contadorPulsos++;
        ultimaInterrupcao = tempoAtual;
    }
}

void setup() {
    Serial.begin(115200);
    
    setupTemperatura();
    
    pinMode(PINO_RPM, INPUT_PULLUP);
    
    attachInterrupt(digitalPinToInterrupt(PINO_RPM), contarRotacao, FALLING);
}

void loop() {
    // A cada 1 segundo, calcula e envia
    if ((millis() - timerEnvio) > intervaloEnvio) {
        
        detachInterrupt(digitalPinToInterrupt(PINO_RPM));
        
        int pulsosLidos = contadorPulsos;
        contadorPulsos = 0;
        
   
        attachInterrupt(digitalPinToInterrupt(PINO_RPM), contarRotacao, FALLING);
        
        // Se lemos por 1 segundo (1000ms), o RPM é pulsos * 60
        float rpmCalculado = pulsosLidos * 60.0; 

        // Leitura da Temperatura
        float temp = lerTemperatura();

        // Para enviar para o site
        Serial.print("{\"temp\":");
        Serial.print(temp, 1);
        Serial.print(",\"rpm\":");
        Serial.print(rpmCalculado, 0);
        Serial.println("}");

        timerEnvio = millis();
    }
}
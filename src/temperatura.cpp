#include "temperatura.h"
#include "max6675.h"

int thermoSO = 19;
int thermoCS = 23;
int thermoCLK = 5;

// Calibração

//Previamente antes do experimento foi esperado haver a 
// necessidade de fazer a calibração do sensor, tendo feito
//então uma váriavel de controle para ajustar o valor.. 
//Porém, houve o sensor já estava com uma calibração compatível a realidade
float T_ref = 0.0; 

MAX6675 thermocouple(thermoCLK, thermoCS, thermoSO);

void setupTemperatura() {
    delay(1000);
}

float lerTemperatura() {
    float t = thermocouple.readCelsius();

    return t - T_ref;
}
#ifndef WEBSERVER_H
#define WEBSERVER_H

void setupWebserver();
void atualizarEventosGrafico(float temp, float rpm);
void gravarCSV(float temp, float rpm);

#endif
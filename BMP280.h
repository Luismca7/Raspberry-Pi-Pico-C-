#ifndef BMP280_H
#define BMP280_H

#include "pico/stdlib.h"

typedef struct{
    float temperatura_bmp280;
    float presion;
    float altitud_relativa;

} DatosBMP280;

void iniciar_bmp280();
DatosBMP280 leer_bmp280();

#endif
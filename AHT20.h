#ifndef AHT20_H
#define AHT20_H

#include "pico/stdlib.h"

typedef struct{
    float temperatura;
    float humedad;

} DatosAHT20;

DatosAHT20 leer_aht20();

#endif
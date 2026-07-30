#ifndef LSM9DS1_H
#define LSM9DS1_H

#include "pico/stdlib.h"
#include <stdint.h>

#define LSM9DS1_ADDR_AG 0x6B
#define LSM9DS1_ADDR_M 0x1C

typedef struct{
    float accel_x;
    float accel_y;
    float accel_z;

    float gyro_x;
    float gyro_y;
    float gyro_z;

    float mag_x;
    float mag_y;
    float mag_z;
}DatosLSM9DS1;

bool iniciar_lsm9ds1();
DatosLSM9DS1 leer_lsm9ds1();

#endif
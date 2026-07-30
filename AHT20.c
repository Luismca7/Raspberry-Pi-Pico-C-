#include"AHT20.h"
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include <math.h>
#include<stdio.h>
#include <stdbool.h>

// I2C defines
#define I2C_PORT i2c0
#define AHT20_ADDR 0x38

DatosAHT20 leer_aht20(){
    DatosAHT20 datos={0};

    uint8_t medir[3]={0xAC, 0x33, 0x00};
    i2c_write_blocking(I2C_PORT, AHT20_ADDR, medir, 3, false);
    sleep_ms(80);
    uint8_t raw_data[6];
    i2c_read_blocking(I2C_PORT, AHT20_ADDR, raw_data,6,false);

        if((raw_data[0] & 0x80)==0){
            uint32_t humedad_entera=((uint32_t)raw_data[1]<<12) | ((uint32_t)raw_data[2]<<4) | raw_data[3]>>4;
            datos.humedad = ((float)humedad_entera * 100.0f) / 1048576.0f;

            uint32_t temp_entera = (((uint32_t)(raw_data[3] & 0x0F)) << 16) | ((uint32_t)raw_data[4] << 8) | raw_data[5];
            datos.temperatura = (((float)temp_entera * 200.0f) / 1048576.0f) - 50.0f;
        }
        else{
            printf("Sensor AHT20 ocupado\n");

        }
        return datos;
}
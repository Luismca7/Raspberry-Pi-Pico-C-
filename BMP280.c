#include"BMP280.h"
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include <math.h>
#include<stdio.h>
#include <stdbool.h>

// I2C defines
#define I2C_PORT i2c0
#define I2C_SDA 0
#define I2C_SCL 1
#define BMP280_ADDR 0x77

    //Variables de calibración
    uint16_t dig_T1, dig_P1;
    int16_t dig_T2, dig_T3, dig_P2, dig_P3, dig_P4, dig_P5, dig_P6, dig_P7, dig_P8, dig_P9;
    int32_t t_fine;
    
    //Memoria para la altitud   
    static bool primera_lectura = true;
    static float altitud_base = 0.0f;

    void iniciar_bmp280() {
        i2c_init(I2C_PORT, 400*1000);
        gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
        gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
        gpio_pull_up(I2C_SDA);
        gpio_pull_up(I2C_SCL);

        //Calibración BMP280
        uint8_t registro_inicio= 0x88, calibracion[24];
        i2c_write_blocking(I2C_PORT, BMP280_ADDR, &registro_inicio, 1, true);
        i2c_read_blocking(I2C_PORT, BMP280_ADDR, calibracion, 24, false);
        dig_T1=(calibracion[1]<<8) | calibracion[0];
        dig_T2=(calibracion[3]<<8) | calibracion[2];
        dig_T3=(calibracion[5]<<8) | calibracion[4];
        dig_P1=(calibracion[7]<<8) | calibracion[6];
        dig_P2=(calibracion[9]<<8) | calibracion[8];
        dig_P3=(calibracion[11]<<8) | calibracion[10];
        dig_P4=(calibracion[13]<<8) | calibracion[12];
        dig_P5=(calibracion[15]<<8) | calibracion[14];
        dig_P6=(calibracion[17]<<8) | calibracion[16];
        dig_P7=(calibracion[19]<<8) | calibracion[18];
        dig_P8=(calibracion[21]<<8) | calibracion[20];
        dig_P9=(calibracion[23]<<8) | calibracion[22];

        uint8_t configuracion[2]={0xF4, 0x27};
        i2c_write_blocking(I2C_PORT, BMP280_ADDR, configuracion,2, false);

    }   

    DatosBMP280 leer_bmp280(){
        DatosBMP280 datos={0};

        uint8_t registro_datos=0xF7;
        uint8_t datos_bmp[6];
        i2c_write_blocking(I2C_PORT, BMP280_ADDR, &registro_datos, 1,true);
        i2c_read_blocking(I2C_PORT, BMP280_ADDR, datos_bmp, 6, false);
        int32_t adc_P=((int32_t)datos_bmp[0]<<12) | ((int32_t)datos_bmp[1]<<4) | (datos_bmp[2]>>4);
        int32_t adc_T=((int32_t)datos_bmp[3]<<12) | ((int32_t)datos_bmp[4]<<4) | (datos_bmp[5]>>4); 

        int32_t var1 = ((((adc_T >> 3) - ((int32_t)dig_T1 << 1))) * ((int32_t)dig_T2)) >> 11;
        int32_t var2 = (((((adc_T >> 4) - ((int32_t)dig_T1)) * ((adc_T >> 4) - ((int32_t)dig_T1))) >> 12) * ((int32_t)dig_T3)) >> 14;
        t_fine = var1 + var2;
        datos.temperatura_bmp280=t_fine/5120.0f;

        int64_t p_var1, p_var2, p;
        p_var1 = ((int64_t)t_fine) - 128000;
        p_var2 = p_var1 * p_var1 * (int64_t)dig_P6;
        p_var2 = p_var2 + ((p_var1 * (int64_t)dig_P5) << 17);
        p_var2 = p_var2 + (((int64_t)dig_P4) << 35);
        p_var1 = ((p_var1 * p_var1 * (int64_t)dig_P3) >> 8) + ((p_var1 * (int64_t)dig_P2) << 12);
        p_var1 = (((((int64_t)1) << 47) + p_var1)) * ((int64_t)dig_P1) >> 33;
        
        if (p_var1 != 0) {
            p = 1048576 - adc_P;
            p = (((p << 31) - p_var2) * 3125) / p_var1;
            p_var1 = (((int64_t)dig_P9) * (p >> 13) * (p >> 13)) >> 25;
            p_var2 = (((int64_t)dig_P8) * p) >> 19;
            p = ((p + p_var1 + p_var2) >> 8) + (((int64_t)dig_P7) << 4);
            
            datos.presion = (float)p / 25600.0f; 
        }

        float alt_abs = 44330.0f * (1.0f - pow(datos.presion / 1013.25f, 0.1903f));
        if (primera_lectura) {
            altitud_base = alt_abs;
            primera_lectura = false;
        }
        datos.altitud_relativa = alt_abs - altitud_base;

        return datos;
    }

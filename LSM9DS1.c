#include "LSM9DS1.h"
#include"hardware/i2c.h"
#include<stdio.h>

#define I2C_PORT i2c0

#define CTRL_REG1_G 0x10
#define CTRL_REG6_XL 0x20
#define OUT_X_L_G 0x18
#define OUT_X_L_XL 0x28

#define CTRL_REG1_M 0x20
#define CTRL_REG2_M 0x21
#define CTRL_REG3_M 0x22
#define OUT_X_L_M 0x28

static void escribir_registro(uint8_t addr, uint8_t reg, uint8_t valor){
    uint8_t buf[2]={reg, valor};
    i2c_write_blocking(I2C_PORT, addr, buf, 2, false);
}

static void leer_registros(uint8_t addr, uint8_t reg, uint8_t *buf, uint16_t len){
    i2c_write_blocking(I2C_PORT, addr, &reg,1, true);
    i2c_read_blocking(I2C_PORT, addr, buf, len, false);
}

bool iniciar_lsm9ds1(){
    escribir_registro(LSM9DS1_ADDR_AG, CTRL_REG1_G, 0x60);
    escribir_registro(LSM9DS1_ADDR_AG, CTRL_REG6_XL, 0x60);
    escribir_registro(LSM9DS1_ADDR_M, CTRL_REG1_M, 0x70);
    escribir_registro(LSM9DS1_ADDR_M, CTRL_REG2_M, 0x00);
    escribir_registro(LSM9DS1_ADDR_M, CTRL_REG3_M, 0x00);

    return true;
}

DatosLSM9DS1 leer_lsm9ds1(){
    DatosLSM9DS1  datos={0};
    uint8_t raw_data[6];

    leer_registros(LSM9DS1_ADDR_AG, OUT_X_L_G, raw_data, 6);
    int16_t gx=(int16_t)(raw_data[0] | (raw_data[1]<<8));
    int16_t gy=(int16_t)(raw_data[2] | (raw_data[3]<<8));
    int16_t gz=(int16_t)(raw_data[4] | (raw_data[5]<<8));

    datos.gyro_x = (float)gx * 0.00875f;
    datos.gyro_y = (float)gy * 0.00875f;
    datos.gyro_z = (float)gz * 0.00875f;

    leer_registros(LSM9DS1_ADDR_AG, OUT_X_L_XL, raw_data, 6);
    int16_t ax = (int16_t)(raw_data[0] | (raw_data[1] << 8));
    int16_t ay = (int16_t)(raw_data[2] | (raw_data[3] << 8));
    int16_t az = (int16_t)(raw_data[4] | (raw_data[5] << 8));

    datos.accel_x=(float)ax*0.000061f;
    datos.accel_y=(float)ay*0.000061f;
    datos.accel_z=(float)az*0.000061f;


    leer_registros(LSM9DS1_ADDR_M, OUT_X_L_M, raw_data, 6);
    int16_t mx = (int16_t)(raw_data[0] | (raw_data[1] << 8));
    int16_t my = (int16_t)(raw_data[2] | (raw_data[3] << 8));
    int16_t mz = (int16_t)(raw_data[4] | (raw_data[5] << 8));

    datos.mag_x = (float)mx * 0.00014f;
    datos.mag_y = (float)my * 0.00014f;
    datos.mag_z = (float)mz * 0.00014f;

    return datos;
}
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "hardware/gpio.h"
#include "BMP280.h"
#include "AHT20.h"
#include "LSM9DS1.h"
#include <math.h>
#include <stdbool.h>

// I2C defines
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
#define I2C_PORT i2c0
#define I2C_SDA 0
#define I2C_SCL 1
#define BMP280_ADDR 0x77
#define AHT20_ADDR 0x38 
#define LSM9DS1_ADDR_AG 0x6B
#define LSM9DS1_ADDR_M  0x1E


int main()
{
    stdio_init_all();
    sleep_ms(2000);
    printf("Iniciando hardware\n");

    // I2C Initialisation. Using it at 400Khz.
    i2c_init(I2C_PORT, 400*1000);
    
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    printf("Hardware iniciado correctamente\n");

    iniciar_bmp280();
    printf("Probando LSM9DS1...\n");
    iniciar_lsm9ds1();
    bool primera_lectura = true;
    float altitud_base = 0.0f;

    while (true) {

        DatosAHT20 datos_aht20=leer_aht20();
        printf("Humedad: %.2f %%\n", datos_aht20.humedad);

        DatosBMP280 datos_bmp280=leer_bmp280();
        float altitud_puebla = 2135.0f;
        float presion_relativa = datos_bmp280.presion * pow(1.0f - (0.0065f * altitud_puebla) / (datos_bmp280.temperatura_bmp280 + 273.15f), -5.257f);
        float altitud_absoluta = 44330.0f * (1.0f - pow(datos_bmp280.presion / 1013.25f, 0.1903f));

        printf("Temperatura: %.2f °C\n", datos_bmp280.temperatura_bmp280);
        printf("Presion: %.2f hPa\n", datos_bmp280.presion);
        printf("Presion relativa (Puebla): %.2f hPa\n", presion_relativa);
        printf("Altitud absoluta: %.2f m\n", altitud_absoluta);
        printf("Altitud relativa: %.2f m\n", datos_bmp280.altitud_relativa);
        
        DatosLSM9DS1 IMU=leer_lsm9ds1();
        printf("Acel: X=%.2f Y=%.2f Z=%.2f\n", IMU.accel_x, IMU.accel_y, IMU.accel_z);
        printf("Gyro: X=%.2f Y=%.2f Z=%.2f\n", IMU.gyro_x, IMU.gyro_y, IMU.gyro_z);
        printf("Mag: X=%.2f Y=%.2f Z=%.2f\n", IMU.mag_x, IMU.mag_y, IMU.mag_z);
        printf("______________________________________________\n\n");

        sleep_ms(1000);
    }
}



/*
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"

#define I2C_PORT i2c0
#define I2C_SDA 0
#define I2C_SCL 1

int main() {
    stdio_init_all();
    sleep_ms(3000); // Esperar a abrir el Serial Monitor

    i2c_init(I2C_PORT, 100 * 1000); // 100 kHz para mayor estabilidad
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    printf("\n=== ESCÁNER DE BUS I2C ===\n");

    while (true) {
        printf("\nEscaneando bus I2C...\n");
        int encontrados = 0;

        for (int addr = 1; addr < 127; addr++) {
            uint8_t rxdata;
            // Usamos timeout de 10ms para evitar que el programa se congele si una dirección falla
            int result = i2c_read_timeout_us(I2C_PORT, addr, &rxdata, 1, false, 10000);

            if (result >= 0) {
                printf(" -> Dispositivo encontrado en direccion: 0x%02X\n", addr);
                encontrados++;
            }
        }

        if (encontrados == 0) {
            printf("No se encontro ningun dispositivo I2C. Revisa las conexiones VCC/GND/SDA/SCL.\n");
        } else {
            printf("Escaneo completado. Total de dispositivos: %d\n", encontrados);
        }

        sleep_ms(4000);
    }
}
    */
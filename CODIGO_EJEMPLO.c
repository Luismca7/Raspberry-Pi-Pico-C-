#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "hardware/gpio.h"
#include "BMP280.h"
#include "AHT20.h"
#include "LSM9DS1.h"
#include "LCD_I2C.h"
#include "SG90.h"
#include <math.h>
#include <stdbool.h>

// I2C defines
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
#define I2C_PORT i2c0
#define I2C_SDA 0
#define I2C_SCL 1
#define LCD_ADDR   0x27
#define SERVO_GPIO 15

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

    lcd_i2c_t lcd;
    sg90_t servo;
    if (!lcd_init(&lcd, I2C_PORT, LCD_ADDR, 16, 2))
        printf("LCD no responde en 0x%02X\n", LCD_ADDR);
    lcd_print(&lcd, "Iniciando pantalla");
    sg90_init(&servo, SERVO_GPIO);


    iniciar_bmp280();
    printf("Probando LSM9DS1...\n");
    iniciar_lsm9ds1();
    //bool primera_lectura = true;
    //float altitud_base = 0.0f;

    while (true) {
        /*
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
        printf("Altitud relativa: %.2f m\n", altitud_relativa);
        

        DatosLSM9DS1 IMU=leer_lsm9ds1();
        printf("Acel: X=%.2f Y=%.2f Z=%.2f\n", IMU.accel_x, IMU.accel_y, IMU.accel_z);
        printf("Gyro: X=%.2f Y=%.2f Z=%.2f\n", IMU.gyro_x, IMU.gyro_y, IMU.gyro_z);
        printf("Mag: X=%.2f Y=%.2f Z=%.2f\n", IMU.mag_x, IMU.mag_y, IMU.mag_z);
        printf("______________________________________________\n\n");
        */

        DatosLSM9DS1 IMU=leer_lsm9ds1();
        DatosBMP280 datos_bmp280=leer_bmp280();
        printf("%.2f, %.2f, %.2f, %.2f, %.2f, %.2f, %.2f, %.2f, %.2f, %.2f, %.2f\n",
            IMU.accel_x, IMU.accel_y, IMU.accel_z,
            IMU.gyro_x, IMU.gyro_y, IMU.gyro_z,
            IMU.mag_x, IMU.mag_y, IMU.mag_z, datos_bmp280.presion, datos_bmp280.altitud_relativa);
        
        sg90_set_angle(&servo, 180);
        lcd_set_cursor(&lcd, 0, 1);
        lcd_printf(&lcd, "Alt:%7.2f m", datos_bmp280.altitud_relativa);
        
        
        sleep_ms(50);
    }
}




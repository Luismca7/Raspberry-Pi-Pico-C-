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
    if (!lcd_init(&lcd, I2C_PORT, LCD_ADDR, 16, 2))
        printf("LCD no responde en 0x%02X\n", LCD_ADDR);
    lcd_print(&lcd, "Iniciando pantalla");


    iniciar_bmp280();
    //bool primera_lectura = true;
    //float altitud_base = 0.0f;

    while (true) {
        DatosBMP280 datos_bmp280=leer_bmp280();
        printf("%.2f, %.2f\n", datos_bmp280.presion, datos_bmp280.altitud_relativa);
        
        lcd_set_cursor(&lcd, 0, 1);
        lcd_printf(&lcd, "Alt:%7.2f m", datos_bmp280.altitud_relativa);
        
        
        sleep_ms(50);
    }
}




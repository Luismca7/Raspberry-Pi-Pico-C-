#ifndef LCD_I2C_H
#define LCD_I2C_H

#include <stdbool.h>
#include <stdint.h>
#include "hardware/i2c.h"

// Dirección del módulo PCF8574: 0x27 (PCF8574T) o 0x3F (PCF8574AT)
#define LCD_I2C_ADDR_DEFAULT 0x27

// Símbolo de grado (°) en la ROM estándar del HD44780.
// La ROM no incluye tildes ni ñ: usar lcd_create_char() si se necesitan.
#define LCD_CHAR_GRADO 0xDF

typedef struct {
    i2c_inst_t *i2c;
    uint8_t addr;
    uint8_t cols;
    uint8_t rows;
    bool backlight;
} lcd_i2c_t;

// Devuelve false si el módulo no responde (dirección o cableado incorrectos)
bool lcd_init(lcd_i2c_t *lcd, i2c_inst_t *i2c, uint8_t addr, uint8_t cols, uint8_t rows);

void lcd_clear(lcd_i2c_t *lcd);
void lcd_home(lcd_i2c_t *lcd);
void lcd_set_cursor(lcd_i2c_t *lcd, uint8_t col, uint8_t row);
void lcd_write_char(lcd_i2c_t *lcd, char c);
void lcd_print(lcd_i2c_t *lcd, const char *str);
void lcd_printf(lcd_i2c_t *lcd, const char *fmt, ...);
void lcd_backlight(lcd_i2c_t *lcd, bool on);

// Carácter personalizado 5x8 en las posiciones 0-7; se imprime con lcd_write_char(lcd, slot)
void lcd_create_char(lcd_i2c_t *lcd, uint8_t slot, const uint8_t bitmap[8]);

#endif

#include "LCD_I2C.h"
#include <stdarg.h>
#include <stdio.h>
#include "pico/stdlib.h"

// Mapeo típico del módulo PCF8574: P0=RS, P1=RW, P2=E, P3=luz, P4..P7=D4..D7
#define PIN_RS 0x01
#define PIN_EN 0x04
#define PIN_BL 0x08

// Comandos HD44780
#define CMD_CLEAR      0x01
#define CMD_HOME       0x02
#define CMD_ENTRY_MODE 0x06  // cursor hacia la derecha
#define CMD_DISPLAY_ON 0x0C  // display on, cursor y parpadeo off
#define CMD_FUNC_SET   0x28  // 4 bits, 2 líneas, fuente 5x8
#define CMD_SET_CGRAM  0x40
#define CMD_SET_DDRAM  0x80

static int pcf_write(lcd_i2c_t *lcd, uint8_t data) {
    if (lcd->backlight) data |= PIN_BL;
    return i2c_write_blocking(lcd->i2c, lcd->addr, &data, 1, false);
}

// Envía el nibble alto de 'nibble' con un pulso en E
static void write_nibble(lcd_i2c_t *lcd, uint8_t nibble, uint8_t rs) {
    uint8_t data = (nibble & 0xF0) | rs;
    pcf_write(lcd, data | PIN_EN);
    sleep_us(1);
    pcf_write(lcd, data & ~PIN_EN);
    sleep_us(50);
}

static void send_byte(lcd_i2c_t *lcd, uint8_t value, uint8_t rs) {
    write_nibble(lcd, value & 0xF0, rs);
    write_nibble(lcd, value << 4, rs);
}

static void send_cmd(lcd_i2c_t *lcd, uint8_t cmd) {
    send_byte(lcd, cmd, 0);
}

bool lcd_init(lcd_i2c_t *lcd, i2c_inst_t *i2c, uint8_t addr, uint8_t cols, uint8_t rows) {
    lcd->i2c = i2c;
    lcd->addr = addr;
    lcd->cols = cols;
    lcd->rows = rows;
    lcd->backlight = true;

    sleep_ms(50);                       // arranque del LCD
    if (pcf_write(lcd, 0) < 0) return false;  // sin ACK

    // Secuencia de inicialización a 4 bits (datasheet HD44780)
    write_nibble(lcd, 0x30, 0); sleep_ms(5);
    write_nibble(lcd, 0x30, 0); sleep_ms(1);
    write_nibble(lcd, 0x30, 0); sleep_ms(1);
    write_nibble(lcd, 0x20, 0); sleep_ms(1);

    send_cmd(lcd, CMD_FUNC_SET);
    send_cmd(lcd, CMD_DISPLAY_ON);
    send_cmd(lcd, CMD_ENTRY_MODE);
    lcd_clear(lcd);
    return true;
}

void lcd_clear(lcd_i2c_t *lcd) {
    send_cmd(lcd, CMD_CLEAR);
    sleep_ms(2);
}

void lcd_home(lcd_i2c_t *lcd) {
    send_cmd(lcd, CMD_HOME);
    sleep_ms(2);
}

void lcd_set_cursor(lcd_i2c_t *lcd, uint8_t col, uint8_t row) {
    static const uint8_t offsets[] = {0x00, 0x40, 0x14, 0x54};
    if (row >= lcd->rows) row = lcd->rows - 1;
    if (col >= lcd->cols) col = lcd->cols - 1;
    send_cmd(lcd, CMD_SET_DDRAM | (col + offsets[row]));
}

void lcd_write_char(lcd_i2c_t *lcd, char c) {
    send_byte(lcd, (uint8_t)c, PIN_RS);
}

void lcd_print(lcd_i2c_t *lcd, const char *str) {
    while (*str) lcd_write_char(lcd, *str++);
}

void lcd_printf(lcd_i2c_t *lcd, const char *fmt, ...) {
    char buf[41];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    lcd_print(lcd, buf);
}

void lcd_backlight(lcd_i2c_t *lcd, bool on) {
    lcd->backlight = on;
    pcf_write(lcd, 0);
}

void lcd_create_char(lcd_i2c_t *lcd, uint8_t slot, const uint8_t bitmap[8]) {
    send_cmd(lcd, CMD_SET_CGRAM | ((slot & 0x07) << 3));
    for (int i = 0; i < 8; i++) send_byte(lcd, bitmap[i], PIN_RS);
    send_cmd(lcd, CMD_SET_DDRAM);       // vuelve a DDRAM
}

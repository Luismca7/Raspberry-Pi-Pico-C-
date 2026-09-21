#ifndef SG90_H
#define SG90_H

#include <stdint.h>
#include "pico/stdlib.h"

// Rango de pulso típico del SG90 (0° a 180°); calibrar por servo si es necesario
#define SG90_MIN_US 500
#define SG90_MAX_US 2400

typedef struct {
    uint gpio;
    uint slice;
    uint channel;
    uint16_t min_us;
    uint16_t max_us;
} sg90_t;

// Inicia PWM a 50 Hz en el pin indicado; el servo arranca en la posición central
void sg90_init(sg90_t *servo, uint gpio);

void sg90_set_angle(sg90_t *servo, float angle);      // 0.0 a 180.0 grados
void sg90_set_pulse_us(sg90_t *servo, uint16_t us);   // ancho de pulso directo (limitado a min/max)
void sg90_off(sg90_t *servo);                         // deja de enviar pulsos (el servo se relaja)

#endif

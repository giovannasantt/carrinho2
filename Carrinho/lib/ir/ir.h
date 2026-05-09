#ifndef SENSORS_H
#define SENSORS_H

#include <zephyr.h>
#include <device.h>
#include <drivers/gpio.h>

/*
 * Esse enum define as direções possíveis do robô com base nas leituras dos sensores IR.
 */
typedef enum
{
    FORWARD,
    LEFT,
    RIGHT,
    BACKWARD,
    STOP,
} Direction;

// Variáveis externas
extern Direction last_direction;
extern volatile uint32_t us_distance;

// Declarações de funções
void setup_ir(const struct device *input_dev);
Direction get_direction(const struct device *input_dev);

#endif // SENSORS_H
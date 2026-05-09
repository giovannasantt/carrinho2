#include <zephyr.h>
#include <device.h>
#include <drivers/gpio.h>
#include "pwm.h"
#include "ir.h"
#include "motors.h"
#include "config.h"

// Configura os sensores IR
void setup_ir(const struct device *input_dev)
{
    printk("Configurando IR ...\n");
    gpio_pin_configure(input_dev, IR_PIN_LEFT, GPIO_INPUT | GPIO_PULL_DOWN);
    gpio_pin_configure(input_dev, IR_PIN_RIGHT, GPIO_INPUT | GPIO_PULL_DOWN);
    gpio_pin_configure(input_dev, IR_PIN_CENTER, GPIO_INPUT | GPIO_PULL_DOWN);
}

/*
 * Funções de Leitura dos Sensores
 * Estas funções são responsáveis por ler os sensores IR e ultrassônico.
 */

Direction last_direction = FORWARD; // Variável para armazenar a última direção

/*
 * Esta função determina a direção que o robô deve seguir com base nas leituras dos sensores IR e ultrassônico.
 */
Direction get_direction(const struct device *input_dev)
{

    // Primeiro, verifica a distância do sensor ultrassônico, para ver se o robô deve parar
    if (us_distance <= STOP_DISTANCE_CM && us_distance > 0)
    {
        // Se a distância for menor ou igual a STOP_DISTANCE_CM (e for uma leitura válida), o robô deve parar
        last_direction = STOP;
        return STOP;
    }

    // Leitura dos sensores IR
    int left_sensor = gpio_pin_get(input_dev, IR_PIN_LEFT);
    int right_sensor = gpio_pin_get(input_dev, IR_PIN_RIGHT);
    int center_sensor = gpio_pin_get(input_dev, IR_PIN_CENTER);

    // Se o sensor central detecta linha, seguir em frente
    if (center_sensor == 1)
    {
        last_direction = FORWARD;
        return FORWARD;
    }

    // Se o sensor central não detecta linha, mas o direito detecta, virar para a direita
    if (left_sensor == 0 && right_sensor == 1)
    {
        last_direction = RIGHT;
        return RIGHT;
    }

    // Se o sensor central não detecta linha, mas o esquerdo detecta, virar para a esquerda
    if (left_sensor == 1 && right_sensor == 0)
    {
        last_direction = LEFT;
        return LEFT;
    }

    return last_direction == STOP ? FORWARD : last_direction;
}
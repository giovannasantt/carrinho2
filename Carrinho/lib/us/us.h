#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include <zephyr.h>
#include <device.h>
#include <drivers/gpio.h>
#include <stdint.h>

// Variáveis globais do sensor ultrassônico
extern volatile uint32_t us_echo_duration;
extern volatile uint32_t us_distance;

// Protótipos das funções
/**
 * @brief Converte valores brutos do sensor ultrassônico para centímetros
 * @param valor_bruto Valor bruto lido do sensor
 * @return Distância em centímetros, ou -1 em caso de erro/fora de alcance
 */
int us_para_cm(uint32_t valor_bruto);

/**
 * @brief Rotina de interrupção do sensor ultrassônico
 */
void us_isr(void);

/**
 * @brief Configuração inicial do sensor ultrassônico
 * @param us_dev Ponteiro para o dispositivo GPIO
 */
void setup_us(const struct device *us_dev);

#endif // ULTRASONIC_H
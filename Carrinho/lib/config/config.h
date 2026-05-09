#ifndef CONFIG_H
#define CONFIG_H

#include <zephyr.h>
#include <device.h>
#include <drivers/gpio.h>
#include "pwm.h"

/*
 * Configurações
 */
#define STOP_DISTANCE_CM 20 // Distância mínima para parar o robô (em cm)

// Velocidades dos motores
#define SPEED duty_80 // Velocidade para frente

#define TURN_DURATION_MS 15 // Duração do giro (em milissegundos) ao detectar uma curva

/*
 *
 * Pinagem
 *
 */

/*
 * Definições de Pinos do TPM (Timer Pulse Modulation)
 */
#define INPUT_PORT "GPIO_3" // Porta D = GPIO_3 no seu .dts
#define TPM_MODULE 3749

/*
 * Definições de Pinos dos Sensores IR
 */
// Sensor da esquerda
#define IR_PIN_LEFT 2 // PTD2

// Sensor da direita
#define IR_PIN_RIGHT 0 // PTD0

// Sensor central
#define IR_PIN_CENTER 5 // PTD5

/*
 * Definições de Pinos do Sensor Ultrassônico
 */

// Portas e módulos do sensor ultrassônico
#define US_PORT "GPIO_1" // Porta B = GPIO_1 no seu .dts
#define US_TPM TPM2
#define US_TPM_BASE TPM2_BASE
#define US_GPIO GPIOB

// 48Mhz do TPM_PLLFLL / (PS_128 x 15000) = 25Hz = 40ms
// A distância máxima do sensor ultrassônico é de 5 metros, o que requer um tempo máximo de 30ms para o pulso de eco. Aguardamos mais 10ms para garantir que o pulso seja capturado corretamente.
#define US_TPM_MODULE 15000

// Pino de disparo (trigger)
#define US_TRIG_PIN 2 // PTB2
#define US_TRIG_CHANNEL 0

// Pino de retorno (echo)
#define US_ECHO_PIN 3 // PTB3
#define US_ECHO_CHANNEL 1

// IRQ para o sensor ultrassônico
#define US_TPM_IRQ_LINE TPM2_IRQn
#define US_TPM_IRQ_PRIORITY 1

// Constantes de calibração do sensor ultrassônico
#define US_CALIBRATION_20CM 1320
#define US_CALIBRATION_30CM 1530

// Distância mínima do HC-SR04 é de 2cm, e, apesar da máxima ser 5m, valores acima de 100cm não importam para o robô e podem ser considerados inválidos.
#define US_MIN_DISTANCE_CM 2   // Distância mínima do sensor ultrassônico (em cm)
#define US_MAX_DISTANCE_CM 100 // Distância máxima do sensor ultrassônico (em cm)

/*
 * Definições de Pinos dos Motores
 */
typedef struct
{
    void *tpm;
    int channel;
    int pin;
    GPIO_Type *gpio;
} TpmPin;

// Roda esquerda, frente
static const TpmPin MOTOR_LEFT_FORWARD = {(void *)TPM0_BASE, 1, 4, GPIOA};

// Roda esquerda, trás
static const TpmPin MOTOR_LEFT_BACKWARD = {(void *)TPM0_BASE, 2, 5, GPIOA};

// Roda direita, frente
static const TpmPin MOTOR_RIGHT_FORWARD = {(void *)TPM0_BASE, 4, 4, GPIOD};

// Roda direita, trás
static const TpmPin MOTOR_RIGHT_BACKWARD = {(void *)TPM1_BASE, 0, 12, GPIOA};

/*
 * Constantes de Duty Cycle
 * Estes valores representam os diferentes níveis de velocidade dos motores
 */
#define duty_0 0 // 0% de duty cycle (motor desligado)
#define duty_10 400
#define duty_20 800
#define duty_30 1200
#define duty_40 1600 // O motor só começa a ter força a partir de 40% de duty cycle
#define duty_50 2000
#define duty_60 2400
#define duty_70 2800
#define duty_80 3200
#define duty_90 3600
#define duty_100 4000 // 100% de duty cycle (motor ligado ao máximo)

#endif // CONFIG_H
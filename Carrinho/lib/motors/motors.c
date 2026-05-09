#include <zephyr.h>
#include <device.h>
#include <drivers/gpio.h>
#include "pwm.h"
#include "config.h"

/*
 * Funções de Controle dos Motores
 */

// Roda esquerda para de girar
void left_wheel_stop(void)
{
    pwm_tpm_CnV(MOTOR_LEFT_FORWARD.tpm, MOTOR_LEFT_FORWARD.channel, duty_0);
    pwm_tpm_CnV(MOTOR_LEFT_BACKWARD.tpm, MOTOR_LEFT_BACKWARD.channel, duty_0);
}

// Roda direita para de girar
void right_wheel_stop(void)
{
    pwm_tpm_CnV(MOTOR_RIGHT_FORWARD.tpm, MOTOR_RIGHT_FORWARD.channel, duty_0);
    pwm_tpm_CnV(MOTOR_RIGHT_BACKWARD.tpm, MOTOR_RIGHT_BACKWARD.channel, duty_0);
}

// Para ambos os motores
void stop_motors(void)
{
    left_wheel_stop();
    right_wheel_stop();
}

// Roda esquerda para frente
void left_wheel_forward(uint16_t speed)
{
    pwm_tpm_CnV(MOTOR_LEFT_FORWARD.tpm, MOTOR_LEFT_FORWARD.channel, speed);
    pwm_tpm_CnV(MOTOR_LEFT_BACKWARD.tpm, MOTOR_LEFT_BACKWARD.channel, duty_0);
}

// Roda esquerda para trás
void left_wheel_backward(uint16_t speed)
{
    pwm_tpm_CnV(MOTOR_LEFT_FORWARD.tpm, MOTOR_LEFT_FORWARD.channel, duty_0);
    pwm_tpm_CnV(MOTOR_LEFT_BACKWARD.tpm, MOTOR_LEFT_BACKWARD.channel, speed);
}

// Roda direita para frente
void right_wheel_forward(uint16_t speed)
{
    pwm_tpm_CnV(MOTOR_RIGHT_FORWARD.tpm, MOTOR_RIGHT_FORWARD.channel, speed);
    pwm_tpm_CnV(MOTOR_RIGHT_BACKWARD.tpm, MOTOR_RIGHT_BACKWARD.channel, duty_0);
}

// Roda direita para trás
void right_wheel_backward(uint16_t speed)
{
    pwm_tpm_CnV(MOTOR_RIGHT_FORWARD.tpm, MOTOR_RIGHT_FORWARD.channel, duty_0);
    pwm_tpm_CnV(MOTOR_RIGHT_BACKWARD.tpm, MOTOR_RIGHT_BACKWARD.channel, speed);
}

/*
 * Funções de Movimento
 */

// Virar para a esquerda
void turn_left(void)
{
    printk("Virando para a esquerda ...\n");
    left_wheel_stop();
    right_wheel_forward(SPEED);
}

// Virar para a direita
void turn_right(void)
{
    printk("Virando para a direita ...\n");
    left_wheel_forward(SPEED);
    right_wheel_stop();
}

// Mover para frente
void move_forward(void)
{
    printk("Movendo para frente ...\n");
    left_wheel_forward(SPEED);
    right_wheel_forward(SPEED);
}

// Mover para trás
void move_backward(void)
{
    printk("Movendo para trás ...\n");
    left_wheel_backward(SPEED);
    right_wheel_backward(SPEED);
}

// Parar os motores
void stop(void)
{
    printk("Parando motores ...\n");
    stop_motors();
}

// Configura os motores
void setup_motors(void)
{
    printk("Configurando motores ...\n");

    // Motores
    pwm_tpm_Init(TPM0, TPM_PLLFLL, TPM_MODULE, TPM_CLK, PS_128, EDGE_PWM);
    pwm_tpm_Init(TPM1, TPM_PLLFLL, TPM_MODULE, TPM_CLK, PS_128, EDGE_PWM);

    pwm_tpm_Ch_Init(MOTOR_RIGHT_FORWARD.tpm, MOTOR_RIGHT_FORWARD.channel, TPM_PWM_L, MOTOR_RIGHT_FORWARD.gpio, MOTOR_RIGHT_FORWARD.pin);
    pwm_tpm_Ch_Init(MOTOR_RIGHT_BACKWARD.tpm, MOTOR_RIGHT_BACKWARD.channel, TPM_PWM_L, MOTOR_RIGHT_BACKWARD.gpio, MOTOR_RIGHT_BACKWARD.pin);

    pwm_tpm_Ch_Init(MOTOR_LEFT_FORWARD.tpm, MOTOR_LEFT_FORWARD.channel, TPM_PWM_L, MOTOR_LEFT_FORWARD.gpio, MOTOR_LEFT_FORWARD.pin);
    pwm_tpm_Ch_Init(MOTOR_LEFT_BACKWARD.tpm, MOTOR_LEFT_BACKWARD.channel, TPM_PWM_L, MOTOR_LEFT_BACKWARD.gpio, MOTOR_LEFT_BACKWARD.pin);
}
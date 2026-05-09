#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#include <stdint.h>

/*
 * Funções de Controle dos Motores
 */

// Roda esquerda para de girar
void left_wheel_stop(void);

// Roda direita para de girar
void right_wheel_stop(void);

// Para ambos os motores
void stop_motors(void);

// Roda esquerda para frente
void left_wheel_forward(uint16_t speed);

// Roda esquerda para trás
void left_wheel_backward(uint16_t speed);

// Roda direita para frente
void right_wheel_forward(uint16_t speed);

// Roda direita para trás
void right_wheel_backward(uint16_t speed);

/*
 * Funções de Movimento
 */

// Virar para a esquerda
void turn_left(void);

// Virar para a direita
void turn_right(void);

// Mover para frente
void move_forward(void);

// Mover para trás
void move_backward(void);

// Parar os motores
void stop(void);

void setup_motors(void);

#endif /* MOTOR_CONTROL_H */
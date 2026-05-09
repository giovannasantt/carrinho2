<<<<<<< HEAD
<<<<<<< HEAD
#include <zephyr.h>
#include <device.h>
#include <drivers/gpio.h>
#include "pwm.h"
#include "us.h"
#include "motors.h"
#include "ir.h"
#include "config.h"

/*
 * Funções de Setup
 * Estas funções são responsáveis pela inicialização dos dispositivos e dos motores.
 */

// Configura o GPIO
const struct device *setup_device(const char *name)
{
	printk("Configurando dispositivo ...\n");
	const struct device *input_dev;
	input_dev = device_get_binding(name);
	if (input_dev == NULL)
	{
		printk("Erro ao obter o dispositivo %s\n", name);
		return NULL;
	}
	return input_dev;
}

// Função principal
void main(void)
{
	printk("Iniciando o robô seguidor de linha ...\n");

	// Configura o dispositivo de entrada (GPIO)
	const struct device *input_dev = setup_device(INPUT_PORT);
	if (input_dev == NULL)
	{
		return;
	}

	// Configura os sensores IR, ultrassônico e motores

	const struct device *us_dev = setup_device(US_PORT);
	if (input_dev == NULL)
	{
		return;
	}

	setup_ir(input_dev);
	setup_us(us_dev);
	setup_motors();

	move_forward();

	// Loop principal
	while (1)
	{
		Direction previous_direction = last_direction;

		// Executa o movimento com ou sem correção
		switch (get_direction(input_dev))
		{
		case FORWARD:
			if (previous_direction != FORWARD)
			{
				move_forward();
			}
			break;
		case LEFT:
			if (previous_direction != LEFT)
			{
				turn_left();
				k_busy_wait(TURN_DURATION_MS * 1000);
			}
			break;
		case RIGHT:
			if (previous_direction != RIGHT)
			{
				turn_right();
				k_busy_wait(TURN_DURATION_MS * 1000);
			}
			break;
		case BACKWARD:
			if (previous_direction != BACKWARD)
			{
				move_backward();
			}
			break;
		case STOP:
			if (previous_direction != STOP)
			{
				stop();
			}
			break;
		}
	}
=======
=======
>>>>>>> 3d6fa45b252d6fc7cf3e705be2f17a4530c0aa5d
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

static const struct gpio_dt_spec sensor1 =
    GPIO_DT_SPEC_GET(DT_ALIAS(sensor_ir1), gpios);

static const struct gpio_dt_spec sensor2 =
    GPIO_DT_SPEC_GET(DT_ALIAS(sensor_ir2), gpios);

int main(void)
{
    int val1, val2;

    if (!gpio_is_ready_dt(&sensor1)) {
        printk("Erro: sensor IR 1 nao esta pronto\n");
        return ;
    }

    if (!gpio_is_ready_dt(&sensor2)) {
        printk("Erro: sensor IR 2 nao esta pronto\n");
        return ;
    }

    gpio_pin_configure_dt(&sensor1, GPIO_INPUT);
    gpio_pin_configure_dt(&sensor2, GPIO_INPUT);

    printk("Sensores IR iniciados.\n");


    while (1) {
    val1 = gpio_pin_get_dt(&sensor1);
    val2 = gpio_pin_get_dt(&sensor2);

    /* Mostra o valor bruto sempre, independente do resultado */
    printk("IR1=%d | IR2=%d\n", val1, val2);

    k_msleep(500);
}

    return 0;
<<<<<<< HEAD
>>>>>>> 3d6fa45b252d6fc7cf3e705be2f17a4530c0aa5d
=======
>>>>>>> 3d6fa45b252d6fc7cf3e705be2f17a4530c0aa5d
}
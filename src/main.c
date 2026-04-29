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
}
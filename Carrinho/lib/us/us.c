#include <zephyr.h>
#include <device.h>
#include <drivers/gpio.h>
#include "pwm.h"
#include "config.h"

volatile uint32_t us_echo_duration = 0;
volatile uint32_t us_distance = 0;

int us_to_cm(uint32_t raw_value)
{
    // Valores de calibração
    const uint32_t value_ref1 = US_CALIBRATION_20CM; // Valor de calibração do sensor para 20cm
    const int distancia_ref1 = 20;                   // Distância de referência em cm

    const uint32_t value_ref2 = US_CALIBRATION_30CM; // Valor de calibração do sensor para 30cm
    const int distancia_ref2 = 30;                   // Distância de referência em cm

    // Cálculo da conversão linear
    // Fórmula: distancia = m * valor + b
    // onde m = (dist2 - dist1) / (val2 - val1)
    // e b = dist1 - m * val1

    float m = (float)(distancia_ref2 - distancia_ref1) / (float)(value_ref2 - value_ref1);
    float b = distancia_ref1 - m * value_ref1;

    int distance_cm = (int)(m * raw_value + b);

    // Verificação de valores válidos (evita distâncias negativas ou muito grandes)
    if (distance_cm < 0)
    {
        return -1;
    }
    if (distance_cm > 400)
    {              // Limite máximo razoável para sensor ultrassônico
        return -1; // Indica erro/fora de alcance
    }

    return distance_cm;
}

// Esta função é chamada quando o pulso de eco do sensor ultrassônico é recebido.
void us_isr(void)
{
    // Limpa a flag de interrupção
    US_TPM->STATUS |= TPM_STATUS_CH1F_MASK;

    us_echo_duration = US_TPM->CONTROLS[US_ECHO_CHANNEL].CnV;

    // Calcula a distância em cm
    int distance_cm = us_to_cm(us_echo_duration);

    // Verifica se a distância está dentro dos limites do sensor ultrassônico, descarta valores fora do intervalo
    if (distance_cm < US_MIN_DISTANCE_CM || distance_cm > US_MAX_DISTANCE_CM)
    {
        us_distance = -1;
        return;
    }

    us_distance = distance_cm;
}

void setup_us(const struct device *us_dev)
{
    printk("Configurando Ultrassônico ...\n");

    gpio_pin_configure(us_dev, US_TRIG_PIN, GPIO_OUTPUT);
    gpio_pin_configure(us_dev, US_ECHO_PIN, GPIO_INPUT | GPIO_PULL_DOWN);

    // Sensor ultrassônico
    IRQ_CONNECT(US_TPM_IRQ_LINE, US_TPM_IRQ_PRIORITY, us_isr, NULL, 0);
    irq_enable(US_TPM_IRQ_LINE);

    pwm_tpm_Init(TPM2, TPM_PLLFLL, US_TPM_MODULE, TPM_CLK, PS_128, EDGE_PWM);

    pwm_tpm_Ch_Init(US_TPM_BASE, US_TRIG_CHANNEL, TPM_PWM_H, US_GPIO, US_TRIG_PIN);
    pwm_tpm_CnV(US_TPM_BASE, US_TRIG_CHANNEL, 4);

    // Ao pegarmos apenas o falling edge do pulso de eco, a duração do pulso será capturada
    pwm_tpm_Ch_Init(US_TPM_BASE, US_ECHO_CHANNEL, TPM_INPUT_CAPTURE_FALLING | TPM_CHANNEL_INTERRUPT, US_GPIO, US_ECHO_PIN);
}
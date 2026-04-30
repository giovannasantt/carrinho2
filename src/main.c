
/*
#include <zephyr/kernel.h>             // Funções básicas do Zephyr (ex: k_msleep, k_thread, etc.)
#include <zephyr/device.h>             // API para obter e utilizar dispositivos do sistema
#include <zephyr/drivers/gpio.h>       // API para controle de pinos de entrada/saída (GPIO)
#include <pwm_z42.h>                // Biblioteca personalizada com funções de controle do TPM (Timer/PWM Module)
*/

/*
// Define o valor do registrador MOD do TPM para configurar o período do PWM
#define TPM_MODULE 1000         // Define a frequência do PWM fpwm = (TPM_CLK / (TPM_MODULE * PS))
// Valores de duty cycle correspondentes a diferentes larguras de pulso
uint16_t leddesligado  = TPM_MODULE;       
uint16_t duty_50  = TPM_MODULE/2;   // 50% de duty cycle (meio brilho)
uint16_t duty_75  = TPM_MODULE/4; 
uint16_t duty_100  = TPM_MODULE/10; 
//uint16_t duty_100  = TPM_MODULE/10; 
*/


/*
int main(void)
{
    // Inicializa o módulo TPM2 com:
    // - base do TPMx
    // - fonte de clock PLL/FLL (TPM_CLK)
    // - valor do registrador MOD
    // - tipo de clock (TPM_CLK)
    // - prescaler de 1 a 128 (PS)
    // - modo de operação EDGE_PWM
    pwm_tpm_Init(TPM2, TPM_PLLFLL, TPM_MODULE, TPM_CLK, PS_128, EDGE_PWM);

    // Inicializa o canal 0 do TPM2 para gerar sinal PWM na porta GPIOB_18
    // - modo TPM_PWM_H (nível alto durante o pulso)
    pwm_tpm_Ch_Init(TPM2, 0, TPM_PWM_H, GPIOB, 18);
    pwm_tpm_Ch_Init(TPM2, 1, TPM_PWM_H, GPIOB, 19);
    // Loop infinito

	/*
    for (;;)
    {
		pwm_tpm_CnV(TPM2, 0, duty_100);
		pwm_tpm_CnV(TPM2, 1, duty_50);
		k_msleep(1000); 
		pwm_tpm_CnV(TPM2, 0, duty_75); // O programa poderia alterar o duty cycle dinamicamente aqui se desejado
		pwm_tpm_CnV(TPM2, 1, duty_50);
		k_msleep(1000); // Aguarda 1 segundo antes de repetir o ciclo
		pwm_tpm_CnV(TPM2, 0, duty_100);
		pwm_tpm_CnV(TPM2, 1, duty_50);
		k_msleep(1000); // Aguarda 1 segundo antes de repetir o ciclo
		pwm_tpm_CnV(TPM2, 0, leddesligado);
		pwm_tpm_CnV(TPM2, 1, leddesligado);
		k_msleep(1000); // Aguarda 1 segundo antes de repetir o ciclo
	
    }

    return 0;
}*/

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <pwm_z42.h>

static const struct gpio_dt_spec sensor_esq = GPIO_DT_SPEC_GET(DT_ALIAS(sensor_ir1), gpios);
static const struct gpio_dt_spec sensor_dir = GPIO_DT_SPEC_GET(DT_ALIAS(sensor_ir2), gpios);

#define TPM_MODULE          1000
#define DUTY_VELOCIDADE     (TPM_MODULE * 80 / 100)
#define DUTY_ZERO           0

/* Novos Pinos de Direção - PORTE */
#define M1_IN1 2 // PTE2
#define M1_IN2 3 // PTE3
#define M2_IN1 4 // PTE4
#define M2_IN2 5 // PTE5

int main(void){
    // Instancia o PORTE para os motores e mantém o PWM no GPIOB
    const struct device *port_e = DEVICE_DT_GET(DT_NODELABEL(gpioe));

    if (!device_is_ready(port_e)) {
        printk("ERRO: PORTE não está pronto\n");
        return -1;
    }
    
    /* Configuração do PWM (Mantido no TPM2 / PTB18 e PTB19) */
    pwm_tpm_Init(TPM2,  TPM_PLLFLL, TPM_MODULE, TPM_CLK, PS_128, EDGE_PWM);
    pwm_tpm_Ch_Init(TPM2, 0, TPM_PWM_H, GPIOB, 18); // PWM Motor Esq
    pwm_tpm_Ch_Init(TPM2, 1, TPM_PWM_H, GPIOB, 19); // PWM Motor Dir

    /* Configuração dos pinos de direção no PORTE */
    gpio_pin_configure(port_e, M1_IN1, GPIO_OUTPUT_INACTIVE);
    gpio_pin_configure(port_e, M1_IN2, GPIO_OUTPUT_INACTIVE);
    gpio_pin_configure(port_e, M2_IN1, GPIO_OUTPUT_INACTIVE);
    gpio_pin_configure(port_e, M2_IN2, GPIO_OUTPUT_INACTIVE);

    gpio_pin_configure_dt(&sensor_esq, GPIO_INPUT);
    gpio_pin_configure_dt(&sensor_dir, GPIO_INPUT);

    while (1) {
        int leitura_esq = gpio_pin_get_dt(&sensor_esq);
        int leitura_dir = gpio_pin_get_dt(&sensor_dir);
        
        // --- MOTOR ESQUERDO ---
        if (leitura_esq == 1) { // Se PRETO → gira
            gpio_pin_set(port_e, M1_IN1, 1);
            gpio_pin_set(port_e, M1_IN2, 0);
            pwm_tpm_CnV(TPM2, 0, DUTY_VELOCIDADE);
        } else {                // Se BRANCO → para
            gpio_pin_set(port_e, M1_IN1, 0);
            gpio_pin_set(port_e, M1_IN2, 0); 
            pwm_tpm_CnV(TPM2, 0, DUTY_ZERO);
        }
        
        // --- MOTOR DIREITO ---
        if (leitura_dir == 1) { // Se PRETO → gira
            gpio_pin_set(port_e, M2_IN1, 1);
            gpio_pin_set(port_e, M2_IN2, 0);
            pwm_tpm_CnV(TPM2, 1, DUTY_VELOCIDADE);
        } else {                // Se BRANCO → para
            gpio_pin_set(port_e, M2_IN1, 0); 
            gpio_pin_set(port_e, M2_IN2, 0); 
            pwm_tpm_CnV(TPM2, 1, DUTY_ZERO);
        }
        
        // Otimização: Delay reduzido de 100ms para 20ms para leitura mais ágil e frenagem imediata
        k_msleep(20); 
    }
}
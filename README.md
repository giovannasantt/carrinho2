
# 🏎️ Projeto: Carrinho Seguidor de Linha 

**Disciplina:** Microcontroladores  
**Desenvolvedoras:** Barbara dos Santos e Giovanna Santana  
**Plataforma:** NXP Freedom KL25Z (Cortex-M0+ @ 48MHz)   
**Stack:** Zephyr RTOS, VSCode e PlatformIO

---

## 1. Visão Geral
Este projeto consiste em um robô autônomo capaz de navegar seguindo uma linha preta e realizar paradas de segurança ao detectar obstáculos. O sistema utiliza uma lógica de decisão que processa entradas de sensores infravermelhos e ultrassônicos para controlar dois motores DC via PWM.

## 2. Hardware e Pinagem
Para o funcionamento correto, a placa **FRDM-KL25Z** coordena os seguintes componentes:

| Componente | Função | Pino KL25Z | Periférico |
| :--- | :--- | :--- | :--- |
| **3x Módulos IR** | Detecção de linha | PTD2, PTD0, PTD5 | GPIO  |
| **HC-SR04 (TRIG)** | Gatilho do sensor | PTB2 | TPM2 (Ch 0)  |
| **HC-SR04 (ECHO)** | Retorno do eco | PTB3 | TPM2 (Ch 1)  |
| **Motor Esq (F/T)** | Tração Esquerda | PTA4 / PTA5 | TPM0 (Ch 1/2) |
| **Motor Dir (F/T)** | Tração Direita | PTD4 / PTA12 | TPM0/1  |
| **Ponte H L298N** | Driver de potência | - | - |

> **⚠️ Nota de Segurança:** O pino ECHO do sensor ultrassônico opera em 5V. Foi utilizado um **divisor resistivo (1kΩ + 2kΩ)** para reduzir a tensão para 3.3V, protegendo a entrada da KL25Z.

---

## 3. Etapas de Desenvolvimento

### 3.1 Integração de Biblioteca PWM
Nesta fase inicial, configuramos os módulos TPM para gerar sinais de PWM com período definido por `TPM_MODULE = 3749`. Isso permitiu o controle preciso da velocidade dos motores através do ajuste do *duty cycle* (ex: 2800 pulsos ativos para ~74.7% de potência).
* **Status:** Concluído sem intercorrências.
* **Vídeo:** https://github.com/user-attachments/assets/8e635a45-4005-4afd-8d76-e8f998f44a96




### 3.2 Acionamento da Ponte H e Ajustes Físicos
Enfrentamos dificuldades com o hardware da Ponte H e a estabilidade das conexões. 
* **Desafio:** Instabilidade no acionamento e problemas de contato.
* **Solução:** Realizamos ajustes na estrutura física e garantimos o **GND comum** entre a bateria de tração (6-9V) e a placa lógica
. Sem o terra comum, os sinais lógicos não seriam interpretados corretamente.
* **Vídeo:** https://github.com/user-attachments/assets/f7b4bf88-da60-4909-8ed8-1d590e859e3c



### 3.3 Integração Final (Controle Digital)
A etapa final uniu a lógica de navegação com os sensores em tempo real.
* **Compensação via Código:** Para lidar com as variações de torque da Ponte H, implementamos uma compensação lógica para equilibrar os motores.
* **Calibração de Sensores:** O maior desafio foi a calibração dos sensores infravermelhos (IR) para lidar com a reflexão da luz e a largura da linha.
* **Sensor Ultrassônico:** Implementado via **Input Capture** e interrupções (ISR) para maior precisão. A distância é calculada por interpolação linear para compensar latências de hardware.
* **Vídeo Final:** https://github.com/user-attachments/assets/a02caa82-54d2-4b02-904d-3d39b45f5df4


---

## 4. Lógica de Software
O código utiliza uma máquina de estados simplificada dentro do loop principal (`main.c`):
1.  **Leitura:** Verifica os sensores IR e o ultrassônico.
2.  **Decisão:** Se a distância for $\le 20\text{cm}$, o estado é `STOP`. Caso contrário, segue a linha baseado nos sensores esquerdo/direito.
3.  **Execução:** Atualiza os registros de PWM apenas se houver mudança de estado, evitando *glitches* no movimento.

---

## 5. Como Rodar o Projeto
1. Instale o **VSCode** com a extensão **PlatformIO**.
2. Clone este repositório.
3. Conecte a **FRDM-KL25Z** via USB.
4. Realize o *Build* e *Upload* através do ambiente configurado para **Zephyr RTOS**.

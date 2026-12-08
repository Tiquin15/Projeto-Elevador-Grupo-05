# Projeto Elevador – Grupo 05

## Descrição

O projeto consiste no desenvolvimento de um sistema automatizado de controle de um elevador de quatro andares (0 ao 3), utilizando o microcontrolador PIC16F1827.

O sistema é responsável por controlar a movimentação do elevador, identificar sua posição, gerenciar solicitações de deslocamento e apresentar informações sobre seu funcionamento.

## Implementação

O projeto foi desenvolvido em linguagem C, utilizando o MPLAB X IDE, o compilador XC8 e o MCC Classic para configuração dos periféricos do microcontrolador.

A identificação dos andares é realizada por sensores magnéticos Hall A3144, enquanto um encoder é utilizado para medir o deslocamento e a velocidade do elevador.

O acionamento do motor DC é realizado por meio do driver TB6612FNG, com controle de sentido de rotação e velocidade por PWM.

O sistema também possui um sensor LM35 para monitoramento de temperatura e um display de matriz de LEDs controlado pelo MAX7219 para exibição de informações.

A comunicação serial é realizada por meio do módulo Bluetooth HC-06, utilizando um aplicativo Bluetooth para enviar solicitações ao elevador. Os comandos seguem o formato `$OD`, no qual `O` representa o andar de origem e `D` representa o andar de destino, permitindo definir os deslocamentos desejados.

O software foi organizado em módulos, separando as funções de controle, motores, sensores, comunicação, temperatura, display e temporização, facilitando a organização e a manutenção do código.

## Tecnologias utilizadas

- PIC16F1827
- Linguagem C
- MPLAB X IDE
- MCC Classic
- Compilador XC8
- Git e GitHub

## Integrantes

- Victor Rodrigues Magalhães
- Marcus Augustus Fernandes Guimaraes
- Sarah Loriato Nazareth Franco

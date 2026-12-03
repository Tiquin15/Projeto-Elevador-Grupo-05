#ifndef SENSORES_H
#define SENSORES_H

#include <stdint.h>

/* Inicialização dos sensores */
void Sensores_Initialize(void);

/* Processamento de posição e velocidade */
void Sensores_Processar(void);

/* Retorna o último andar identificado (0 a 3) ou 255 entre andares */
uint8_t Sensores_ObterAndar(void);

/* Retorna a posição em milímetros */
uint16_t Sensores_ObterPosicao(void);

/* Retorna a velocidade em décimos de mm/s */
uint16_t Sensores_ObterVelocidade(void);

#endif
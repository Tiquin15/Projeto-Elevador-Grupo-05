#ifndef ELEVADOR_H
#define ELEVADOR_H

#include <stdint.h>

/* Valores para indicar informação ainda indisponível */
#define ELEVADOR_SEM_VALOR_8   255u
#define ELEVADOR_SEM_VALOR_16  65535u

/* Estados do motor */
#define ELEVADOR_MOTOR_PARADO    0u
#define ELEVADOR_MOTOR_SUBINDO   1u
#define ELEVADOR_MOTOR_DESCENDO  2u

/* Quantidade de andares e solicitações */
#define ELEVADOR_QTD_ANDARES       4u
#define ELEVADOR_MAX_SOLICITACOES  5u

/* Informações gerais do elevador */
typedef struct
{
    uint8_t origem;
    uint8_t destino;
    uint8_t andar_atual;
    uint8_t estado_motor;
    uint8_t andares_pendentes;

    uint16_t posicao_mm;
    uint16_t velocidade;   /* Décimos de mm/s */
    uint16_t temperatura;  /* Décimos de °C */

} EstadoElevador_t;

#endif
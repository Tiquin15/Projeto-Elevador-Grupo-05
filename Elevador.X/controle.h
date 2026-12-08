#ifndef CONTROLE_H
#define CONTROLE_H

#include <stdint.h>
#include "elevador.h"

/* Resultado ao adicionar uma solicitação */
typedef enum
{
    CONTROLE_OK = 0,
    CONTROLE_FILA_CHEIA,
    CONTROLE_ANDAR_INVALIDO,
    CONTROLE_ANDARES_IGUAIS
} Controle_Resultado_t;

/* Inicialização do módulo */
void Controle_Initialize(void);

/* Executa a lógica de controle do elevador */
void Controle_Processar(void);

/* Adiciona uma solicitação à fila */
Controle_Resultado_t Controle_AdicionarSolicitacao(
    uint8_t origem,
    uint8_t destino
);

/* Atualiza origem, destino, estado_motor e andares_pendentes. */
void Controle_ObterEstado(EstadoElevador_t *estado);

#endif
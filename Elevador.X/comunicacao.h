#ifndef COMUNICACAO_H
#define COMUNICACAO_H

#include <stdint.h>
#include "elevador.h"

/* Inicialização da comunicação Bluetooth */
void Comunicacao_Initialize(void);

/* Processa os dados recebidos e a transmissão */
void Comunicacao_Processar(void);

/* Verifica se chegou uma solicitação válida */
uint8_t Comunicacao_ReceberSolicitacao(
    uint8_t *origem,
    uint8_t *destino
);

/* Envia as informações de telemetria */
void Comunicacao_EnviarTelemetria(
    const EstadoElevador_t *estado
);

#endif
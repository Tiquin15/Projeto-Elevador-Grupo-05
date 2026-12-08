#ifndef COMUNICACAO_H
#define COMUNICACAO_H

#include <stdint.h>
#include <stdbool.h>
#include "elevador.h"

void COM_Inicializar(void);
void COM_AtualizarRX(void);
bool COM_TemNovaSolicitacao(uint8_t *origem, uint8_t *destino);
void COM_MontarTelemetria(const EstadoElevador_t *dados);
void COM_ProcessarTX(void);

#endif
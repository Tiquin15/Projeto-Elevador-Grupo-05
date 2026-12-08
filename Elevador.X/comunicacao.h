#ifndef COMUNICACAO_H
#define COMUNICACAO_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint8_t andar_atual;    // A: 0..3
    uint8_t andar_destino;  // D: 0..3
    uint8_t estado_motor;   // M: 0 (parado), 1 (subindo), 2 (descendo)
    uint16_t posicao_mm;    // HHH: 0..180
    float velocidade_mms;   // VV.V: 0.0..51.1
    float temperatura_c;    // TTT.T: 0.0..99.9
} Telemetria_t;

void COM_Inicializar(void);
void COM_AtualizarRX(void);
bool COM_TemNovaSolicitacao(uint8_t *origem, uint8_t *destino);
void COM_EnviarTelemetria(const Telemetria_t *dados);

#endif
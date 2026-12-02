
#ifndef TEMPO_H
#define TEMPO_H

#include <stdint.h>

void Tempo_Initialize(void);
uint32_t Tempo_Millis(void);
uint32_t Tempo_Decorrido(uint32_t instanteInicial);

#endif

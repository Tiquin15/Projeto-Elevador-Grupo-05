#ifndef TEMPERATURA_H
#define TEMPERATURA_H

#include <stdint.h>

/* Inicialização do módulo */
void Temperatura_Initialize(void);

/* Realiza o processamento periódico da temperatura */
void Temperatura_Processar(void);

/* Retorna a temperatura em décimos de °C */
uint16_t Temperatura_ObterValor(void);

#endif
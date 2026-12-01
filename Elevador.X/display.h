#ifndef DISPLAY_H
#define DISPLAY_H

#include "elevador.h"

/* Inicialização do display */
void Display_Initialize(void);

/* Atualiza as informações exibidas */
void Display_Processar(const EstadoElevador_t *estado);

#endif
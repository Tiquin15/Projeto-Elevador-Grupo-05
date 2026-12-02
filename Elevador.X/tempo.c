
#include "tempo.h"
#include "mcc_generated_files/mcc.h"

/* Contador de interrupções do Timer0 */
static volatile uint32_t contadorMillis = 0;

/* Rotina executada a cada interrupção do Timer0 */
static void Tempo_Interrupcao(void)
{
    contadorMillis++;
}

/* Inicializa a base de tempo */
void Tempo_Initialize(void)
{
    contadorMillis = 0;

    TMR0_SetInterruptHandler(Tempo_Interrupcao);
}

/* Retorna o tempo decorrido em milissegundos */
uint32_t Tempo_Millis(void)
{
    uint32_t tempo;

    INTERRUPT_GlobalInterruptDisable();
    tempo = contadorMillis;
    INTERRUPT_GlobalInterruptEnable();

    return tempo;
}

/* Retorna o tempo decorrido desde um instante inicial */
uint32_t Tempo_Decorrido(uint32_t instanteInicial)
{
    return Tempo_Millis() - instanteInicial;
}


#include "temperatura.h"
#include "elevador.h"
#include "mcc_generated_files/mcc.h"

/* Referencia do ADC configurada no MCC: VDD nominal de 5 V. */
#define ADC_VREF_MV         5000UL
#define ADC_VALOR_MAXIMO    1023UL
#define TEMPERATURA_MAXIMA  999u  /* 99,9 graus C: limite da telemetria. */

/* Temperatura armazenada em decimos de grau Celsius. */
static uint16_t temperaturaAtual = ELEVADOR_SEM_VALOR_16;

/** Inicializa o modulo. */
void Temperatura_Initialize(void)
{
    /* LM35 conectado a RA2/AN2, identificado como TEMP no MCC. */
    TEMP_SetDigitalInput();
    TEMP_SetAnalogMode();
    ADC_SelectChannel(TEMP);

    /* Nenhuma amostra foi realizada ainda. */
    temperaturaAtual = ELEVADOR_SEM_VALOR_16;
}

/** Le o LM35 e atualiza a temperatura. Chamar periodicamente. */
void Temperatura_Processar(void)
{
    uint16_t leituraADC;
    uint16_t temperatura;

    /* ADC_GetConversion seleciona o canal, aguarda aquisicao e conversao.
     * O resultado do MCC esta justificado a esquerda (ADFM = 0).
     * Deslocar 6 bits recupera os 10 bits do ADC (0 a 1023).
     */
    leituraADC = (uint16_t)(ADC_GetConversion(TEMP) >> 6);

    /* LM35: 10 mV/grau C, portanto 1 mV equivale a 0,1 grau C.
     * Calcula em inteiros de 32 bits, com arredondamento ao mais proximo.
     */
    temperatura = (uint16_t)(((uint32_t)leituraADC * ADC_VREF_MV)
                            / ADC_VALOR_MAXIMO);

    /* Limita ao formato previsto para a telemetria (nao e protecao termica). */
    if (temperatura > TEMPERATURA_MAXIMA)
    {
        temperatura = TEMPERATURA_MAXIMA;
    }

    temperaturaAtual = temperatura;
}

/** Retorna a ultima temperatura medida, em decimos de grau Celsius. */
uint16_t Temperatura_ObterValor(void)
{
    return temperaturaAtual;
}

#include "display.h"
#include "elevador.h"
#include "mcc_generated_files/mcc.h"

/* Registradores de controle do MAX7219. */
#define MAX_DECODE_MODE   0x09u
#define MAX_INTENSITY     0x0Au
#define MAX_SCAN_LIMIT    0x0Bu
#define MAX_SHUTDOWN      0x0Cu
#define MAX_DISPLAY_TEST  0x0Fu

/* Cada byte representa uma coluna: bit 7 no topo, bit 0 na base.
 * Indice 0 a 3 corresponde aos andares fisicos 1 a 4 da Figura 5.
 */
static const uint8_t numeros[4][4] = {
    {0x7Eu, 0x81u, 0x81u, 0x7Eu}, /* 0 */
    {0x21u, 0x41u, 0xFFu, 0x01u}, /* 1 */
    {0x43u, 0x85u, 0x89u, 0x71u}, /* 2 */
    {0x42u, 0x81u, 0x91u, 0x6Eu}, /* 3 */
//    {0xF0u, 0x10u, 0x10u, 0xFFu}  /* 4 */
};

/* Guarda o ultimo quadro para evitar transmissao sem mudancas. */
static uint8_t quadroAnterior[8];

/** Envia um endereco e um dado ao MAX7219, com CS em RB1. */
static void MAX7219_Escrever(uint8_t endereco, uint8_t dado)
{
    RB1_SetLow();
    SPI1_ExchangeByte(endereco);
    SPI1_ExchangeByte(dado);
    RB1_SetHigh();
}

/** Inicializa a matriz. */
void Display_Initialize(void)
{
    uint8_t i;

    /* CS inativo em nivel alto. SCK e SDO ja configurados pelo MCC. */
    RB1_SetHigh();
    SPI1_Initialize();

    MAX7219_Escrever(MAX_DISPLAY_TEST, 0x00u);
    MAX7219_Escrever(MAX_SHUTDOWN, 0x00u);
    MAX7219_Escrever(MAX_DECODE_MODE, 0x00u);
    MAX7219_Escrever(MAX_SCAN_LIMIT, 0x07u);
    MAX7219_Escrever(MAX_INTENSITY, 0x03u);

    /* Limpa os oito digitos (colunas) antes de ligar a matriz. */
    for (i = 0; i < 8u; i++)
    {
        MAX7219_Escrever((uint8_t)(i + 1u), 0x00u);
        quadroAnterior[i] = 0x00u;
    }
    MAX7219_Escrever(MAX_SHUTDOWN, 0x01u);
}

/** Atualiza andar, movimento e andares pendentes a partir do estado. */
void Display_Processar(const EstadoElevador_t *estado)
{
    uint8_t quadro[8] = {0};
    uint8_t i;

    if (estado == 0)
    {
        return;
    }

    /* Colunas 1 a 4: ultimo andar atingido. Andar invalido fica apagado. */
    if (estado->andar_atual < ELEVADOR_QTD_ANDARES)
    {
        for (i = 0; i < 4u; i++)
        {
            quadro[i] = numeros[estado->andar_atual][i];
        }
    }

    /* Coluna 5 vazia; colunas 6 a 8, bits 7 a 5: movimento. */
    switch (estado->estado_motor)
    {
        case ELEVADOR_MOTOR_SUBINDO:
            quadro[5] = 0x40u;
            quadro[6] = 0x80u;
            quadro[7] = 0x40u;
            break;

        case ELEVADOR_MOTOR_DESCENDO:
            quadro[5] = 0x40u;
            quadro[6] = 0x20u;
            quadro[7] = 0x40u;
            break;

        case ELEVADOR_MOTOR_PARADO:
            quadro[5] = 0x40u;
            quadro[6] = 0x40u;
            quadro[7] = 0x40u;
            break;

        default:
            break; /* Movimento desconhecido: sem simbolo. */
    }

    /* Convencao de integracao: bit n = andar interno n pendente (0 a 3).
     * Coluna 8, bits 3 a 0.
     */
    if (estado->andares_pendentes != ELEVADOR_SEM_VALOR_8)
    {
        quadro[7] |= (uint8_t)(estado->andares_pendentes & 0x0Fu);
    }

    /* Envia somente as colunas que mudaram. */
    for (i = 0; i < 8u; i++)
    {
        if (quadro[i] != quadroAnterior[i])
        {
            MAX7219_Escrever((uint8_t)(i + 1u), quadro[i]);
            quadroAnterior[i] = quadro[i];
        }
    }
}

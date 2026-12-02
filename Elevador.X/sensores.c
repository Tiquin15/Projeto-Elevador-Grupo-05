
#include "sensores.h"
#include "elevador.h"
#include "mcc_generated_files/mcc.h"

/* Eventos registrados pelas interrupções dos sensores */
static volatile uint8_t eventoS1 = 0;
static volatile uint8_t eventoS2 = 0;

/* Estado atual do elevador */
static volatile uint8_t andarAtual = ELEVADOR_SEM_VALOR_8;
static volatile uint16_t posicaoAtual = 0;

/*
 * Encoder:
 * 215 pulsos correspondem a 180 mm.
 * A posição é armazenada em uma escala interna
 * para preservar as frações de milímetro.
 */
#define ENCODER_PULSOS_CURSO  215L
#define CURSO_MM              180L
#define ESCALA_POSICAO        2150L

static int32_t posicaoNumerador = 0;
static uint8_t encoderAnterior = 0;

/* Interrupção do sensor S1 (RB0) */
static void Sensores_S1_Interrupcao(void)
{
    eventoS1 = 1;
}

/* Interrupção do sensor S2 (RB3) */
static void Sensores_S2_Interrupcao(void)
{
    eventoS2 = 1;
}

void Sensores_Initialize(void)
{
    eventoS1 = 0;
    eventoS2 = 0;

    andarAtual = ELEVADOR_SEM_VALOR_8;
    posicaoAtual = 0;

    posicaoNumerador = 0;

    /* Registra as rotinas de interrupção IOC */
    IOCBF0_SetInterruptHandler(Sensores_S1_Interrupcao);
    IOCBF3_SetInterruptHandler(Sensores_S2_Interrupcao);

    /* Guarda o estado inicial do encoder */
    encoderAnterior = ENC_GetValue();

    /* Identifica se o elevador já está em algum andar */
    Sensores_Processar();
}

void Sensores_Processar(void)
{
    uint8_t s1;
    uint8_t s2;
    uint8_t s3;
    uint8_t s4;
    uint8_t encoderAtual;

    /* Leitura dos sensores Hall */
    s1 = (S1_GetValue() == 0);
    s2 = (S2_GetValue() == 0);
    s3 = CMP1_GetOutputStatus();
    s4 = CMP2_GetOutputStatus();

    /* Consome os eventos das interrupções */
    eventoS1 = 0;
    eventoS2 = 0;

    /* Leitura e detecção de borda do encoder */
    encoderAtual = ENC_GetValue();

    if ((encoderAtual != 0) && (encoderAnterior == 0))
    {
        /* DIR = 1: subindo */
        if (DIR_GetValue() != 0)
        {
            posicaoNumerador += 1800L;
        }
        /* DIR = 0: descendo */
        else
        {
            posicaoNumerador -= 1800L;
        }
    }

    encoderAnterior = encoderAtual;

    /* Limites físicos do percurso */
    if (posicaoNumerador < 0)
    {
        posicaoNumerador = 0;
    }

    if (posicaoNumerador > (180L * ESCALA_POSICAO))
    {
        posicaoNumerador = 180L * ESCALA_POSICAO;
    }

    /* Identificação dos andares pelos sensores Hall */
    if (s1)
    {
        andarAtual = 0;
        posicaoNumerador = 0;
    }
    else if (s2)
    {
        andarAtual = 1;
        posicaoNumerador = 60L * ESCALA_POSICAO;
    }
    else if (s3)
    {
        andarAtual = 2;
        posicaoNumerador = 120L * ESCALA_POSICAO;
    }
    else if (s4)
    {
        andarAtual = 3;
        posicaoNumerador = 180L * ESCALA_POSICAO;
    }

    /* Atualiza a posição em milímetros */
    posicaoAtual = (uint16_t)(posicaoNumerador / ESCALA_POSICAO);
}

uint8_t Sensores_ObterAndar(void)
{
    return andarAtual;
}

uint16_t Sensores_ObterPosicao(void)
{
    return posicaoAtual;
}

uint16_t Sensores_ObterVelocidade(void)
{
    /* Será implementada em uma próxima etapa */
    return 0;
}

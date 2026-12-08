
#include "sensores.h"
#include "elevador.h"
#include "tempo.h"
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

/* Tempo máximo sem pulsos antes de considerar o motor parado */
#define TEMPO_SEM_PULSO_MS    250UL

/* Constante para calcular a velocidade em décimos de mm/s */
#define CONSTANTE_VELOCIDADE  8372UL

static int32_t posicaoNumerador = 0;
static uint8_t encoderAnterior = 0;

/* Variáveis de medição da velocidade */
static uint32_t instantePulsoAnterior = 0;
static uint16_t velocidadeAtual = 0;
static uint8_t primeiroPulso = 1;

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

    velocidadeAtual = 0;
    instantePulsoAnterior = Tempo_Millis();
    primeiroPulso = 1;

    IOCBF0_SetInterruptHandler(Sensores_S1_Interrupcao);
    IOCBF3_SetInterruptHandler(Sensores_S2_Interrupcao);

    encoderAnterior = ENC_GetValue();

    Sensores_Processar();
}

void Sensores_Processar(void)
{
    uint8_t s1, s2, s3, s4;
    uint8_t encoderAtual;

    uint32_t instanteAtual;
    uint32_t intervaloPulso;

    s1 = (S1_GetValue() == 0);
    s2 = (S2_GetValue() == 0);
    s3 = CMP1_GetOutputStatus();
    s4 = CMP2_GetOutputStatus();

    eventoS1 = 0;
    eventoS2 = 0;

    encoderAtual = ENC_GetValue();
    instanteAtual = Tempo_Millis();

    /*
     * Detecta uma borda de subida do encoder.
     */
    if ((encoderAtual != 0) && (encoderAnterior == 0))
    {
        /*
         * Atualiza a posição conforme o sentido do motor.
         */
        if (DIR_GetValue() != 0)
        {
            posicaoNumerador += 1800L;
        }
        else
        {
            posicaoNumerador -= 1800L;
        }

        /*
         * Calcula a velocidade pelo intervalo entre pulsos.
         */
        if (primeiroPulso == 0)
        {
            intervaloPulso = instanteAtual - instantePulsoAnterior;

            if ((intervaloPulso > 0) &&
                (intervaloPulso <= TEMPO_SEM_PULSO_MS))
            {
                velocidadeAtual =
                    (uint16_t)((CONSTANTE_VELOCIDADE +
                    (intervaloPulso / 2UL)) / intervaloPulso);

                if (velocidadeAtual > 511)
                {
                    velocidadeAtual = 511;
                }
            }
            else
            {
                velocidadeAtual = 0;
            }
        }

        instantePulsoAnterior = instanteAtual;
        primeiroPulso = 0;
    }

    encoderAnterior = encoderAtual;

    /*
     * Se não houver pulsos recentes, considera velocidade zero.
     */
    if ((instanteAtual - instantePulsoAnterior) >
        TEMPO_SEM_PULSO_MS)
    {
        velocidadeAtual = 0;
        primeiroPulso = 1;
    }

    /*
     * Limita a posição ao percurso físico do elevador.
     */
    if (posicaoNumerador < 0)
    {
        posicaoNumerador = 0;
    }

    if (posicaoNumerador > (180L * ESCALA_POSICAO))
    {
        posicaoNumerador = 180L * ESCALA_POSICAO;
    }

    /*
     * Identifica o andar atual.
     */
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
    else
    {
        andarAtual = ELEVADOR_SEM_VALOR_8;
    }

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
    return velocidadeAtual;
}

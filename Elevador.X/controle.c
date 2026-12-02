#include "controle.h"
#include "elevador.h"
#include "motor.h"
#include "sensores.h"

/* Estados internos da máquina de controle */
typedef enum
{
    ESTADO_REPOUSO = 0,
    ESTADO_AGUARDANDO_ORIGEM,
    ESTADO_TRANSPORTANDO,
    ESTADO_AGUARDANDO_DESTINO,
    ESTADO_AGUARDANDO_INVERSAO
} Controle_Estado_t;

/* Estrutura de cada solicitação */
typedef struct
{
    uint8_t origem;
    uint8_t destino;
    uint8_t ativa;
} Solicitacao_t;

/* Fila de solicitações */
static Solicitacao_t fila[ELEVADOR_MAX_SOLICITACOES];
static uint8_t quantidadeSolicitacoes = 0;

/* Estado atual do controle */
static Controle_Estado_t estadoControle = ESTADO_REPOUSO;

/* Solicitação atualmente atendida */
static uint8_t indiceAtual = 0;

/* Destino de movimento atual */
static uint8_t andarAlvo = 0;

/* Sentido atual do movimento */
static uint8_t sentidoAtual = ELEVADOR_MOTOR_PARADO;

/* Inicializa o módulo de controle */
void Controle_Initialize(void)
{
    uint8_t i;

    for (i = 0; i < ELEVADOR_MAX_SOLICITACOES; i++)
    {
        fila[i].origem = ELEVADOR_SEM_VALOR_8;
        fila[i].destino = ELEVADOR_SEM_VALOR_8;
        fila[i].ativa = 0;
    }

    quantidadeSolicitacoes = 0;
    indiceAtual = 0;
    andarAlvo = 0;

    sentidoAtual = ELEVADOR_MOTOR_PARADO;
    estadoControle = ESTADO_REPOUSO;

    Motor_Parar();
}

/* Adiciona uma solicitação à fila */
Controle_Resultado_t Controle_AdicionarSolicitacao(
    uint8_t origem,
    uint8_t destino)
{
    uint8_t i;

    if ((origem >= ELEVADOR_QTD_ANDARES) ||
        (destino >= ELEVADOR_QTD_ANDARES))
    {
        return CONTROLE_ANDAR_INVALIDO;
    }

    if (origem == destino)
    {
        return CONTROLE_ANDARES_IGUAIS;
    }

    if (quantidadeSolicitacoes >= ELEVADOR_MAX_SOLICITACOES)
    {
        return CONTROLE_FILA_CHEIA;
    }

    for (i = 0; i < ELEVADOR_MAX_SOLICITACOES; i++)
    {
        if (fila[i].ativa == 0)
        {
            fila[i].origem = origem;
            fila[i].destino = destino;
            fila[i].ativa = 1;

            quantidadeSolicitacoes++;

            return CONTROLE_OK;
        }
    }

    return CONTROLE_FILA_CHEIA;
}

/* Executa a lógica de controle */
void Controle_Processar(void)
{
    /*
     * A máquina de estados será implementada nas próximas etapas,
     * após definirmos a base de tempo para as esperas de 2 s e 500 ms.
     */
}
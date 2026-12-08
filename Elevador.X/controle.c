
#include "controle.h"
#include "elevador.h"
#include "motor.h"
#include "sensores.h"
#include "tempo.h"

#define MOTOR_DUTY_INICIAL       410u
#define TEMPO_ESPERA_DESTINO    2000u
#define TEMPO_ESPERA_INVERSAO    500u

typedef enum
{
    SOLICITACAO_LIVRE = 0,
    SOLICITACAO_AGUARDANDO,
    SOLICITACAO_A_BORDO
} Solicitacao_Estado_t;

typedef enum
{
    ESTADO_REPOUSO = 0,
    ESTADO_MOVIMENTO,
    ESTADO_ESPERA_PARADA,
    ESTADO_ESPERA_INVERSAO
} Controle_Estado_t;

typedef struct
{
    uint8_t origem;
    uint8_t destino;
    Solicitacao_Estado_t estado;
} Solicitacao_t;

static Solicitacao_t fila[ELEVADOR_MAX_SOLICITACOES];

static uint8_t quantidadeSolicitacoes = 0;
static uint8_t andarAlvo = 0;
static uint8_t andarProcessado = ELEVADOR_SEM_VALOR_8;

static uint8_t indiceColetaInicial = ELEVADOR_SEM_VALOR_8;

static uint8_t sentidoAtual = ELEVADOR_MOTOR_PARADO;
static uint8_t sentidoPendente = ELEVADOR_MOTOR_PARADO;

static uint8_t inverterAposParada = 0;

static Controle_Estado_t estadoControle = ESTADO_REPOUSO;

static uint32_t instanteChegada = 0;
static uint32_t instanteInversao = 0;


/* Obtém o sentido de uma solicitação */
static uint8_t Controle_ObterSentidoSolicitacao(uint8_t indice)
{
    if (fila[indice].destino > fila[indice].origem)
        return ELEVADOR_MOTOR_SUBINDO;

    if (fila[indice].destino < fila[indice].origem)
        return ELEVADOR_MOTOR_DESCENDO;

    return ELEVADOR_MOTOR_PARADO;
}


/* Localiza uma solicitação aguardando */
static uint8_t Controle_LocalizarSolicitacaoAguardando(void)
{
    uint8_t i;

    for (i = 0; i < ELEVADOR_MAX_SOLICITACOES; i++)
    {
        if (fila[i].estado == SOLICITACAO_AGUARDANDO)
            return i;
    }

    return ELEVADOR_SEM_VALOR_8;
}


/*
 * Verifica se o andar atual é destino de algum
 * passageiro que já está a bordo.
 *
 * Esta verificação deve ocorrer ANTES do desembarque,
 * pois a solicitação será liberada da fila depois.
 */
static uint8_t Controle_ExisteDestinoA_Bordo(uint8_t andar)
{
    uint8_t i;

    for (i = 0; i < ELEVADOR_MAX_SOLICITACOES; i++)
    {
        if ((fila[i].estado == SOLICITACAO_A_BORDO) &&
            (fila[i].destino == andar))
        {
            return 1;
        }
    }

    return 0;
}


/* Inicia o movimento */
static void Controle_IniciarMovimento(uint8_t sentido)
{
    if (sentido == ELEVADOR_MOTOR_SUBINDO)
        Motor_SetDirecao(MOTOR_SUBIR);

    else if (sentido == ELEVADOR_MOTOR_DESCENDO)
        Motor_SetDirecao(MOTOR_DESCER);

    else
    {
        Motor_Parar();
        sentidoAtual = ELEVADOR_MOTOR_PARADO;
        return;
    }

    sentidoAtual = sentido;
    Motor_SetDuty(MOTOR_DUTY_INICIAL);
}


/* Programa a inversão com espera de 500 ms */
static void Controle_ProgramarInversao(uint8_t novoSentido)
{
    Motor_Parar();

    sentidoAtual = ELEVADOR_MOTOR_PARADO;
    sentidoPendente = novoSentido;

    instanteInversao = Tempo_Millis();

    estadoControle = ESTADO_ESPERA_INVERSAO;
}


/*
 * Calcula dinamicamente a próxima parada
 * considerando o sentido atual do elevador.
 */
static uint8_t Controle_ObterProximaParada(uint8_t andarReferencia)
{
    uint8_t i;
    uint8_t proximaParada = ELEVADOR_SEM_VALOR_8;
    uint8_t sentidoSolicitacao;

    for (i = 0; i < ELEVADOR_MAX_SOLICITACOES; i++)
    {
        if (fila[i].estado == SOLICITACAO_A_BORDO)
        {
            if (sentidoAtual == ELEVADOR_MOTOR_SUBINDO)
            {
                if ((fila[i].destino > andarReferencia) &&
                    ((proximaParada == ELEVADOR_SEM_VALOR_8) ||
                     (fila[i].destino < proximaParada)))
                {
                    proximaParada = fila[i].destino;
                }
            }
            else if (sentidoAtual == ELEVADOR_MOTOR_DESCENDO)
            {
                if ((fila[i].destino < andarReferencia) &&
                    ((proximaParada == ELEVADOR_SEM_VALOR_8) ||
                     (fila[i].destino > proximaParada)))
                {
                    proximaParada = fila[i].destino;
                }
            }
        }
        else if (fila[i].estado == SOLICITACAO_AGUARDANDO)
        {
            sentidoSolicitacao =
                Controle_ObterSentidoSolicitacao(i);

            if (sentidoSolicitacao == sentidoAtual)
            {
                if (sentidoAtual == ELEVADOR_MOTOR_SUBINDO)
                {
                    if ((fila[i].origem > andarReferencia) &&
                        ((proximaParada == ELEVADOR_SEM_VALOR_8) ||
                         (fila[i].origem < proximaParada)))
                    {
                        proximaParada = fila[i].origem;
                    }
                }
                else if (sentidoAtual == ELEVADOR_MOTOR_DESCENDO)
                {
                    if ((fila[i].origem < andarReferencia) &&
                        ((proximaParada == ELEVADOR_SEM_VALOR_8) ||
                         (fila[i].origem > proximaParada)))
                    {
                        proximaParada = fila[i].origem;
                    }
                }
            }
        }
    }

    if (proximaParada == ELEVADOR_SEM_VALOR_8)
    {
        if (sentidoAtual == ELEVADOR_MOTOR_SUBINDO)
            proximaParada = ELEVADOR_QTD_ANDARES - 1u;

        else if (sentidoAtual == ELEVADOR_MOTOR_DESCENDO)
            proximaParada = 0u;
    }

    return proximaParada;
}


/* Processa embarques e desembarques no andar */
static void Controle_ProcessarAndar(uint8_t andar)
{
    uint8_t i;
    uint8_t sentidoSolicitacao;

    /* Primeiro: desembarque */
    for (i = 0; i < ELEVADOR_MAX_SOLICITACOES; i++)
    {
        if ((fila[i].estado == SOLICITACAO_A_BORDO) &&
            (fila[i].destino == andar))
        {
            fila[i].estado = SOLICITACAO_LIVRE;

            fila[i].origem = ELEVADOR_SEM_VALOR_8;
            fila[i].destino = ELEVADOR_SEM_VALOR_8;

            if (quantidadeSolicitacoes > 0)
                quantidadeSolicitacoes--;
        }
    }

    /* Coleta da solicitação inicial */
    if (indiceColetaInicial < ELEVADOR_MAX_SOLICITACOES)
    {
        i = indiceColetaInicial;

        if ((fila[i].estado == SOLICITACAO_AGUARDANDO) &&
            (fila[i].origem == andar))
        {
            sentidoSolicitacao =
                Controle_ObterSentidoSolicitacao(i);

            fila[i].estado = SOLICITACAO_A_BORDO;

            if (sentidoSolicitacao != sentidoAtual)
            {
                inverterAposParada = 1;
                sentidoPendente = sentidoSolicitacao;
            }

            indiceColetaInicial = ELEVADOR_SEM_VALOR_8;
        }
    }

    /* Embarque de outras solicitações compatíveis */
    if (inverterAposParada == 0)
    {
        for (i = 0; i < ELEVADOR_MAX_SOLICITACOES; i++)
        {
            if ((fila[i].estado == SOLICITACAO_AGUARDANDO) &&
                (fila[i].origem == andar) &&
                (Controle_ObterSentidoSolicitacao(i) == sentidoAtual))
            {
                fila[i].estado = SOLICITACAO_A_BORDO;
            }
        }
    }
}


/* Planeja a continuidade do percurso */
static void Controle_PlanejarContinuidade(uint8_t andar)
{
    uint8_t novoSentido;

    /* Todas as solicitações foram atendidas */
    if (quantidadeSolicitacoes == 0)
    {
        indiceColetaInicial = ELEVADOR_SEM_VALOR_8;

        if (andar == 0u)
        {
            Motor_Parar();

            sentidoAtual = ELEVADOR_MOTOR_PARADO;
            estadoControle = ESTADO_REPOUSO;

            return;
        }

        if (sentidoAtual == ELEVADOR_MOTOR_DESCENDO)
        {
            Controle_IniciarMovimento(ELEVADOR_MOTOR_DESCENDO);
            estadoControle = ESTADO_MOVIMENTO;
        }
        else
        {
            Controle_ProgramarInversao(ELEVADOR_MOTOR_DESCENDO);
        }

        return;
    }

    andarAlvo = Controle_ObterProximaParada(andar);

    /* Chegou ao limite superior */
    if ((sentidoAtual == ELEVADOR_MOTOR_SUBINDO) &&
        (andar == (ELEVADOR_QTD_ANDARES - 1u)))
    {
        novoSentido = ELEVADOR_MOTOR_DESCENDO;
        Controle_ProgramarInversao(novoSentido);
        return;
    }

    /* Chegou ao limite inferior */
    if ((sentidoAtual == ELEVADOR_MOTOR_DESCENDO) &&
        (andar == 0u))
    {
        novoSentido = ELEVADOR_MOTOR_SUBINDO;
        Controle_ProgramarInversao(novoSentido);
        return;
    }

    Controle_IniciarMovimento(sentidoAtual);
    estadoControle = ESTADO_MOVIMENTO;
}


/* Inicia o atendimento da primeira solicitação */
static void Controle_IniciarAtendimento(void)
{
    uint8_t indice;
    uint8_t andarAtual;
    uint16_t posicaoAtual;
    uint16_t posicaoOrigem;

    indice = Controle_LocalizarSolicitacaoAguardando();

    if (indice == ELEVADOR_SEM_VALOR_8)
        return;

    andarAtual = Sensores_ObterAndar();

    posicaoAtual = Sensores_ObterPosicao();
    posicaoOrigem = (uint16_t)(fila[indice].origem * 60u);

    indiceColetaInicial = indice;
    inverterAposParada = 0;

    if (posicaoOrigem > posicaoAtual)
        Controle_IniciarMovimento(ELEVADOR_MOTOR_SUBINDO);

    else if (posicaoOrigem < posicaoAtual)
        Controle_IniciarMovimento(ELEVADOR_MOTOR_DESCENDO);

    else
        Controle_IniciarMovimento(
            Controle_ObterSentidoSolicitacao(indice));

    if ((andarAtual < ELEVADOR_QTD_ANDARES) &&
        (andarAtual == fila[indice].origem))
    {
        andarProcessado = ELEVADOR_SEM_VALOR_8;
    }
    else
    {
        andarProcessado = andarAtual;
    }

    estadoControle = ESTADO_MOVIMENTO;
}


/* Inicialização */
void Controle_Initialize(void)
{
    uint8_t i;

    for (i = 0; i < ELEVADOR_MAX_SOLICITACOES; i++)
    {
        fila[i].origem = ELEVADOR_SEM_VALOR_8;
        fila[i].destino = ELEVADOR_SEM_VALOR_8;
        fila[i].estado = SOLICITACAO_LIVRE;
    }

    quantidadeSolicitacoes = 0;

    andarAlvo = 0;
    andarProcessado = ELEVADOR_SEM_VALOR_8;

    indiceColetaInicial = ELEVADOR_SEM_VALOR_8;

    sentidoAtual = ELEVADOR_MOTOR_PARADO;
    sentidoPendente = ELEVADOR_MOTOR_PARADO;

    inverterAposParada = 0;

    instanteChegada = 0;
    instanteInversao = 0;

    estadoControle = ESTADO_REPOUSO;

    Motor_Parar();
}


/* Adiciona uma solicitação */
Controle_Resultado_t Controle_AdicionarSolicitacao(
    uint8_t origem,
    uint8_t destino)
{
    uint8_t i;

    if ((origem >= ELEVADOR_QTD_ANDARES) ||
        (destino >= ELEVADOR_QTD_ANDARES))
        return CONTROLE_ANDAR_INVALIDO;

    if (origem == destino)
        return CONTROLE_ANDARES_IGUAIS;

    if (quantidadeSolicitacoes >= ELEVADOR_MAX_SOLICITACOES)
        return CONTROLE_FILA_CHEIA;

    for (i = 0; i < ELEVADOR_MAX_SOLICITACOES; i++)
    {
        if (fila[i].estado == SOLICITACAO_LIVRE)
        {
            fila[i].origem = origem;
            fila[i].destino = destino;
            fila[i].estado = SOLICITACAO_AGUARDANDO;

            quantidadeSolicitacoes++;

            return CONTROLE_OK;
        }
    }

    return CONTROLE_FILA_CHEIA;
}


/* Processamento principal */
void Controle_Processar(void)
{
    uint8_t andarAtual;
    uint8_t chegouAoDestino;

    andarAtual = Sensores_ObterAndar();

    switch (estadoControle)
    {
        case ESTADO_REPOUSO:

            if (quantidadeSolicitacoes > 0)
                Controle_IniciarAtendimento();

            break;


        case ESTADO_MOVIMENTO:

            /* Atualização dinâmica da próxima parada */
            if (quantidadeSolicitacoes > 0)
            {
                if (andarAtual < ELEVADOR_QTD_ANDARES)
                {
                    andarAlvo =
                        Controle_ObterProximaParada(andarAtual);
                }
                else if (andarProcessado < ELEVADOR_QTD_ANDARES)
                {
                    andarAlvo =
                        Controle_ObterProximaParada(andarProcessado);
                }
            }

            if ((andarAtual < ELEVADOR_QTD_ANDARES) &&
                (andarAtual != andarProcessado))
            {
                andarProcessado = andarAtual;

                /*
                 * Verifica o destino ANTES de processar
                 * o desembarque e liberar a solicitação.
                 */
                chegouAoDestino =
                    Controle_ExisteDestinoA_Bordo(andarAtual);

                Controle_ProcessarAndar(andarAtual);

                if (chegouAoDestino)
                {
                    /* Parada de 2 segundos no destino */
                    Motor_Parar();

                    andarAlvo = andarAtual;
                    instanteChegada = Tempo_Millis();

                    estadoControle = ESTADO_ESPERA_PARADA;
                }
                else if (inverterAposParada)
                {
                    /* Parada somente para inverter */
                    Controle_ProgramarInversao(sentidoPendente);
                }
                else
                {
                    Controle_PlanejarContinuidade(andarAtual);
                }
            }

            break;


        case ESTADO_ESPERA_PARADA:

            /*
             * Durante os 2 segundos, o elevador permanece
             * parado. Não processamos o mesmo andar em loop.
             */
            if (Tempo_Decorrido(instanteChegada) >=
                TEMPO_ESPERA_DESTINO)
            {
                /*
                 * Processa novamente o andar uma única vez
                 * para aceitar novas solicitações de embarque
                 * recebidas durante a espera.
                 */
                Controle_ProcessarAndar(andarAlvo);

                if (inverterAposParada)
                {
                    /*
                     * Os 2 segundos já foram cumpridos.
                     * Não acrescenta outra espera de 500 ms.
                     */
                    inverterAposParada = 0;

                    Controle_IniciarMovimento(sentidoPendente);

                    andarProcessado = ELEVADOR_SEM_VALOR_8;
                    estadoControle = ESTADO_MOVIMENTO;
                }
                else
                {
                    Controle_PlanejarContinuidade(andarAlvo);
                }
            }

            break;


        case ESTADO_ESPERA_INVERSAO:

            if (Tempo_Decorrido(instanteInversao) >=
                TEMPO_ESPERA_INVERSAO)
            {
                Controle_IniciarMovimento(sentidoPendente);

                andarProcessado = ELEVADOR_SEM_VALOR_8;
                estadoControle = ESTADO_MOVIMENTO;
            }

            break;


        default:

            Motor_Parar();

            sentidoAtual = ELEVADOR_MOTOR_PARADO;
            estadoControle = ESTADO_REPOUSO;

            break;
    }
}
        
void Controle_ObterEstado(EstadoElevador_t *estado)
{
    uint8_t i, mascara = 0;

    estado->origem = ELEVADOR_SEM_VALOR_8;
    estado->destino = andarAlvo;
    estado->estado_motor = sentidoAtual;

    for (i = 0; i < ELEVADOR_MAX_SOLICITACOES; i++)
    {
        if (fila[i].estado == SOLICITACAO_A_BORDO)
        {
            estado->origem = fila[i].origem;    
            mascara |= (uint8_t)(1u << fila[i].origem);
            mascara |= (uint8_t)(1u << fila[i].destino);
        }
        else if (fila[i].estado == SOLICITACAO_AGUARDANDO)
            mascara |= (uint8_t)(1u << fila[i].destino);
    }
    estado->andares_pendentes = mascara;
}

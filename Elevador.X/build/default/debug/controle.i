# 1 "controle.c"
# 1 "<built-in>" 1
# 1 "<built-in>" 3
# 295 "<built-in>" 3
# 1 "<command line>" 1
# 1 "<built-in>" 2
# 1 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include/language_support.h" 1 3
# 2 "<built-in>" 2
# 1 "controle.c" 2

# 1 "./controle.h" 1



# 1 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/stdint.h" 1 3



# 1 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/musl_xc8.h" 1 3
# 5 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/stdint.h" 2 3
# 26 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/stdint.h" 3
# 1 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/bits/alltypes.h" 1 3
# 133 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/bits/alltypes.h" 3
typedef unsigned short uintptr_t;
# 148 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/bits/alltypes.h" 3
typedef short intptr_t;
# 164 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/bits/alltypes.h" 3
typedef signed char int8_t;




typedef short int16_t;




typedef __int24 int24_t;




typedef long int32_t;





typedef long long int64_t;
# 194 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/bits/alltypes.h" 3
typedef long long intmax_t;





typedef unsigned char uint8_t;




typedef unsigned short uint16_t;




typedef __uint24 uint24_t;




typedef unsigned long uint32_t;





typedef unsigned long long uint64_t;
# 235 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/bits/alltypes.h" 3
typedef unsigned long long uintmax_t;
# 27 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/stdint.h" 2 3

typedef int8_t int_fast8_t;

typedef int64_t int_fast64_t;


typedef int8_t int_least8_t;
typedef int16_t int_least16_t;

typedef int24_t int_least24_t;
typedef int24_t int_fast24_t;

typedef int32_t int_least32_t;

typedef int64_t int_least64_t;


typedef uint8_t uint_fast8_t;

typedef uint64_t uint_fast64_t;


typedef uint8_t uint_least8_t;
typedef uint16_t uint_least16_t;

typedef uint24_t uint_least24_t;
typedef uint24_t uint_fast24_t;

typedef uint32_t uint_least32_t;

typedef uint64_t uint_least64_t;
# 148 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/stdint.h" 3
# 1 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/bits/stdint.h" 1 3
typedef int16_t int_fast16_t;
typedef int32_t int_fast32_t;
typedef uint16_t uint_fast16_t;
typedef uint32_t uint_fast32_t;
# 149 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/stdint.h" 2 3
# 5 "./controle.h" 2
# 1 "./elevador.h" 1
# 20 "./elevador.h"
typedef struct
{
    uint8_t origem;
    uint8_t destino;
    uint8_t andar_atual;
    uint8_t estado_motor;
    uint8_t andares_pendentes;

    uint16_t posicao_mm;
    uint16_t velocidade;
    uint16_t temperatura;

} EstadoElevador_t;
# 6 "./controle.h" 2


typedef enum
{
    CONTROLE_OK = 0,
    CONTROLE_FILA_CHEIA,
    CONTROLE_ANDAR_INVALIDO,
    CONTROLE_ANDARES_IGUAIS
} Controle_Resultado_t;


void Controle_Initialize(void);


void Controle_Processar(void);


Controle_Resultado_t Controle_AdicionarSolicitacao(
    uint8_t origem,
    uint8_t destino
);


void Controle_ObterEstado(EstadoElevador_t *estado);
# 3 "controle.c" 2

# 1 "./motor.h" 1
# 12 "./motor.h"
void Motor_SetDirecao(uint8_t sentido);
void Motor_SetDuty(uint16_t duty);
void Motor_Parar(void);
# 5 "controle.c" 2
# 1 "./sensores.h" 1






void Sensores_Initialize(void);


void Sensores_Processar(void);


uint8_t Sensores_ObterAndar(void);


uint16_t Sensores_ObterPosicao(void);


uint16_t Sensores_ObterVelocidade(void);
# 6 "controle.c" 2
# 1 "./tempo.h" 1






void Tempo_Initialize(void);
uint32_t Tempo_Millis(void);
uint32_t Tempo_Decorrido(uint32_t instanteInicial);
# 7 "controle.c" 2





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

static Solicitacao_t fila[5u];

static uint8_t quantidadeSolicitacoes = 0;
static uint8_t andarAlvo = 0;
static uint8_t andarProcessado = 255u;

static uint8_t indiceColetaInicial = 255u;

static uint8_t sentidoAtual = 0u;
static uint8_t sentidoPendente = 0u;

static uint8_t inverterAposParada = 0;

static Controle_Estado_t estadoControle = ESTADO_REPOUSO;

static uint32_t instanteChegada = 0;
static uint32_t instanteInversao = 0;



static uint8_t Controle_ObterSentidoSolicitacao(uint8_t indice)
{
    if (fila[indice].destino > fila[indice].origem)
        return 1u;

    if (fila[indice].destino < fila[indice].origem)
        return 2u;

    return 0u;
}



static uint8_t Controle_LocalizarSolicitacaoAguardando(void)
{
    uint8_t i;

    for (i = 0; i < 5u; i++)
    {
        if (fila[i].estado == SOLICITACAO_AGUARDANDO)
            return i;
    }

    return 255u;
}
# 88 "controle.c"
static uint8_t Controle_ExisteDestinoA_Bordo(uint8_t andar)
{
    uint8_t i;

    for (i = 0; i < 5u; i++)
    {
        if ((fila[i].estado == SOLICITACAO_A_BORDO) &&
            (fila[i].destino == andar))
        {
            return 1;
        }
    }

    return 0;
}



static void Controle_IniciarMovimento(uint8_t sentido)
{
    if (sentido == 1u)
        Motor_SetDirecao(1u);

    else if (sentido == 2u)
        Motor_SetDirecao(0u);

    else
    {
        Motor_Parar();
        sentidoAtual = 0u;
        return;
    }

    sentidoAtual = sentido;
    Motor_SetDuty(410u);
}



static void Controle_ProgramarInversao(uint8_t novoSentido)
{
    Motor_Parar();

    sentidoAtual = 0u;
    sentidoPendente = novoSentido;

    instanteInversao = Tempo_Millis();

    estadoControle = ESTADO_ESPERA_INVERSAO;
}






static uint8_t Controle_ObterProximaParada(uint8_t andarReferencia)
{
    uint8_t i;
    uint8_t proximaParada = 255u;
    uint8_t sentidoSolicitacao;

    for (i = 0; i < 5u; i++)
    {
        if (fila[i].estado == SOLICITACAO_A_BORDO)
        {
            if (sentidoAtual == 1u)
            {
                if ((fila[i].destino > andarReferencia) &&
                    ((proximaParada == 255u) ||
                     (fila[i].destino < proximaParada)))
                {
                    proximaParada = fila[i].destino;
                }
            }
            else if (sentidoAtual == 2u)
            {
                if ((fila[i].destino < andarReferencia) &&
                    ((proximaParada == 255u) ||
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
                if (sentidoAtual == 1u)
                {
                    if ((fila[i].origem > andarReferencia) &&
                        ((proximaParada == 255u) ||
                         (fila[i].origem < proximaParada)))
                    {
                        proximaParada = fila[i].origem;
                    }
                }
                else if (sentidoAtual == 2u)
                {
                    if ((fila[i].origem < andarReferencia) &&
                        ((proximaParada == 255u) ||
                         (fila[i].origem > proximaParada)))
                    {
                        proximaParada = fila[i].origem;
                    }
                }
            }
        }
    }

    if (proximaParada == 255u)
    {
        if (sentidoAtual == 1u)
            proximaParada = 4u - 1u;

        else if (sentidoAtual == 2u)
            proximaParada = 0u;
    }

    return proximaParada;
}



static void Controle_ProcessarAndar(uint8_t andar)
{
    uint8_t i;
    uint8_t sentidoSolicitacao;


    for (i = 0; i < 5u; i++)
    {
        if ((fila[i].estado == SOLICITACAO_A_BORDO) &&
            (fila[i].destino == andar))
        {
            fila[i].estado = SOLICITACAO_LIVRE;

            fila[i].origem = 255u;
            fila[i].destino = 255u;

            if (quantidadeSolicitacoes > 0)
                quantidadeSolicitacoes--;
        }
    }


    if (indiceColetaInicial < 5u)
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

            indiceColetaInicial = 255u;
        }
    }


    if (inverterAposParada == 0)
    {
        for (i = 0; i < 5u; i++)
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



static void Controle_PlanejarContinuidade(uint8_t andar)
{
    uint8_t novoSentido;


    if (quantidadeSolicitacoes == 0)
    {
        indiceColetaInicial = 255u;

        if (andar == 0u)
        {
            Motor_Parar();

            sentidoAtual = 0u;
            estadoControle = ESTADO_REPOUSO;

            return;
        }

        if (sentidoAtual == 2u)
        {
            Controle_IniciarMovimento(2u);
            estadoControle = ESTADO_MOVIMENTO;
        }
        else
        {
            Controle_ProgramarInversao(2u);
        }

        return;
    }

    andarAlvo = Controle_ObterProximaParada(andar);


    if ((sentidoAtual == 1u) &&
        (andar == (4u - 1u)))
    {
        novoSentido = 2u;
        Controle_ProgramarInversao(novoSentido);
        return;
    }


    if ((sentidoAtual == 2u) &&
        (andar == 0u))
    {
        novoSentido = 1u;
        Controle_ProgramarInversao(novoSentido);
        return;
    }

    Controle_IniciarMovimento(sentidoAtual);
    estadoControle = ESTADO_MOVIMENTO;
}



static void Controle_IniciarAtendimento(void)
{
    uint8_t indice;
    uint8_t andarAtual;
    uint16_t posicaoAtual;
    uint16_t posicaoOrigem;

    indice = Controle_LocalizarSolicitacaoAguardando();

    if (indice == 255u)
        return;

    andarAtual = Sensores_ObterAndar();

    posicaoAtual = Sensores_ObterPosicao();
    posicaoOrigem = (uint16_t)(fila[indice].origem * 60u);

    indiceColetaInicial = indice;
    inverterAposParada = 0;

    if (posicaoOrigem > posicaoAtual)
        Controle_IniciarMovimento(1u);

    else if (posicaoOrigem < posicaoAtual)
        Controle_IniciarMovimento(2u);

    else
        Controle_IniciarMovimento(
            Controle_ObterSentidoSolicitacao(indice));

    if ((andarAtual < 4u) &&
        (andarAtual == fila[indice].origem))
    {
        andarProcessado = 255u;
    }
    else
    {
        andarProcessado = andarAtual;
    }

    estadoControle = ESTADO_MOVIMENTO;
}



void Controle_Initialize(void)
{
    uint8_t i;

    for (i = 0; i < 5u; i++)
    {
        fila[i].origem = 255u;
        fila[i].destino = 255u;
        fila[i].estado = SOLICITACAO_LIVRE;
    }

    quantidadeSolicitacoes = 0;

    andarAlvo = 0;
    andarProcessado = 255u;

    indiceColetaInicial = 255u;

    sentidoAtual = 0u;
    sentidoPendente = 0u;

    inverterAposParada = 0;

    instanteChegada = 0;
    instanteInversao = 0;

    estadoControle = ESTADO_REPOUSO;

    Motor_Parar();
}



Controle_Resultado_t Controle_AdicionarSolicitacao(
    uint8_t origem,
    uint8_t destino)
{
    uint8_t i;

    if ((origem >= 4u) ||
        (destino >= 4u))
        return CONTROLE_ANDAR_INVALIDO;

    if (origem == destino)
        return CONTROLE_ANDARES_IGUAIS;

    if (quantidadeSolicitacoes >= 5u)
        return CONTROLE_FILA_CHEIA;

    for (i = 0; i < 5u; i++)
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


            if (quantidadeSolicitacoes > 0)
            {
                if (andarAtual < 4u)
                {
                    andarAlvo =
                        Controle_ObterProximaParada(andarAtual);
                }
                else if (andarProcessado < 4u)
                {
                    andarAlvo =
                        Controle_ObterProximaParada(andarProcessado);
                }
            }

            if ((andarAtual < 4u) &&
                (andarAtual != andarProcessado))
            {
                andarProcessado = andarAtual;





                chegouAoDestino =
                    Controle_ExisteDestinoA_Bordo(andarAtual);

                Controle_ProcessarAndar(andarAtual);

                if (chegouAoDestino)
                {

                    Motor_Parar();

                    andarAlvo = andarAtual;
                    instanteChegada = Tempo_Millis();

                    estadoControle = ESTADO_ESPERA_PARADA;
                }
                else if (inverterAposParada)
                {

                    Controle_ProgramarInversao(sentidoPendente);
                }
                else
                {
                    Controle_PlanejarContinuidade(andarAtual);
                }
            }

            break;


        case ESTADO_ESPERA_PARADA:





            if (Tempo_Decorrido(instanteChegada) >=
                2000u)
            {





                Controle_ProcessarAndar(andarAlvo);

                if (inverterAposParada)
                {




                    inverterAposParada = 0;

                    Controle_IniciarMovimento(sentidoPendente);

                    andarProcessado = 255u;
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
                500u)
            {
                Controle_IniciarMovimento(sentidoPendente);

                andarProcessado = 255u;
                estadoControle = ESTADO_MOVIMENTO;
            }

            break;


        default:

            Motor_Parar();

            sentidoAtual = 0u;
            estadoControle = ESTADO_REPOUSO;

            break;
    }
}

void Controle_ObterEstado(EstadoElevador_t *estado)
{
    uint8_t i, mascara = 0;

    estado->origem = 255u;
    estado->destino = andarAlvo;
    estado->estado_motor = sentidoAtual;

    for (i = 0; i < 5u; i++)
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

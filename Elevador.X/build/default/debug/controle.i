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
# 2 "controle.c" 2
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
# 3 "controle.c" 2
# 1 "./motor.h" 1
# 12 "./motor.h"
void Motor_SetDirecao(uint8_t sentido);
void Motor_SetDuty(uint16_t duty);
void Motor_Parar(void);
# 4 "controle.c" 2
# 1 "./sensores.h" 1






void Sensores_Initialize(void);


void Sensores_Processar(void);


uint8_t Sensores_ObterAndar(void);


uint16_t Sensores_ObterPosicao(void);


uint16_t Sensores_ObterVelocidade(void);
# 5 "controle.c" 2


typedef enum
{
    ESTADO_REPOUSO = 0,
    ESTADO_AGUARDANDO_ORIGEM,
    ESTADO_TRANSPORTANDO,
    ESTADO_AGUARDANDO_DESTINO,
    ESTADO_AGUARDANDO_INVERSAO
} Controle_Estado_t;


typedef struct
{
    uint8_t origem;
    uint8_t destino;
    uint8_t ativa;
} Solicitacao_t;


static Solicitacao_t fila[5u];
static uint8_t quantidadeSolicitacoes = 0;


static Controle_Estado_t estadoControle = ESTADO_REPOUSO;


static uint8_t indiceAtual = 0;


static uint8_t andarAlvo = 0;


static uint8_t sentidoAtual = 0u;


void Controle_Initialize(void)
{
    uint8_t i;

    for (i = 0; i < 5u; i++)
    {
        fila[i].origem = 255u;
        fila[i].destino = 255u;
        fila[i].ativa = 0;
    }

    quantidadeSolicitacoes = 0;
    indiceAtual = 0;
    andarAlvo = 0;

    sentidoAtual = 0u;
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
    {
        return CONTROLE_ANDAR_INVALIDO;
    }

    if (origem == destino)
    {
        return CONTROLE_ANDARES_IGUAIS;
    }

    if (quantidadeSolicitacoes >= 5u)
    {
        return CONTROLE_FILA_CHEIA;
    }

    for (i = 0; i < 5u; i++)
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


void Controle_Processar(void)
{




}

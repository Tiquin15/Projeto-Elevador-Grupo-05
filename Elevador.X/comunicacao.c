/**
 * @file comunicacao.c
 * @brief Implementação otimizada da comunicação serial (EUSART / Bluetooth HC-06) do elevador.
 */

#include "comunicacao.h"
#include "mcc_generated_files/mcc.h"
#include "elevador.h"

/* Quadro ASCII de 22 bytes, sem terminador NUL. */
#define TAM_QUADRO_TX 22u
static uint8_t quadro_tx[TAM_QUADRO_TX];
static uint8_t indice_tx = TAM_QUADRO_TX;

#define TAM_FILA_SOLICITACOES 8

typedef enum {
    RX_ESPERANDO_CIFRAO = 0,
    RX_LENDO_ORIGEM,
    RX_LENDO_DESTINO,
    RX_ESPERANDO_CR
} EstadoRX_t;

typedef struct {
    uint8_t origem;
    uint8_t destino;
} Solicitacao_t;

static EstadoRX_t estado_rx = RX_ESPERANDO_CIFRAO;
static uint8_t origem_temp = 0;
static uint8_t destino_temp = 0;

static Solicitacao_t fila_solicitacoes[ELEVADOR_MAX_SOLICITACOES];
static volatile uint8_t fila_head = 0;
static volatile uint8_t fila_tail = 0;
static volatile uint8_t fila_count = 0;

/**
 * Enfileira uma nova solicitação válida de origem e destino na fila circular FIFO.
 * @param origem Andar de origem (0 a 3).
 * @param destino Andar de destino (0 a 3).
 */
static void EnfileirarSolicitacao(uint8_t origem, uint8_t destino) {
    if (fila_count < ELEVADOR_MAX_SOLICITACOES) {
        fila_solicitacoes[fila_head].origem = origem;
        fila_solicitacoes[fila_head].destino = destino;
        fila_head = (uint8_t)((fila_head + 1) % ELEVADOR_MAX_SOLICITACOES);
        fila_count++;
    }
}

/**
 * Processa um byte individual recebido pela UART através da máquina de estados "$OD\r".
 * @param byte Caractere ASCII recebido pela interface serial.
 */
static void COM_ProcessarByteRX(uint8_t byte) {
    if (byte == '$') {
        estado_rx = RX_LENDO_ORIGEM;
        return;
    }

    switch (estado_rx) {
        case RX_ESPERANDO_CIFRAO:
            break;

        case RX_LENDO_ORIGEM:
            if (byte >= '0' && byte <= '3') {
                origem_temp = (uint8_t)(byte - '0');
                estado_rx = RX_LENDO_DESTINO;
            } else {
                estado_rx = RX_ESPERANDO_CIFRAO;
            }
            break;

        case RX_LENDO_DESTINO:
            if (byte >= '0' && byte <= '3') {
                destino_temp = (uint8_t)(byte - '0');
                estado_rx = RX_ESPERANDO_CR;
            } else {
                estado_rx = RX_ESPERANDO_CIFRAO;
            }
            break;

        case RX_ESPERANDO_CR:
            if (byte == '\r') {
                EnfileirarSolicitacao(origem_temp, destino_temp);
            }
            estado_rx = RX_ESPERANDO_CIFRAO;
            break;

        default:
            estado_rx = RX_ESPERANDO_CIFRAO;
            break;
    }
}

void COM_Inicializar(void) {
    estado_rx = RX_ESPERANDO_CIFRAO;
    fila_head = 0;
    fila_tail = 0;
    fila_count = 0;
}

void COM_AtualizarRX(void) {
    while (EUSART_is_rx_ready()) {
        uint8_t byte = EUSART_Read();
        COM_ProcessarByteRX(byte);
    }
}

bool COM_TemNovaSolicitacao(uint8_t *origem, uint8_t *destino) {
    if (fila_count == 0) {
        return false;
    }

    *origem = fila_solicitacoes[fila_tail].origem;
    *destino = fila_solicitacoes[fila_tail].destino;
    fila_tail = (uint8_t)((fila_tail + 1) % TAM_FILA_SOLICITACOES);
    fila_count--;

    return true;
}

void COM_MontarTelemetria(const EstadoElevador_t *dados) {
    uint16_t pos, vel, temp;
    
    if (indice_tx < TAM_QUADRO_TX) return; // Se estiver mandando, não cria um quadro novo
    if (dados->andar_atual > 3u || dados->destino > 3u ||
        dados->estado_motor > 2u) return; // Se os dados estiverem inv?lidos, não cria um quadro novo
    
    pos = dados->posicao_mm;
    vel = dados->velocidade;
    temp = dados->temperatura;
    
    if (pos > 180u) pos = 180u;
    if (vel > 511u) vel = 511u;
    if (temp > 999u) temp = 999u;

    // Monta "$A,D,M,HHH,VV.V,TTT.T\r"
    quadro_tx[0] = '$';
    quadro_tx[1] = '0' + dados->andar_atual;
    quadro_tx[2] = ',';
    quadro_tx[3] = '0' + dados->destino;
    quadro_tx[4] = ',';
    quadro_tx[5] = '0' + dados->estado_motor;
    quadro_tx[6] = ',';
    quadro_tx[7] = '0' + pos / 100u;
    quadro_tx[8] = '0' + (pos / 10u) % 10u;
    quadro_tx[9] = '0' + pos % 10u;
    quadro_tx[10] = ',';
    quadro_tx[11] = '0' + vel / 100u;
    quadro_tx[12] = '0' + (vel / 10u) % 10u;
    quadro_tx[13] = '.';
    quadro_tx[14] = '0' + vel % 10u;
    quadro_tx[15] = ',';
    quadro_tx[16] = '0' + temp / 1000u;
    quadro_tx[17] = '0' + (temp / 100u) % 10u;
    quadro_tx[18] = '0' + (temp / 10u) % 10u;
    quadro_tx[19] = '.';
    quadro_tx[20] = '0' + temp % 10u;
    quadro_tx[21] = '\r';
    indice_tx = 0;
}

void COM_ProcessarTX(void)
{
    if (indice_tx < TAM_QUADRO_TX &&
        EUSART_is_tx_ready())
    {
        EUSART_Write(quadro_tx[indice_tx++]);
    }
}
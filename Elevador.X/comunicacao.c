/**
 * @file comunicacao.c
 * @brief Implementação otimizada da comunicação serial (EUSART / Bluetooth HC-06) do elevador.
 */

#include "comunicacao.h"
#include "mcc_generated_files/mcc.h"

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

static Solicitacao_t fila_solicitacoes[TAM_FILA_SOLICITACOES];
static volatile uint8_t fila_head = 0;
static volatile uint8_t fila_tail = 0;
static volatile uint8_t fila_count = 0;

/**
 * Enfileira uma nova solicitação válida de origem e destino na fila circular FIFO.
 * @param origem Andar de origem (0 a 3).
 * @param destino Andar de destino (0 a 3).
 */
static void EnfileirarSolicitacao(uint8_t origem, uint8_t destino) {
    if (fila_count < TAM_FILA_SOLICITACOES) {
        fila_solicitacoes[fila_head].origem = origem;
        fila_solicitacoes[fila_head].destino = destino;
        fila_head = (uint8_t)((fila_head + 1) % TAM_FILA_SOLICITACOES);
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

/**
 * Envia um único caractere pela EUSART aguardando disponibilidade do buffer de transmissão.
 * @param c Caractere ASCII a ser transmitido.
 */
static void EnviarChar(uint8_t c) {
    while (!EUSART_is_tx_ready()) {
        ;
    }
    EUSART_Write(c);
}

/**
 * Converte e envia um inteiro sem sinal de 3 dígitos (000 a 999) em ASCII.
 * @param val Valor inteiro a ser transmitido.
 */
static void Enviar3Digitos(uint16_t val) {
    if (val > 999) {
        val = 999;
    }
    EnviarChar((uint8_t)('0' + (val / 100)));
    EnviarChar((uint8_t)('0' + ((val / 10) % 10)));
    EnviarChar((uint8_t)('0' + (val % 10)));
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

void COM_EnviarTelemetria(const Telemetria_t *dados) {
    uint16_t vel_x10 = (dados->velocidade_mms >= 0.0f) ? (uint16_t)(dados->velocidade_mms * 10.0f + 0.5f) : 0;
    uint16_t temp_x10 = (dados->temperatura_c >= 0.0f) ? (uint16_t)(dados->temperatura_c * 10.0f + 0.5f) : 0;

    if (vel_x10 > 999) vel_x10 = 999;
    if (temp_x10 > 9999) temp_x10 = 9999;

    // Monta e transmite "$A,D,M,HHH,VV.V,TTT.T\r" byte a byte
    EnviarChar('$');
    EnviarChar((uint8_t)('0' + (dados->andar_atual % 10)));
    EnviarChar(',');
    EnviarChar((uint8_t)('0' + (dados->andar_destino % 10)));
    EnviarChar(',');
    EnviarChar((uint8_t)('0' + (dados->estado_motor % 10)));
    EnviarChar(',');

    // HHH (000..180)
    Enviar3Digitos(dados->posicao_mm);
    EnviarChar(',');

    // VV.V (00.0..51.1)
    EnviarChar((uint8_t)('0' + (vel_x10 / 100)));
    EnviarChar((uint8_t)('0' + ((vel_x10 / 10) % 10)));
    EnviarChar('.');
    EnviarChar((uint8_t)('0' + (vel_x10 % 10)));
    EnviarChar(',');

    // TTT.T (000.0..099.9)
    EnviarChar((uint8_t)('0' + (temp_x10 / 1000)));
    EnviarChar((uint8_t)('0' + ((temp_x10 / 100) % 10)));
    EnviarChar((uint8_t)('0' + ((temp_x10 / 10) % 10)));
    EnviarChar('.');
    EnviarChar((uint8_t)('0' + (temp_x10 % 10)));
    EnviarChar('\r');
}
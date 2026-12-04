#include "mcc_generated_files/mcc.h"
#include "sensores.h"
#include "tempo.h"

volatile uint8_t s1_teste = 0;
volatile uint8_t s2_teste = 0;

volatile uint8_t cmp1_teste = 0;
volatile uint8_t cmp2_teste = 0;

volatile uint8_t encoder_teste = 0;
volatile uint8_t dir_teste = 0;

volatile uint8_t andar_teste = 255;

volatile uint16_t posicao_teste = 0;
volatile uint16_t velocidade_teste = 0;

void main(void)
{
    SYSTEM_Initialize();

    Tempo_Initialize();
    Sensores_Initialize();

    INTERRUPT_GlobalInterruptEnable();
    INTERRUPT_PeripheralInterruptEnable();

    while (1)
    {
        // Leitura dos sensores digitais
        s1_teste = (S1_GetValue() == 0);
        s2_teste = (S2_GetValue() == 0);

        // Leitura das saídas dos comparadores
        cmp1_teste = CMP1_GetOutputStatus();
        cmp2_teste = CMP2_GetOutputStatus();

        // Leitura do encoder RA4
        encoder_teste = ENC_GetValue();

        // Leitura da direção RA7
        DIR_SetHigh();
        dir_teste = DIR_LAT;
        // Processamento dos sensores e encoder
        Sensores_Processar();

        // Resultados calculados pelo módulo
        andar_teste = Sensores_ObterAndar();
        posicao_teste = Sensores_ObterPosicao();
        velocidade_teste = Sensores_ObterVelocidade();
    }
}
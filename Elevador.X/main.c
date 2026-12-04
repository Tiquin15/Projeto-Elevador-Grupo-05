
#include "mcc_generated_files/mcc.h"
#include "sensores.h"
#include "tempo.h"

volatile uint8_t encoder_teste = 0;
volatile uint16_t velocidade_teste = 0;
volatile uint32_t tempo_teste = 0;

void main(void)
{
    SYSTEM_Initialize();

    Tempo_Initialize();
    Sensores_Initialize();

    INTERRUPT_GlobalInterruptEnable();
    INTERRUPT_PeripheralInterruptEnable();

    DIR_SetHigh();

    while (1)
    {
        volatile uint32_t contador_teste = 0;
        Sensores_Processar();

        encoder_teste = ENC_GetValue();

        velocidade_teste = Sensores_ObterVelocidade();

        tempo_teste = Tempo_Millis();
    }
}

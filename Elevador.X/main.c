#include "mcc_generated_files/mcc.h"
#include "comunicacao.h"

volatile uint16_t contador_300ms = 0;
volatile bool flag_enviar_telemetria = false;

void TMR0_Callback_300ms(void) {
    contador_300ms++;
    if (contador_300ms >= 76) { // 76 * 3,968 ms ? 301,5 ms
        contador_300ms = 0;
        flag_enviar_telemetria = true;
    }
}

void main(void) {
    SYSTEM_Initialize();

    COM_Inicializar();
    TMR0_SetInterruptHandler(TMR0_Callback_300ms);

    INTERRUPT_GlobalInterruptEnable();
    INTERRUPT_PeripheralInterruptEnable();

    Telemetria_t telemetria = {0, 0, 0, 0, 0.0f, 25.0f};
    uint8_t orig, dest;

    while (1) {
        COM_AtualizarRX();

        if (COM_TemNovaSolicitacao(&orig, &dest)) {
            // Para teste isolado da comunicação, atualiza logo o destino na telemetria:
            telemetria.andar_atual = orig;
            telemetria.andar_destino = dest;
        }

        if (flag_enviar_telemetria) {
            flag_enviar_telemetria = false;
            COM_EnviarTelemetria(&telemetria);
        }
    }
}
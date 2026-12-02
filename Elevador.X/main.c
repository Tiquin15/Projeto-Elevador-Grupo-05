
#include "mcc_generated_files/mcc.h"
#include "motor.h"
#include "sensores.h"
#include "controle.h"
#include "tempo.h"

void main(void)
{
    SYSTEM_Initialize();

    Motor_Parar();

    Tempo_Initialize();
    Sensores_Initialize();
    Controle_Initialize();

    INTERRUPT_GlobalInterruptEnable();
    INTERRUPT_PeripheralInterruptEnable();

    while (1)
    {
        Sensores_Processar();
        Controle_Processar();
    }
}

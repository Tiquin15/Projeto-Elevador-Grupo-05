
#include <xc.h>
#include "mcc_generated_files/mcc.h"
#include "motor.h"

volatile uint8_t cmp1_teste = 0;
volatile uint8_t cmp2_teste = 0;

volatile uint8_t s1_teste = 0;
volatile uint8_t s2_teste = 0;

volatile uint8_t andar_teste = 255;

void main(void)
{
SYSTEM_Initialize();
    Motor_SetDirecao(MOTOR_SUBIR);
    Motor_SetDuty(512);
    Motor_Parar();
    

    INTERRUPT_GlobalInterruptEnable();
    INTERRUPT_PeripheralInterruptEnable();

while (1)
{
         
        // Leitura direta das saídas dos comparadores
        cmp1_teste = CMP1_GetOutputStatus();
        cmp2_teste = CMP2_GetOutputStatus();

        // Leitura dos sensores digitais
        s1_teste = (S1_GetValue() == 0);
        s2_teste = (S2_GetValue() == 0);

        // Identificação do andar
        if (s1_teste)
        {
            andar_teste = 0;
        }
        else if (s2_teste)
        {
            andar_teste = 1;
        }
        else if (cmp1_teste)
        {
            andar_teste = 2;
        }
        else if (cmp2_teste)
        {
            andar_teste = 3;
        }
        else
        {
            andar_teste = 255;
        }
}
}
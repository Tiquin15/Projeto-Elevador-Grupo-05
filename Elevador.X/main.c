
#include "mcc_generated_files/mcc.h"
#include "motor.h"

void main(void)
{
    SYSTEM_Initialize();

    Motor_Parar();

    Motor_SetDirecao(MOTOR_SUBIR);
    Motor_SetDuty(1023);
    
    while (1)
    {
    }
}

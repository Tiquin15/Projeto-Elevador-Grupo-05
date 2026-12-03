
#include <xc.h>
#include "mcc_generated_files/mcc.h"
#include "motor.h"

void main(void)
{
    SYSTEM_Initialize();
    Motor_SetDirecao(MOTOR_SUBIR);
    Motor_SetDuty(512);
    Motor_Parar();
    
    while (1)
    {
    }
}


/**
  Generated Main Source File

  Device: PIC16F1827
*/

#include "mcc_generated_files/mcc.h"
#include "motor.h"


void main(void)
{
    // Inicializa o dispositivo e os periféricos configurados no MCC
    SYSTEM_Initialize();

    // Garante que o motor comece parado
    Motor_Parar();

    while (1)
    {
        // Código principal do elevador será implementado aqui
    }
}

/**
 End of File
*/

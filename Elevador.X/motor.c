/*
 * File:   motor.c
 * Author: Victor Rodrigues
 *
 * Created on December 1, 2026, 4:25 PM
 */


#include "motor.h"
#include "mcc_generated_files/mcc.h"

void Motor_SetDirecao(uint8_t sentido)
{
    if (sentido == MOTOR_SUBIR)
    {
        // Sentido de subida
        DIR_SetHigh();
    }
    else
    {
        // Sentido de descida
        DIR_SetLow();
    }
}

void Motor_SetDuty(uint16_t duty)
{
    if (duty > 1023)
    {
        duty = 1023;
    }

    PWM3_LoadDutyValue(duty);
}

void Motor_Parar(void)
{
    PWM3_LoadDutyValue(0);
}



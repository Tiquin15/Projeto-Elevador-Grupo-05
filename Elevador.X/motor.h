
#ifndef MOTOR_H
#define MOTOR_H

#include <stdint.h>

// Sentidos de movimento
#define MOTOR_SUBIR  1u
#define MOTOR_DESCER 0u

// Funções de controle do motor
void Motor_SetDirecao(uint8_t sentido);
void Motor_SetDuty(uint16_t duty);
void Motor_Parar(void);

#endif // MOTOR_H

#ifndef PINGHENGCHE_MOTOR_H
#define PINGHENGCHE_MOTOR_H

#include "main.h"
void Motor_Init(void);
void MotorA_SetPWM(int16_t duty);
void MotorB_SetPWM(int16_t duty);
void MotorA_Brake(void);
void MotorB_Brake(void);
void MotorA_Coast(void);
void MotorB_Coast(void);


#endif //PINGHENGCHE_MOTOR_H

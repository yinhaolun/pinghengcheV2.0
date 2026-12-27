#ifndef PINGHENGCHE_CONTROL_H
#define PINGHENGCHE_CONTROL_H

#include "main.h"
#include "PID.h"

extern int16_t AX, AY, AZ, GX, GY, GZ;

extern uint8_t KeyNum;
extern volatile uint8_t RunFlag;

extern float AngleAcc;
extern float AngleGyro;
extern float Angle;

extern int16_t LeftPWM, RightPWM;
extern int16_t AvePWM, DifPWM;

extern float LeftSpeed, RightSpeed;
extern float AveSpeed, DifSpeed;

extern PID_t AnglePID;
extern PID_t SpeedPID;
extern PID_t TurnPID;

void Control_5ms(void);
void Control_40ms(void);

#endif /* PINGHENGCHE_CONTROL_H */
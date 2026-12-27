#ifndef PINGHENGCHE_PID_H
#define PINGHENGCHE_PID_H

#include "main.h"

typedef struct {
    float Target;
    float Actual;
    float Out;

    float Actual0,Actual1;


    float Kp;
    float Ki;
    float Kd;

    float Error0;
    float Error1;
    float ErrorInt;

    float ErrorIntMax,ErrorIntMin;

    float OutMax;
    float OutMin;

    float Outoffset;
    float ErrorDeadBand;   
    float IErrorMax;
    float IOutMax;
} PID_t;

void PID_Init(PID_t *p);
void PID_Update(PID_t *p);


#endif //PINGHENGCHE_PID_H

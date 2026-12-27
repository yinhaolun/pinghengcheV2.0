#include "Motor.h"
#include "tim.h"

#define MAX_Speed 100


void Motor_Init(void) {
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4);
}




void MotorA_SetPWM(int16_t duty)
{
    if (duty > MAX_Speed)  duty = MAX_Speed;
    if (duty < -MAX_Speed) duty = -MAX_Speed;

    if (duty >= 0)   /* 正转：IN1 给 PWM，IN2 拉 0 */
    {
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, duty);
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
    }
    else             /* 反转：IN1 拉 0，IN2 给 PWM */
    {
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, -duty);
    }
}


void MotorB_SetPWM(int16_t duty)
{
    if (duty > MAX_Speed)  duty = MAX_Speed;
    if (duty < -MAX_Speed) duty = -MAX_Speed;

    if (duty >= 0)
    {
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, duty);
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
    }
    else
    {
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, -duty);
    }
}

/* 刹车：IN1=IN2=1（短路制动） */
void MotorA_Brake(void)
{
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, MAX_Speed);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, MAX_Speed);
}
void MotorB_Brake(void)
{
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, MAX_Speed);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, MAX_Speed);
}
void MotorA_Coast(void)
{
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
}
void MotorB_Coast(void)
{
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
}


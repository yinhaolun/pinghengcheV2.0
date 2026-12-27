#include "Encoder.h"
#include "tim.h"

static int32_t s_total[2] = {0, 0};     /* 累计计数 */
static float   s_speed[2] = {0.0f, 0.0f}; /* 转/秒 */

void Encoder_Init(void)
{
    HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL);   /* PA0/PA1 */
    HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL);   /* PB6/PB7 */
    __HAL_TIM_SET_COUNTER(&htim2, 0);
    __HAL_TIM_SET_COUNTER(&htim4, 0);
}

/* 与图中 Encoder_Get 等价：读 CNT(边沿总数) 并清零  n表示左右电机  */
int16_t Encoder_Get(uint8_t n)
{
    int16_t Temp = 0;

    if (n == 1)
    {
        Temp = (int16_t)__HAL_TIM_GET_COUNTER(&htim2);
        __HAL_TIM_SET_COUNTER(&htim2, 0);
    }
    else if (n == 2)
    {
        Temp = (int16_t)__HAL_TIM_GET_COUNTER(&htim4);
        __HAL_TIM_SET_COUNTER(&htim4, 0);
    }
    return Temp;
}

/* 固定周期调用（例如 5ms 一次，dt_s = 0.005f） */
void Encoder_Update(float dt_s)
{
    int16_t d1 = Encoder_Get(1);
    int16_t d2 = Encoder_Get(2);

    s_total[0] += d1;
    s_total[1] += d2;

    if (dt_s > 0.0f)
    {
        /* 输出轴转一圈的计数 = 4 × 11 × 减速比 */
        s_speed[0] = d1 / (ENCODER_X4 * ENCODER_PPR * ENCODER_GEAR * dt_s);
        s_speed[1] = d2 / (ENCODER_X4 * ENCODER_PPR * ENCODER_GEAR * dt_s);
    }
}

float Encoder_GetSpeed(uint8_t n)
{
    return (n == 1) ? s_speed[0] : s_speed[1];  /*这行是 C 语言的三目运算符（条件 ? 值1 : 值2），意思就是“如果 n 是 1 就返回第一个，否则返回第二个”。*/
}

int32_t Encoder_GetPosition(uint8_t n)
{
    return (n == 1) ? s_total[0] : s_total[1];
}

float Encoder_GetAngle(uint8_t n)
{
    int32_t c = (n == 1) ? s_total[0] : s_total[1];
    return (float)c * 360.0f / (ENCODER_X4 * ENCODER_PPR * ENCODER_GEAR);
}
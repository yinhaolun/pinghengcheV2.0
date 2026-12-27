#include "usonic.h"

#define US_CYC_PER_US   72UL
#define US_PERIOD_US    60000UL   /* 两次测量至少间隔 60ms */
#define US_RISE_US      4000UL    /* 等回波上升沿超时 4ms */
#define US_ECHO_US      26000UL   /* 回波最大宽度 26ms ≈ 4.4m */
#define US_MIN_WIDTH_US 200UL     /* <200µs 当噪声 */

/* 0=空闲 1=已触发等上升沿 2=高电平计时 3=完成待算 */
static volatile uint8_t  us_state = 0;
static volatile uint32_t us_trig_cyc = 0;
static volatile uint32_t us_echo_start = 0;
static volatile uint32_t us_echo_width = 0;
static volatile uint32_t us_cm = 0;      /* 0 = 无效 */
static volatile uint8_t  us_new = 0;

void Ultrasonic_Init(void)
{
    us_state = 0; us_new = 0; us_cm = 0;
}

/* 5ms 状态机：到 60ms 发 10µs TRIG；超时复位；完成时算 cm */
void Ultrasonic_Tick(void)
{
    uint32_t now = DWT->CYCCNT;

    switch (us_state)
    {
    case 0:
        if ((uint32_t)(now - us_trig_cyc) >= US_PERIOD_US * US_CYC_PER_US)
        {
            us_state    = 1;
            us_trig_cyc = now;
            HAL_GPIO_WritePin(US_TRIG_GPIO_Port, US_TRIG_Pin, GPIO_PIN_SET);
            while ((uint32_t)(DWT->CYCCNT - now) < 10UL * US_CYC_PER_US) { }
            HAL_GPIO_WritePin(US_TRIG_GPIO_Port, US_TRIG_Pin, GPIO_PIN_RESET);
        }
        break;

    case 1:
        if ((uint32_t)(now - us_trig_cyc) > US_RISE_US * US_CYC_PER_US)
            us_state = 0;
        break;

    case 2:
        if ((uint32_t)(now - us_echo_start) > US_ECHO_US * US_CYC_PER_US)
            us_state = 0;
        break;

    case 3:
    {
        uint32_t w = us_echo_width;
        us_state    = 0;
        us_trig_cyc = now;
        if (w > US_MIN_WIDTH_US * US_CYC_PER_US)
        {
            /* cm = (w/72)µs × 0.034 / 2 = w×34/144000 */
            us_cm  = (w * 34UL + 72000UL) / 144000UL;
            us_new = 1;
        }
        else us_cm = 0;
        break;
    }
    default: us_state = 0; break;
    }
}

/* ECHO 双边沿中断（HAL 弱回调，这里覆盖） */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == US_ECHO_Pin)
    {
        uint32_t now = DWT->CYCCNT;

        if (HAL_GPIO_ReadPin(US_ECHO_GPIO_Port, US_ECHO_Pin) == GPIO_PIN_SET) /* 上升沿 */
        {
            if (us_state == 1) { us_echo_start = now; us_state = 2; }
        }
        else                                                             /* 下降沿 */
        {
            if (us_state == 2) { us_echo_width = now - us_echo_start; us_state = 3; }
        }
    }
}

uint8_t Ultrasonic_HasNewData(void)
{
    if (us_new) { us_new = 0; return 1; }
    return 0;
}

uint32_t Ultrasonic_GetDistanceCm(void) { return us_cm; }

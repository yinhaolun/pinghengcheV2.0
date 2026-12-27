#include "MyI2C.h"

/* ------------------------------------------------------------------
   DWT 周期计数器快速判定
   ------------------------------------------------------------------ */
#define MYI2C_DWT_ENABLED()   ((DWT->CTRL & DWT_CTRL_CYCCNTENA_Msk) != 0U)

/* 微秒延时：优先用 DWT，未使能时退化为空循环（保守但能跑） */
void MyI2C_DelayUs(uint32_t us)
{
    uint32_t start;
    uint32_t ticks;

    if (us == 0U)
    {
        return;
    }

    if (MYI2C_DWT_ENABLED())
    {
        start = DWT->CYCCNT;
        ticks = us * (SystemCoreClock / 1000000U);

        while ((DWT->CYCCNT - start) < ticks)
        {
        }
    }
    else
    {
        /* 兜底：大约每 4 次循环 1us @72MHz，不精确但足以满足 I2C 时序下限 */
        volatile uint32_t n = us * 36U;

        while (n > 0U)
        {
            n--;
        }
    }
}

static void MyI2C_W_SCL(uint8_t BitValue)
{
    HAL_GPIO_WritePin(MYI2C_SCL_PORT, MYI2C_SCL_PIN,
                      BitValue ? GPIO_PIN_SET : GPIO_PIN_RESET);
    MyI2C_DelayUs(MYI2C_DELAY_US);
}

static void MyI2C_W_SDA(uint8_t BitValue)
{
    HAL_GPIO_WritePin(MYI2C_SDA_PORT, MYI2C_SDA_PIN,
                      BitValue ? GPIO_PIN_SET : GPIO_PIN_RESET);
    MyI2C_DelayUs(MYI2C_DELAY_US);
}

static uint8_t MyI2C_R_SDA(void)
{
    uint8_t BitValue;

    /* SDA 配成开漏输出，读 IDR 得到的就是引脚真实电平 */
    BitValue = (uint8_t)HAL_GPIO_ReadPin(MYI2C_SDA_PORT, MYI2C_SDA_PIN);
    MyI2C_DelayUs(MYI2C_DELAY_US);

    return BitValue;
}

void MyI2C_Init(void)
{
    /* 使能 DWT 周期计数器（微秒延时用），只用一次 */
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

    /* 方向/开漏/上拉由 CubeMX 的 MX_GPIO_Init() 配置，这里只把总线拉成空闲高电平 */
    HAL_GPIO_WritePin(MYI2C_SCL_PORT, MYI2C_SCL_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(MYI2C_SDA_PORT, MYI2C_SDA_PIN, GPIO_PIN_SET);
}

void MyI2C_Start(void)
{
    MyI2C_W_SDA(1);
    MyI2C_W_SCL(1);
    MyI2C_W_SDA(0);
    MyI2C_W_SCL(0);
}

void MyI2C_Stop(void)
{
    MyI2C_W_SDA(0);
    MyI2C_W_SCL(1);
    MyI2C_W_SDA(1);
}

void MyI2C_SendByte(uint8_t Byte)
{
    uint8_t i;

    for (i = 0; i < 8; i++)
    {
        MyI2C_W_SDA(!!(Byte & (0x80 >> i)));
        MyI2C_W_SCL(1);
        MyI2C_W_SCL(0);
    }
}

uint8_t MyI2C_ReceiveByte(void)
{
    uint8_t i, Byte = 0x00;

    MyI2C_W_SDA(1);
    for (i = 0; i < 8; i++)
    {
        MyI2C_W_SCL(1);
        if (MyI2C_R_SDA())
        {
            Byte |= (0x80 >> i);
        }
        MyI2C_W_SCL(0);
    }

    return Byte;
}

void MyI2C_SendAck(uint8_t AckBit)
{
    MyI2C_W_SDA(AckBit);
    MyI2C_W_SCL(1);
    MyI2C_W_SCL(0);
}

uint8_t MyI2C_ReceiveAck(void)
{
    uint8_t AckBit;

    MyI2C_W_SDA(1);
    MyI2C_W_SCL(1);
    AckBit = MyI2C_R_SDA();
    MyI2C_W_SCL(0);

    return AckBit;
}

#ifndef __MYI2C_H
#define __MYI2C_H

#include "main.h"   /* CubeMX 生成：提供 GPIO 宏与 HAL_GPIO_* 函数 */

/* ------------------------------------------------------------------
   软件 I2C 引脚定义：默认 PB14 = SCL，PB15 = SDA
   换引脚时这里和 CubeMX 的 GPIO 配置要一起改。
   ------------------------------------------------------------------ */
#define MYI2C_DELAY_US      5      /* 半周期微秒，10us 一个 SCL 周期 ≈ 100kHz */

#define MYI2C_SCL_PORT      GPIOB
#define MYI2C_SCL_PIN       GPIO_PIN_14

#define MYI2C_SDA_PORT      GPIOB
#define MYI2C_SDA_PIN       GPIO_PIN_15

/* 初始化：使能 DWT 周期计数器，并把 SCL/SDA 释放为高电平 */
void MyI2C_Init(void);

/* 微秒级延时，基于 DWT 周期计数器；DWT 未使能时自动退化成空循环 */
void MyI2C_DelayUs(uint32_t us);

void MyI2C_Start(void);
void MyI2C_Stop(void);
void MyI2C_SendByte(uint8_t Byte);
uint8_t MyI2C_ReceiveByte(void);
void MyI2C_SendAck(uint8_t AckBit);
uint8_t MyI2C_ReceiveAck(void);

#endif

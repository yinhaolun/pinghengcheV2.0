#ifndef PINGHENGCHE_ENCODER_H
#define PINGHENGCHE_ENCODER_H

#include "main.h"
#define ENCODER_PPR      11.0f
#define ENCODER_GEAR     10.0f
#define ENCODER_X4       4.0f

void Encoder_Init(void);
int16_t Encoder_Get(uint8_t n);
void Encoder_Update(float dt_s);
float Encoder_GetSpeed(uint8_t n);/* 输出轴转速，单位：转/秒 */
int32_t Encoder_GetPosition(uint8_t n);/* 累计计数，单位：脉冲 */
float Encoder_GetAngle(uint8_t n);/* 累计角度，单位：度 */

#endif //PINGHENGCHE_ENCODER_H

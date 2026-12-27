#ifndef PINGHENGCHE_USONIC_H
#define PINGHENGCHE_USONIC_H

#include "main.h"

void     Ultrasonic_Init(void);
void     Ultrasonic_Tick(void);          /* 在 Control_5ms() 最后调用，每 5ms 一次 */
uint8_t  Ultrasonic_HasNewData(void);    /* 主循环用：有新距离 → 1（读后清零） */
uint32_t Ultrasonic_GetDistanceCm(void); /* 最近一次距离 cm；0 = 无效 */


#endif //PINGHENGCHE_USONIC_H

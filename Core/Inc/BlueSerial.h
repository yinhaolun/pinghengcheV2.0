#ifndef PINGHENGCHE_BLUESERIAL_H
#define PINGHENGCHE_BLUESERIAL_H

#include "main.h"

extern volatile uint8_t BlueSerial_RxFlag;   /* 收到完整一帧 [....] 后置 1 */
extern char BlueSerial_RxPacket[128];        /* 去掉方括号后的内容，如 "slider,AngleKp,1.50" */

void BlueSerial_Init(void);                  /* 启动 USART2 单字节中断接收 */
void BlueSerial_UartRxCplt(UART_HandleTypeDef *huart); /* 在 HAL_UART_RxCpltCallback 里调用 */
void BlueSerial_Process(void);               /* 主循环里调用：解析并执行命令 */
void BlueSerial_Printf(const char *fmt, ...);/* 发给蓝牙助手，如 "[plot,%f,%f,%f]" */

#endif //PINGHENGCHE_BLUESERIAL_H

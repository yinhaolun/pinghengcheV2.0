#include "BlueSerial.h"
#include "usart.h"
#include "PID.h"
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>

/* main.c 里定义的全局 PID 结构体 */
extern PID_t AnglePID;
extern PID_t SpeedPID;
extern PID_t TurnPID;

volatile uint8_t BlueSerial_RxFlag = 0;
char BlueSerial_RxPacket[128];

static uint8_t  bs_byte;        /* 单字节接收缓冲 */
static char     bs_buf[128];    /* 组帧缓冲 */
static uint16_t bs_len = 0;
static uint8_t  bs_started = 0; /* 是否已收到 '[' */

void BlueSerial_Init(void)
{
    bs_started = 0;
    bs_len = 0;
    BlueSerial_RxFlag = 0;
    HAL_UART_Receive_IT(&huart2, &bs_byte, 1);   /* 启动第一次接收 */
}

/* 每收到一个字节进这里：组帧 [ ..... ] */
void BlueSerial_UartRxCplt(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2)
    {
        uint8_t b = bs_byte;

        if (b == '[')
        {
            bs_started = 1;                       /* 帧头，重新开始 */
            bs_len = 0;
        }
        else if (bs_started)
        {
            if (b == ']')                         /* 帧尾，一帧结束 */
            {
                if (BlueSerial_RxFlag == 0)       /* 上一帧没处理完就丢掉这一帧 */
                {
                    memcpy(BlueSerial_RxPacket, bs_buf, bs_len);
                    BlueSerial_RxPacket[bs_len] = '\0';
                    BlueSerial_RxFlag = 1;
                }
                bs_started = 0;
                bs_len = 0;
            }
            else if (bs_len < sizeof(bs_buf) - 1)
            {
                bs_buf[bs_len++] = (char)b;       /* 收内容 */
            }
            else
            {
                bs_started = 0;                   /* 超长，丢帧 */
                bs_len = 0;
            }
        }

        HAL_UART_Receive_IT(&huart2, &bs_byte, 1); /* 必须重新开接收！ */
    }
}

/* 主循环里调用：检查 RxFlag，解析并执行（和江协那段 strtok 逻辑等价） */
void BlueSerial_Process(void)
{
    if (BlueSerial_RxFlag == 0) return;

    char *Tag = strtok(BlueSerial_RxPacket, ",");
    if (Tag == NULL) { BlueSerial_RxFlag = 0; return; }

    if (strcmp(Tag, "key") == 0)
    {
        char *Name   = strtok(NULL, ",");
        char *Action = strtok(NULL, ",");
        (void)Name; (void)Action;
        /* 预留：在这里按 Name/Action 做按键功能 */
    }
    else if (strcmp(Tag, "slider") == 0)
    {
        char *Name  = strtok(NULL, ",");
        char *Value = strtok(NULL, ",");
        if (Name != NULL && Value != NULL)
        {
            if      (strcmp(Name, "AngleKp") == 0) AnglePID.Kp = atof(Value);
            else if (strcmp(Name, "AngleKi") == 0) AnglePID.Ki = atof(Value);
            else if (strcmp(Name, "AngleKd") == 0) AnglePID.Kd = atof(Value);
            else if (strcmp(Name, "SpeedKp") == 0) SpeedPID.Kp = atof(Value);
            else if (strcmp(Name, "SpeedKi") == 0) SpeedPID.Ki = atof(Value);
            else if (strcmp(Name, "SpeedKd") == 0) SpeedPID.Kd = atof(Value);
            else if (strcmp(Name, "TurnKp")  == 0) TurnPID.Kp  = atof(Value);
            else if (strcmp(Name, "TurnKi")  == 0) TurnPID.Ki  = atof(Value);
            else if (strcmp(Name, "TurnKd")  == 0) TurnPID.Kd  = atof(Value);
            else if (strcmp(Name, "Offset")  == 0) AnglePID.Outoffset = atof(Value);
        }
    }
    else if (strcmp(Tag, "joystick") == 0)
    {
        char *sLH = strtok(NULL, ",");
        char *sLV = strtok(NULL, ",");
        char *sRH = strtok(NULL, ",");
        char *sRV = strtok(NULL, ",");
        (void)sLH; (void)sRV;

        if (sLV != NULL && sRH != NULL)
        {
            int LV = atoi(sLV);
            int RH = atoi(sRH);
            SpeedPID.Target = LV / 50.0f;   /* 左摇杆上下 → 目标速度 */
            TurnPID.Target  = RH / 50.0f;   /* 右摇杆左右 → 目标转向 */
        }
    }

    BlueSerial_RxFlag = 0;
}

/* 给蓝牙助手发字符串，例如 BlueSerial_Printf("[plot,%f,%f,%f]", Target, Angle, Out); */
void BlueSerial_Printf(const char *fmt, ...)
{
    char buf[128];
    va_list args;
    va_start(args, fmt);
    int len = vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);

    if (len > 0)
    {
        if (len > (int)sizeof(buf) - 1) len = (int)sizeof(buf) - 1;
        HAL_UART_Transmit(&huart2, (uint8_t *)buf, (uint16_t)len, 200);
    }
}
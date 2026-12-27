#include "BMI088.h"
#include "BMI088_Reg.h"
#include "MyI2C.h"

/* 当前使用的两颗芯片地址（默认 AD0 接 GND） */
static uint8_t s_AccAddr  = BMI088_ACC_ADDR;
static uint8_t s_GyroAddr = BMI088_GYRO_ADDR;

/* 把器件编号换算成 I2C 写地址 */
static uint8_t BMI088_DevAddr(uint8_t Dev)
{
    return (Dev == BMI088_ACCEL) ? s_AccAddr : s_GyroAddr;
}

void BMI088_SetAddress(uint8_t AccAddr, uint8_t GyroAddr)
{
    s_AccAddr  = AccAddr;
    s_GyroAddr = GyroAddr;
}

void BMI088_WriteReg(uint8_t Dev, uint8_t RegAddress, uint8_t Data)
{
    uint8_t addr = BMI088_DevAddr(Dev);

    MyI2C_Start();
    MyI2C_SendByte(addr);
    MyI2C_ReceiveAck();
    MyI2C_SendByte(RegAddress);
    MyI2C_ReceiveAck();
    MyI2C_SendByte(Data);
    MyI2C_ReceiveAck();
    MyI2C_Stop();

    /* 手册要求两次写访问之间至少间隔 2us（正常模式），这里留 5us */
    MyI2C_DelayUs(5);      /* 正常模式写间隔 >=2us，留 5us 余量 */
}

uint8_t BMI088_ReadReg(uint8_t Dev, uint8_t RegAddress)
{
    uint8_t Data;
    uint8_t addr = BMI088_DevAddr(Dev);

    MyI2C_Start();
    MyI2C_SendByte(addr);
    MyI2C_ReceiveAck();
    MyI2C_SendByte(RegAddress);
    MyI2C_ReceiveAck();

    MyI2C_Start();                      /* 重复起始 */
    MyI2C_SendByte(addr | 0x01);        /* 读方向 */
    MyI2C_ReceiveAck();
    Data = MyI2C_ReceiveByte();
    MyI2C_SendAck(1);                   /* 最后一字节回 NACK */
    MyI2C_Stop();

    return Data;
}

void BMI088_ReadBytes(uint8_t Dev, uint8_t RegAddress, uint8_t *Buf, uint8_t Len)
{
    uint8_t i;
    uint8_t addr = BMI088_DevAddr(Dev);

    if ((Buf == NULL) || (Len == 0U))
    {
        return;
    }

    MyI2C_Start();
    MyI2C_SendByte(addr);
    MyI2C_ReceiveAck();
    MyI2C_SendByte(RegAddress);
    MyI2C_ReceiveAck();

    MyI2C_Start();
    MyI2C_SendByte(addr | 0x01);
    MyI2C_ReceiveAck();

    for (i = 0; i < Len; i++)
    {
        Buf[i] = MyI2C_ReceiveByte();
        MyI2C_SendAck((i == (uint8_t)(Len - 1U)) ? 1U : 0U);
    }

    MyI2C_Stop();
}

uint8_t BMI088_GetAccelID(void)
{
    return BMI088_ReadReg(BMI088_ACCEL, BMI088_ACC_CHIP_ID);
}

uint8_t BMI088_GetGyroID(void)
{
    return BMI088_ReadReg(BMI088_GYRO, BMI088_GYRO_CHIP_ID);
}

uint8_t BMI088_GetID(void)
{
    return BMI088_GetAccelID();
}

uint8_t BMI088_CheckID(void)
{
    if (BMI088_GetAccelID() != BMI088_ACC_CHIP_ID_VAL)
    {
        return 1;
    }
    if (BMI088_GetGyroID() != BMI088_GYRO_CHIP_ID_VAL)
    {
        return 2;
    }
    return 0;
}

uint8_t BMI088_Init(void)
{
    MyI2C_Init();

    /* ---------------- 加速度计 ---------------- */
    /* 上电后需要 1ms 才能通信 */
    HAL_Delay(1);

    /* 软复位：复位后 1ms 内配置寄存器都是复位值，别再写 */
    BMI088_WriteReg(BMI088_ACCEL, BMI088_ACC_SOFTRESET, BMI088_SOFTRESET_CMD);
    MyI2C_DelayUs(500);     /* 挂起模式下两次写之间要求 450us */
    HAL_Delay(1);

    /* 退出 suspend，然后开启加速度计 */
    BMI088_WriteReg(BMI088_ACCEL, BMI088_ACC_PWR_CONF, 0x00);
    MyI2C_DelayUs(500);
    BMI088_WriteReg(BMI088_ACCEL, BMI088_ACC_PWR_CTRL, 0x04);
    MyI2C_DelayUs(500);
    /* ODR 100Hz + 正常带宽 */
    BMI088_WriteReg(BMI088_ACCEL, BMI088_ACC_CONF, BMI088_ACC_CONF_100HZ);
    MyI2C_DelayUs(500);

    /* 量程 ±6g */
    BMI088_WriteReg(BMI088_ACCEL, BMI088_ACC_RANGE, BMI088_ACC_RANGE_6G);
    MyI2C_DelayUs(500);

    /* ---------------- 陀螺仪 ---------------- */
    BMI088_WriteReg(BMI088_GYRO, BMI088_GYRO_SOFTRESET, BMI088_SOFTRESET_CMD);
    HAL_Delay(30);          /* 陀螺复位/切换功耗模式后要等 30ms */

    /* 量程 ±2000°/s */
    BMI088_WriteReg(BMI088_GYRO, BMI088_GYRO_RANGE, BMI088_GYRO_RANGE_2000);
    MyI2C_DelayUs(10);

    /* ODR 1000Hz、带宽 116Hz */
    BMI088_WriteReg(BMI088_GYRO, BMI088_GYRO_BANDWIDTH, BMI088_GYRO_BW_1000_116);
    HAL_Delay(30);

    return BMI088_CheckID();
}

void BMI088_GetData(int16_t *AccX, int16_t *AccY, int16_t *AccZ,
                    int16_t *GyroX, int16_t *GyroY, int16_t *GyroZ)
{
    uint8_t buf[6];

    if ((AccX == NULL) || (AccY == NULL) || (AccZ == NULL) ||
        (GyroX == NULL) || (GyroY == NULL) || (GyroZ == NULL))
    {
        return;
    }

    /* 加速度计：0x12~0x17，低字节在前 */
    BMI088_ReadBytes(BMI088_ACCEL, BMI088_ACC_DATA_X_LSB, buf, 6);
    *AccX = (int16_t)(((uint16_t)buf[1] << 8) | buf[0]);
    *AccY = (int16_t)(((uint16_t)buf[3] << 8) | buf[2]);
    *AccZ = (int16_t)(((uint16_t)buf[5] << 8) | buf[4]);

    /* 陀螺仪：0x02~0x07，低字节在前 */
    BMI088_ReadBytes(BMI088_GYRO, BMI088_GYRO_RATE_X_LSB, buf, 6);
    *GyroX = (int16_t)(((uint16_t)buf[1] << 8) | buf[0]);
    *GyroY = (int16_t)(((uint16_t)buf[3] << 8) | buf[2]);
    *GyroZ = (int16_t)(((uint16_t)buf[5] << 8) | buf[4]);
}

float BMI088_AccelToMg(int16_t Raw)
{
    return ((float)Raw / 32768.0f) * 1000.0f * BMI088_ACC_RANGE_G;
}

float BMI088_GyroToDps(int16_t Raw)
{
    return ((float)Raw / 32768.0f) * BMI088_GYRO_RANGE_DPS;
}

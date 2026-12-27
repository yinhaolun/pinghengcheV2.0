#ifndef __BMI088_H
#define __BMI088_H

#include "main.h"   /* uint8_t / int16_t / HAL_Delay */

/* ==================================================================
   BMI088 驱动（软件 I2C 版，配套 MyI2C.c 使用）
   BMI088 内部是两颗独立芯片：加速度计 + 陀螺仪，
   它们的地址和寄存器都不一样，读写时要指明操作对象。
   ================================================================== */

/* 器件编号：作为下面所有函数的 Dev 参数 */
#define BMI088_ACCEL        0U      /* 加速度计 */
#define BMI088_GYRO         1U      /* 陀螺仪   */

/* 下面的量程要和 BMI088_Init() 里的配置保持一致，换算函数依赖它们 */
#define BMI088_ACC_RANGE_G      6.0f        /* ±6g   */
#define BMI088_GYRO_RANGE_DPS   2000.0f     /* ±2000°/s */

/* ------------------------------------------------------------------
   BMI088_Init
   功能：初始化软件 I2C 总线，并按手册顺序配置加速度计和陀螺仪
   参数：无（引脚、量程都在宏里定好）
   返回：0 = 两个芯片 ID 都正确，通信正常
         1 = 加速度计 ID 不对（通常是接线/地址/供电问题）
         2 = 陀螺仪 ID 不对
   用法：在 main() 的初始化段调用一次，之后才能读数据
         if (BMI088_Init() != 0) { 看 OLED 或串口打印，排查接线 }
   注意：内部会调用 MyI2C_Init()，不需要另外再调。
   ------------------------------------------------------------------ */
uint8_t BMI088_Init(void);

/* ------------------------------------------------------------------
   BMI088_WriteReg
   功能：向指定芯片的指定寄存器写入一个字节
   参数：Dev        —— BMI088_ACCEL 或 BMI088_GYRO
         RegAddress —— 寄存器地址（见 BMI088_Reg.h）
         Data       —— 要写入的值
   返回：无
   用法：BMI088_WriteReg(BMI088_ACCEL, BMI088_ACC_RANGE, BMI088_ACC_RANGE_6G);
         （一般不直接用，优先用下面的便捷宏）
   ------------------------------------------------------------------ */
void BMI088_WriteReg(uint8_t Dev, uint8_t RegAddress, uint8_t Data);

/* ------------------------------------------------------------------
   BMI088_ReadReg
   功能：从指定芯片的指定寄存器读一个字节
   参数：Dev        —— BMI088_ACCEL 或 BMI088_GYRO
         RegAddress —— 寄存器地址
   返回：读到的字节；通信失败时通常是 0xFF
   用法：uint8_t id = BMI088_ReadReg(BMI088_ACCEL, BMI088_ACC_CHIP_ID);
   ------------------------------------------------------------------ */
uint8_t BMI088_ReadReg(uint8_t Dev, uint8_t RegAddress);

/* ------------------------------------------------------------------
   BMI088_ReadBytes
   功能：从指定寄存器开始连续读多个字节（burst 读，地址自动递增）
   参数：Dev        —— BMI088_ACCEL 或 BMI088_GYRO
         RegAddress —— 起始寄存器地址
         Buf        —— 接收缓冲区，调用者保证长度 >= Len
         Len        —— 要读的字节数（1~255）
   返回：无
   用法：uint8_t buf[6];
         BMI088_ReadBytes(BMI088_GYRO, BMI088_GYRO_RATE_X_LSB, buf, 6);
   说明：读三轴数据必须用 burst 读，手册要求一次读完 6 字节，
         保证 XYZ 来自同一次采样。
   ------------------------------------------------------------------ */
void BMI088_ReadBytes(uint8_t Dev, uint8_t RegAddress, uint8_t *Buf, uint8_t Len);

/* 便捷宏：省去每次写器件编号 */
#define BMI088_AccWriteReg(Reg, Data)   BMI088_WriteReg(BMI088_ACCEL, (Reg), (Data))
#define BMI088_GyroWriteReg(Reg, Data)  BMI088_WriteReg(BMI088_GYRO,  (Reg), (Data))
#define BMI088_AccReadReg(Reg)          BMI088_ReadReg(BMI088_ACCEL, (Reg))
#define BMI088_GyroReadReg(Reg)         BMI088_ReadReg(BMI088_GYRO,  (Reg))

/* ------------------------------------------------------------------
   BMI088_GetAccelID / BMI088_GetGyroID
   功能：读各自的芯片 ID（加速度正常是 0x1E，陀螺正常是 0x0F）
   参数：无
   返回：芯片 ID；0x00 或 0xFF 一般表示没通
   用法：OLED_Printf(0,0,OLED_8X16,"A:%02X G:%02X",
                     BMI088_GetAccelID(), BMI088_GetGyroID());
   ------------------------------------------------------------------ */
uint8_t BMI088_GetAccelID(void);
uint8_t BMI088_GetGyroID(void);

/* ------------------------------------------------------------------
   BMI088_GetID
   功能：兼容 MPU6050_GetID() 的写法，返回加速度计的芯片 ID
   参数：无
   返回：加速度计 ID（正常 0x1E）
   用法：if (BMI088_GetID() != 0x1E) 就说明通信异常
   ------------------------------------------------------------------ */
uint8_t BMI088_GetID(void);

/* ------------------------------------------------------------------
   BMI088_CheckID
   功能：一次性校验两颗芯片
   参数：无
   返回：0 = 都对；1 = 加速度计异常；2 = 陀螺仪异常
   用法：if (BMI088_CheckID() == 0) { 可以开始读数据了 }
   ------------------------------------------------------------------ */
uint8_t BMI088_CheckID(void);

/* ------------------------------------------------------------------
   BMI088_GetData
   功能：一次读出加速度三轴 + 陀螺三轴（原始 int16 值）
   参数：AccX/AccY/AccZ   —— 加速度计 X/Y/Z 原始值输出（不能传 NULL）
         GyroX/GyroY/GyroZ—— 陀螺仪 X/Y/Z 原始值输出（不能传 NULL）
   返回：无
   用法：int16_t ax, ay, az, gx, gy, gz;
         BMI088_GetData(&ax, &ay, &az, &gx, &gy, &gz);
   说明：和 MPU6050_GetData 用法完全一样，可直接替换。
         注意 BMI088 的数据是低字节在前，函数内部已经处理好了。
   ------------------------------------------------------------------ */
void BMI088_GetData(int16_t *AccX, int16_t *AccY, int16_t *AccZ,
                    int16_t *GyroX, int16_t *GyroY, int16_t *GyroZ);

/* ------------------------------------------------------------------
   BMI088_AccelToMg / BMI088_GyroToDps
   功能：原始值换算成物理量
   参数：Raw —— BMI088_GetData 读出的原始 int16 值
   返回：AccelToMg   -> 毫重力加速度（mg），±6g 量程下 1g≈1000mg
         GyroToDps  -> 角速度（°/s）
   用法：float z_mg = BMI088_AccelToMg(az);      // 静止时 Z 轴约 +1000
         float x_dps = BMI088_GyroToDps(gx);
   说明：换算依赖 BMI088_ACC_RANGE_G / BMI088_GYRO_RANGE_DPS 两个宏，
         改了量程记得同步改宏。
   ------------------------------------------------------------------ */
float BMI088_AccelToMg(int16_t Raw);
float BMI088_GyroToDps(int16_t Raw);

/* ------------------------------------------------------------------
   BMI088_SetAddress
   功能：改两颗芯片的 I2C 地址（AD0 接 3.3V 时用）
   参数：AccAddr  —— 加速度计写地址，AD0 接 VCC 时为 0x32
         GyroAddr —— 陀螺仪写地址，AD0 接 VCC 时为 0xD2
   返回：无
   用法：BMI088_SetAddress(BMI088_ACC_ADDR_ALT, BMI088_GYRO_ADDR_ALT);
         必须在 BMI088_Init() 之前调用。
   ------------------------------------------------------------------ */
void BMI088_SetAddress(uint8_t AccAddr, uint8_t GyroAddr);

#endif

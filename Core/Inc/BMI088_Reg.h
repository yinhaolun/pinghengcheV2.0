#ifndef __BMI088_REG_H
#define __BMI088_REG_H

/* ==================================================================
   BMI088 寄存器与地址定义
   依据：Bosch BMI088 Data Sheet（BST-BMI088-DS000-19）
   加速度计和陀螺仪是两颗独立的芯片，寄存器编号各自从 0x00 开始，
   所以下面按“加速度计 / 陀螺仪”分成两组，不能混用。
   ================================================================== */

/* ---------------- I2C 从机地址（8 位写地址） ---------------- */
/* AD0 接 GND  ：加速度 0x18 -> 0x30，陀螺 0x68 -> 0xD0
   AD0 接 3.3V ：加速度 0x19 -> 0x32，陀螺 0x69 -> 0xD2
   注意：陀螺的 0xD0 和 MPU6050 的地址一样，别搞混。 */
#define BMI088_ACC_ADDR         0x30
#define BMI088_GYRO_ADDR        0xD0
#define BMI088_ACC_ADDR_ALT     0x32
#define BMI088_GYRO_ADDR_ALT    0xD2

/* ---------------- 芯片 ID（读回来用来确认通信正常） ---------------- */
#define BMI088_ACC_CHIP_ID      0x00    /* 正常值 0x1E */
#define BMI088_GYRO_CHIP_ID     0x00    /* 正常值 0x0F */
#define BMI088_ACC_CHIP_ID_VAL  0x1E
#define BMI088_GYRO_CHIP_ID_VAL 0x0F

/* ---------------- 加速度计寄存器 ---------------- */
#define BMI088_ACC_STATUS       0x03    /* bit7: 数据就绪 */
#define BMI088_ACC_DATA_X_LSB   0x12    /* X 低字节，0x13 是高字节 */
#define BMI088_ACC_DATA_X_MSB   0x13
#define BMI088_ACC_DATA_Y_LSB   0x14
#define BMI088_ACC_DATA_Y_MSB   0x15
#define BMI088_ACC_DATA_Z_LSB   0x16
#define BMI088_ACC_DATA_Z_MSB   0x17

#define BMI088_ACC_CONF         0x40    /* [7:4] 滤波带宽  [3:0] ODR */
#define BMI088_ACC_RANGE        0x41    /* [1:0] 量程：0=±3g 1=±6g 2=±12g 3=±24g */
#define BMI088_ACC_PWR_CONF     0x7C    /* 0x03=suspend 0x00=active */
#define BMI088_ACC_PWR_CTRL     0x7D    /* 写 0x04 进正常模式 */
#define BMI088_ACC_SOFTRESET    0x7E    /* 写 0xB6 软复位 */

/* ---------------- 陀螺仪寄存器 ---------------- */
#define BMI088_GYRO_INT_STAT_1  0x0A    /* bit7: 数据就绪 */
#define BMI088_GYRO_RATE_X_LSB  0x02    /* X 低字节，0x03 是高字节 */
#define BMI088_GYRO_RATE_X_MSB  0x03
#define BMI088_GYRO_RATE_Y_LSB  0x04
#define BMI088_GYRO_RATE_Y_MSB  0x05
#define BMI088_GYRO_RATE_Z_LSB  0x06
#define BMI088_GYRO_RATE_Z_MSB  0x07

#define BMI088_GYRO_RANGE       0x0F    /* 0=±2000 1=±1000 2=±500 3=±250 4=±125 dps */
#define BMI088_GYRO_BANDWIDTH   0x10    /* 0=2000Hz/532Hz 2=1000Hz/116Hz ... */
#define BMI088_GYRO_SOFTRESET   0x14    /* 写 0xB6 软复位 */

/* ---------------- 常用配置值 ---------------- */
#define BMI088_SOFTRESET_CMD    0xB6

/* ACC_CONF：acc_bwp=0x0A(正常滤波，不过采样) + acc_odr=0x08(100Hz) */
#define BMI088_ACC_CONF_100HZ   0xA8

/* ACC_RANGE */
#define BMI088_ACC_RANGE_3G     0x00
#define BMI088_ACC_RANGE_6G     0x01
#define BMI088_ACC_RANGE_12G    0x02
#define BMI088_ACC_RANGE_24G    0x03

/* GYRO_RANGE */
#define BMI088_GYRO_RANGE_2000  0x00
#define BMI088_GYRO_RANGE_1000  0x01
#define BMI088_GYRO_RANGE_500   0x02
#define BMI088_GYRO_RANGE_250   0x03
#define BMI088_GYRO_RANGE_125   0x04

/* GYRO_BANDWIDTH */
#define BMI088_GYRO_BW_2000_532 0x00
#define BMI088_GYRO_BW_2000_230 0x01
#define BMI088_GYRO_BW_1000_116 0x02
#define BMI088_GYRO_BW_400_47   0x03
#define BMI088_GYRO_BW_200_23   0x04
#define BMI088_GYRO_BW_100_12   0x05

#endif

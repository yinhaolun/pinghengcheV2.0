#include "Control.h"
#include "BMI088.h"
#include "Motor.h"
#include "Encoder.h"
#include <math.h>
#include "usonic.h"

int16_t AX, AY, AZ, GX, GY, GZ;
uint8_t KeyNum;

volatile uint8_t RunFlag;
float AngleAcc,AngleGyro,Angle;

int16_t LeftPWM,RightPWM,AvePWM,DifPWM;
float AveSpeed,DifSpeed,LeftSpeed,RightSpeed;

PID_t AnglePID = {
    .Kp = 4,
    .Ki = 0.25,
    .Kd = 30,

    .Outoffset = 38,

    .OutMax = 100,
    .OutMin = -100,

    .ErrorIntMax = 600,
    .ErrorIntMin = -600,

    .ErrorDeadBand = 0.2f,
    .IErrorMax = 8.0f,
    .IOutMax = 40.0f,
  };

PID_t SpeedPID = {
    .Kp = 1,
    .Ki = 0.01,
    .Kd = 0,

    .OutMax = 8,
    .OutMin = -8,

    .ErrorIntMax = 150,
    .ErrorIntMin = -150,
  };

PID_t TurnPID = {
    .Kp = 0,
    .Ki = 0,
    .Kd = 0,

    .OutMax = 50,
    .OutMin = -50,

    .ErrorIntMax = 20,
    .ErrorIntMin = -20,
  };

void Control_5ms (void) {
    BMI088_GetData(&AX, &AY, &AZ, &GX, &GY, &GZ);
    GX -= 7.2;
    GY -= 5;

    //float ax = BMI088_AccelToMg(AX) / 1000.0f;
    float ay = BMI088_AccelToMg(AY) / 1000.0f;
    float az = BMI088_AccelToMg(AZ) / 1000.0f;
    float gx = BMI088_GyroToDps(GX);

    AngleAcc = atan2f(ay, az) * 57.29578f;
    AngleAcc += 1.5;

    AngleGyro = Angle + gx * 0.005f;              /* dt = 5ms */

    Angle = 0.99f * AngleGyro + 0.01f * AngleAcc;

    if (Angle > 50 || Angle < -50)
    {
        RunFlag = 0;
    }
    if (RunFlag)
    {
        AnglePID.Actual = Angle;
        PID_Update(&AnglePID);
        AvePWM = AnglePID.Out;

        LeftPWM = AvePWM + DifPWM / 2;
        RightPWM = AvePWM - DifPWM / 2;

        if (LeftPWM > 100) {LeftPWM = 100;} else if (LeftPWM < -100) {LeftPWM = -100;}
        if (RightPWM > 100) {RightPWM = 100;} else if (RightPWM < -100) {RightPWM = -100;}

        MotorA_SetPWM(-LeftPWM);
        MotorB_SetPWM(RightPWM);
    }
    else
    {
        MotorA_SetPWM(0);
        MotorB_SetPWM(0);
    }
    Ultrasonic_Tick();
}

void Control_40ms (void) {
    LeftSpeed = Encoder_Get(1) / 44.0 / 0.04 / 10;
    RightSpeed = Encoder_Get(2) / 44.0 / 0.04 / 10;

    AveSpeed = (LeftSpeed + RightSpeed) / 2.0;
    DifSpeed = LeftSpeed - RightSpeed;

    if (RunFlag)
    {
        SpeedPID.Actual = AveSpeed;
        PID_Update(&SpeedPID);
        AnglePID.Target = SpeedPID.Out;

        TurnPID.Actual = DifSpeed;
        PID_Update(&TurnPID);
        DifPWM = TurnPID.Out;
    }
}




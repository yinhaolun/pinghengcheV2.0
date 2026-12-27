#include "PID.h"
#include <math.h>

void PID_Init(PID_t *p)
{
    p->Target = 0;
    p->Actual = 0;
    p->Actual1 = 0;
    p->Out = 0;
    p->Error0 = 0;
    p->Error1 = 0;
    p->ErrorInt = 0;
}

void PID_Update(PID_t *p)
{
    float e = p->Target - p->Actual;

    /* ---------- 输入死区 ---------- */
    if (p->ErrorDeadBand > 0.0f && fabsf(e) < p->ErrorDeadBand)
        e = 0.0f;

    p->Error1 = p->Error0;
    p->Error0 = e;

    /* ---------- 积分 ---------- */
    if (p->Ki != 0.0f)
    {
        int integrate = 1;

        if (p->IErrorMax > 0.0f && fabsf(e) > p->IErrorMax)
            integrate = 0;                 /* 大误差不积分 */

        if (integrate)
        {
            p->ErrorInt += e;

            if (p->IOutMax > 0.0f)
            {                              /* 按“输出量”限幅 */
                float imax = p->IOutMax / fabsf(p->Ki);
                if (p->ErrorInt >  imax) p->ErrorInt =  imax;
                if (p->ErrorInt < -imax) p->ErrorInt = -imax;
            }
            else                           /* 其它环沿用旧限幅 */
            {
                if (p->ErrorInt > p->ErrorIntMax) p->ErrorInt = p->ErrorIntMax;
                if (p->ErrorInt < p->ErrorIntMin) p->ErrorInt = p->ErrorIntMin;
            }

            /* 条件积分：加了这一拍会让输出更深地饱和 → 撤回去 */
            float out_try = p->Kp * e + p->Ki * p->ErrorInt
                            - p->Kd * (p->Actual - p->Actual1);
            if (out_try > p->OutMax && e > 0.0f)  p->ErrorInt -= e;
            if (out_try < p->OutMin && e < 0.0f)  p->ErrorInt -= e;
        }
    }
    else
    {
        p->ErrorInt = 0.0f;
    }

    p->Out = p->Kp * e + p->Ki * p->ErrorInt
           - p->Kd * (p->Actual - p->Actual1);

    if (p->Out > 0.0f) p->Out += p->Outoffset;
    if (p->Out < 0.0f) p->Out -= p->Outoffset;

    if (p->Out > p->OutMax) p->Out = p->OutMax;
    if (p->Out < p->OutMin) p->Out = p->OutMin;

    p->Actual1 = p->Actual;
}
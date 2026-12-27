#include "display.h"
#include "OLED.h"
#include "Control.h"
#include "usonic.h"

void Display_OLED (void) {
    OLED_Clear();
    OLED_Printf(0, 0, OLED_6X8, "  Angle");
    OLED_Printf(0, 8, OLED_6X8, "P:%05.2f", AnglePID.Kp);
    OLED_Printf(0, 16, OLED_6X8, "I:%05.2f", AnglePID.Ki);
    OLED_Printf(0, 24, OLED_6X8, "D:%05.2f", AnglePID.Kd);
    OLED_Printf(0, 32, OLED_6X8, "T:%+05.1f", AnglePID.Target);
    OLED_Printf(0, 40, OLED_6X8, "A:%+05.1f", Angle);
    OLED_Printf(0, 48, OLED_6X8, "O:%+05.0f", AnglePID.Out);
    OLED_Printf(0, 56, OLED_6X8, "GX:%+05d", GX);
    //OLED_Printf(0, 56, OLED_6X8, "AY%+05d AZ%+05d", AY, AZ);
    OLED_Printf(56, 56, OLED_6X8, "Offset:%02.0f", AnglePID.Outoffset);
    OLED_Printf(50, 0, OLED_6X8, "Speed");
    OLED_Printf(50, 8, OLED_6X8, "%05.2f", SpeedPID.Kp);
    OLED_Printf(50, 16, OLED_6X8, "%05.2f", SpeedPID.Ki);
    OLED_Printf(50, 24, OLED_6X8, "%05.2f", SpeedPID.Kd);
    OLED_Printf(50, 32, OLED_6X8, "%+05.1f", SpeedPID.Target);
    OLED_Printf(50, 40, OLED_6X8, "%+05.1f", AveSpeed);
    OLED_Printf(50, 48, OLED_6X8, "%+05.0f", SpeedPID.Out);
    OLED_Printf(88, 0, OLED_6X8, "Turn");
    OLED_Printf(88, 8, OLED_6X8, "%05.2f", TurnPID.Kp);
    OLED_Printf(88, 16, OLED_6X8, "%05.2f", TurnPID.Ki);
    OLED_Printf(88, 24, OLED_6X8, "%05.2f", TurnPID.Kd);
    OLED_Printf(88, 32, OLED_6X8, "%+05.1f", TurnPID.Target);
    OLED_Printf(88, 40, OLED_6X8, "%+05.1f", DifSpeed);
    OLED_Printf(88, 48, OLED_6X8, "%+05.0f", TurnPID.Out);
    OLED_Printf(104, 56, OLED_6X8, "%3lu", (unsigned long)Ultrasonic_GetDistanceCm());
    OLED_Update();
}
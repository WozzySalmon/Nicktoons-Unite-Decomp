// Unit 0x7F2AA200-0x7F2AA514 (was toshi/TInputDeviceMouse.cpp): TInputDeviceMouse
// (include/toshi/TInputDeviceMouse.h), as in OpenBarnyard. Its constructor
// isn't in the game: nothing makes a mouse, so the linker left it out.

#include <new>
#include "toshi/TInputDeviceMouse.h"

TDEFINE_CLASS_NORUNTIME(TInputDeviceMouse, TInputDevice, 0x10000, 1);

TInputDeviceMouse::~TInputDeviceMouse()
{
}

TBOOL TInputDeviceMouse::GetDoodadProperties(Doodad a_iDoodad, DoodadProperties &a_rProperties) const
{
    if (a_iDoodad < 0x30000 || AXIS_WHEEL < a_iDoodad)
        return TFALSE;

    if (a_iDoodad == AXIS_CURSOR) {
        a_rProperties.m_iNumAxes = 2;
        a_rProperties.m_bFlag = TFALSE;
    } else if (a_iDoodad == AXIS_WHEEL) {
        a_rProperties.m_iNumAxes = 1;
        a_rProperties.m_bFlag = TFALSE;
    } else {
        a_rProperties.m_iNumAxes = 0;
        a_rProperties.m_bFlag = TFALSE;
    }

    return TTRUE;
}

const TCHAR *TInputDeviceMouse::GetButtonFromDoodad(Doodad a_iDoodad) const
{
    switch (a_iDoodad) {
    case BUTTON_1:
        return "BUTTON_1";
    case BUTTON_2:
        return "BUTTON_2";
    case BUTTON_3:
        return "BUTTON_3";
    case BUTTON_4:
        return "BUTTON_4";
    case BUTTON_5:
        return "BUTTON_5";
    case BUTTON_6:
        return "BUTTON_6";
    case BUTTON_7:
        return "BUTTON_7";
    case BUTTON_8:
        return "BUTTON_8";
    case BUTTON_WHEEL_FORWARD:
        return "BUTTON_WHEEL_FORWARD";
    case BUTTON_WHEEL_BACKWARD:
        return "BUTTON_WHEEL_BACKWARD";
    case AXIS_CURSOR:
        return "AXIS_CURSOR";
    case AXIS_WHEEL:
        return "AXIS_WHEEL";
    default:
        return "UNKNOWN";
    }
}

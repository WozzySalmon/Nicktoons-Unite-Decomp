#ifndef TOSHI_TINPUTDEVICEMOUSE_H
#define TOSHI_TINPUTDEVICEMOUSE_H

#include "toshi/TInputInterface.h"

// The base of the mice (0x40 bytes, no data of its own), as in OpenBarnyard.
// The code is in src/toshi/TInputDeviceMouse.cpp.
class TInputDeviceMouse : public TInputDevice {
    TDECLARE_CLASS();

public:
    enum {
        BUTTON_1 = 0x30001,
        BUTTON_2 = 0x30002,
        BUTTON_3 = 0x30003,
        BUTTON_4 = 0x30004,
        BUTTON_5 = 0x30005,
        BUTTON_6 = 0x30006,
        BUTTON_7 = 0x30007,
        BUTTON_8 = 0x30008,
        BUTTON_WHEEL_FORWARD = 0x30009,
        BUTTON_WHEEL_BACKWARD = 0x3000A,
        AXIS_CURSOR = 0x3000B,
        AXIS_WHEEL = 0x3000C
    };

    TInputDeviceMouse();
    virtual ~TInputDeviceMouse();

    virtual TBOOL GetDoodadProperties(Doodad a_iDoodad, DoodadProperties &a_rProperties) const;
    virtual const TCHAR *GetButtonFromDoodad(Doodad a_iDoodad) const;
};

#endif

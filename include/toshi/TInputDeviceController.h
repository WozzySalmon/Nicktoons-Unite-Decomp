#ifndef TOSHI_TINPUTDEVICECONTROLLER_H
#define TOSHI_TINPUTDEVICECONTROLLER_H

#include "toshi/TInputInterface.h"
#include "toshi/TVector2.h"

// The base of the game pads (0x58 bytes), as in OpenBarnyard: it adds the
// sticks' virtual buttons and the d-pad's virtual stick. The code is in
// src/toshi/TInputDeviceController.cpp.
class TInputDeviceController : public TInputDevice {
    TDECLARE_CLASS();

public:
    static const TUINT NUM_BUTTONS = 8;

    enum {
        BUTTON_DPAD_UP = 0x10001,
        BUTTON_DPAD_RIGHT = 0x10002,
        BUTTON_DPAD_DOWN = 0x10003,
        BUTTON_DPAD_LEFT = 0x10004,
        BUTTON_SELECT = 0x10005,
        BUTTON_START = 0x10006,
        BUTTON_STICK_LEFT = 0x10007,
        BUTTON_STICK_RIGHT = 0x10008,
        BUTTON_CONTEXT_1 = 0x10009,
        BUTTON_CONTEXT_2 = 0x1000a,
        BUTTON_CONTEXT_3 = 0x1000b,
        BUTTON_CONTEXT_4 = 0x1000c,
        BUTTON_SHOULDER_LEFT_1 = 0x1000d,
        BUTTON_SHOULDER_LEFT_2 = 0x1000e,
        BUTTON_SHOULDER_RIGHT_1 = 0x1000f,
        BUTTON_SHOULDER_RIGHT_2 = 0x10010,
        VIRTBTN_STICK_LEFT_UP = 0x10011,
        VIRTBTN_STICK_LEFT_RIGHT = 0x10012,
        VIRTBTN_STICK_LEFT_DOWN = 0x10013,
        VIRTBTN_STICK_LEFT_LEFT = 0x10014,
        VIRTBTN_STICK_RIGHT_UP = 0x10015,
        VIRTBTN_STICK_RIGHT_RIGHT = 0x10016,
        VIRTBTN_STICK_RIGHT_DOWN = 0x10017,
        VIRTBTN_STICK_RIGHT_LEFT = 0x10018,
        STICK_LEFT = 0x10019,
        STICK_RIGHT = 0x1001a,
        VIRTSTK_DPAD = 0x1001b
    };

    enum VIBRATION_ACTUATOR {
        VIBRATION_ACTUATOR_0,
        VIBRATION_ACTUATOR_1
    };

    TInputDeviceController();
    virtual ~TInputDeviceController();

    virtual TBOOL GetDoodadProperties(Doodad a_iDoodad, DoodadProperties &a_rProperties) const;
    virtual const TCHAR *GetButtonFromDoodad(Doodad a_iDoodad) const;
    virtual TBOOL IsDown(Doodad a_iDoodad) const;

    // OpenBarnyard's names for these two slots; this game's code doesn't
    // confirm them (the base ones are empty, and no caller shows
    // SetVibration's arguments), so they keep their addresses' names.
    virtual void SetVibration(VIBRATION_ACTUATOR a_eActuator, TFLOAT a_fValue, TBOOL a_bUnknown)
        __asm__("fn_7F2A9288");
    virtual TBOOL WasDown(Doodad a_iDoodad) const;
    virtual TINT GetPortIndex() = 0;
    virtual TBOOL Unknown2() __asm__("fn_7F2A928C");
    virtual TINT ProcessVirtualButtons(EventEmitter &a_rEmitter, TFLOAT a_fDeltaTime);

    void UpdateVirtualButtons();

    TBOOL *m_CurrentState; // 0x40
    TBOOL *m_OldState;     // 0x44
    TVector2 m_vMag;       // 0x48: the d-pad as a stick (OpenBarnyard's m_fMag1/2)
    TVector2 m_vOldMag;    // 0x50
};

// Inline, emitted after TInputDeviceController.cpp's static initialiser.
inline void TInputDeviceController::SetVibration(VIBRATION_ACTUATOR a_eActuator, TFLOAT a_fValue, TBOOL a_bUnknown)
{
}

inline TBOOL TInputDeviceController::Unknown2()
{
    return TTRUE;
}

#endif

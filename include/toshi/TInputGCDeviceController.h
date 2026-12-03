#ifndef TOSHI_TINPUTGCDEVICECONTROLLER_H
#define TOSHI_TINPUTGCDEVICECONTROLLER_H

#include "toshi/TInputDeviceController.h"
#include "dolphin/pad.h"

// The GameCube pad (0x98 bytes), on Nintendo's PAD library. No other Toshi
// decomp has it: the names are guesses from the code, which is in
// src/toshi/TInputGCDeviceController.cpp. All pads are read at once
// (ReadPads, from TInputInterface::ProcessEvents) into ms_aPadStatus; each
// pad's Update copies its port's status, and the ports found without a pad
// are reset after the update (ResetPads).
class TInputGCDeviceController : public TInputDeviceController {
    TDECLARE_CLASS();

public:
    // Something that is given to the pad's motor (fn_7F2AB9C8): only the
    // command at 0x4 is read (0 rumble, 1 stop, 2 stop hard).
    struct MotorCommand {
        enum {
            COMMAND_RUMBLE,
            COMMAND_STOP,
            COMMAND_STOP_HARD
        };

        union {
            TINT m_iUnk0;   // 0x0
            TFLOAT m_fTime; // the time of a step of the GUI's rumble (game/Unk7F2ABEBC.cpp)
        };
        TUINT m_uiCommand;  // 0x4 (unsigned: the switch tests 0 as `< 1`)
    };

    TInputGCDeviceController();
    virtual ~TInputGCDeviceController();

    virtual TBOOL Acquire();
    virtual TBOOL Unacquire();
    virtual void Release() {}
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual TINT ProcessEvents(EventEmitter &a_rEmitter, TFLOAT a_fDeltaTime);
    virtual TINT GetButtonCount() const { return 12; }
    virtual TINT GetAxisCount() const { return 4; }
    virtual TBOOL IsForceFeedbackDevice() { return TTRUE; }
    virtual TBOOL IsDown(Doodad a_iDoodad) const;
    virtual TINT GetAxisInt(Doodad a_iDoodad, TINT a_iAxis) const;
    virtual TFLOAT GetAxisFloat(Doodad a_iDoodad, TINT a_iAxis) const;
    // SetVibration and Unknown2 keep their addresses' names, as the base's
    // (include/toshi/TInputDeviceController.h).
    virtual void SetVibration(VIBRATION_ACTUATOR a_eActuator, TFLOAT a_fValue, TBOOL a_bUnknown)
        __asm__("fn_7F2AB97C");
    virtual TBOOL WasDown(Doodad a_iDoodad) const;
    virtual TINT GetPortIndex() { return m_iPort; }
    virtual TBOOL Unknown2() __asm__("fn_7F2ABB70");
    virtual TBOOL IsEnabled() const;
    virtual void SetMotor(const MotorCommand &a_rCommand) __asm__("fn_7F2AB9C8");

    TBOOL Initialise(TINT a_iPort);
    TBOOL Deinitialise();
    void StopMotorHard();

    static void ReadPads();
    static void ResetPads();

protected:
    static TFLOAT NormaliseStick(TINT8 a_iValue);
    static TFLOAT NormaliseSubStick(TINT8 a_iValue);

    Doodad GetDoodadFromButton(TINT a_iButton) const;
    TINT GetButtonMask(Doodad a_iDoodad) const;

public:
    static PADStatus ms_aPadStatus[PAD_MAX_CONTROLLERS];
    static TUINT ms_uiResetMask;

    TINT m_iPort;            // 0x58
    TUINT m_uiButtons;       // 0x5C
    TUINT m_uiOldButtons;    // 0x60
    TUINT m_uiPressed;       // 0x64
    TUINT m_uiReleased;      // 0x68
    TFLOAT m_fStickX;        // 0x6C
    TFLOAT m_fStickY;        // 0x70
    TFLOAT m_fSubStickX;     // 0x74
    TFLOAT m_fSubStickY;     // 0x78
    PADStatus m_oStatus;     // 0x7C
    PADStatus m_oOldStatus;  // 0x88
    TFLOAT m_fUnk94;         // 0x94
};

// Inline, emitted after TInputGCDeviceController.cpp's static initialiser
// (after the inline functions in the class).
inline TBOOL TInputGCDeviceController::Unknown2()
{
    return ms_aPadStatus[m_iPort].err == PAD_ERR_NONE;
}

inline TBOOL TInputGCDeviceController::IsEnabled() const
{
    return ms_aPadStatus[m_iPort].err == PAD_ERR_NONE;
}

#endif

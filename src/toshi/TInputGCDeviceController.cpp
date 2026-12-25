// Unit 0x7F2AAF18-0x7F2ABC10 (was toshi/TInputGCDeviceController.cpp): TInputGCDeviceController
// (include/toshi/TInputGCDeviceController.h), the GameCube pad.

#include <new>
#include "toshi/TInputGCDeviceController.h"

template <class T>
static inline const T &TMin(const T &a_rA, const T &a_rB)
{
    const T *p = &a_rA;
    if (a_rA > a_rB)
        p = &a_rB;
    return *p;
}

template <class T>
static inline const T &TMax(const T &a_rA, const T &a_rB)
{
    const T *p = &a_rA;
    if (a_rA < a_rB)
        p = &a_rB;
    return *p;
}

TDEFINE_CLASS(TInputGCDeviceController, TInputDeviceController, 0x10000, 4);

PADStatus TInputGCDeviceController::ms_aPadStatus[PAD_MAX_CONTROLLERS];
TUINT TInputGCDeviceController::ms_uiResetMask = 0;

TInputGCDeviceController::TInputGCDeviceController()
{
    m_fUnk94 = 0.0f;
}

TInputGCDeviceController::~TInputGCDeviceController()
{
    Deinitialise();
}

TBOOL TInputGCDeviceController::Initialise(TINT a_iPort)
{
    m_uiPressed = 0;
    m_fSubStickY = 0.0f;
    m_oStatus.button = 0;
    m_uiButtons = 0;
    m_fSubStickX = 0.0f;
    m_oStatus.stickY = 0;
    m_uiOldButtons = 0;
    m_iPort = a_iPort;
    m_fStickY = 0.0f;
    m_fStickX = 0.0f;
    m_oStatus.substickX = 0;
    m_oStatus.triggerRight = 0;
    m_oStatus.stickX = 0;
    m_oStatus.triggerLeft = 0;
    m_oStatus.analogB = 0;
    m_uiReleased = 0;
    m_oStatus.analogA = 0;
    m_oStatus.err = PAD_ERR_NO_CONTROLLER;
    m_oOldStatus = m_oStatus;
    return TTRUE;
}

TBOOL TInputGCDeviceController::Deinitialise()
{
    PADControlMotor(m_iPort, PAD_MOTOR_STOP);
    return TTRUE;
}

TBOOL TInputGCDeviceController::Acquire()
{
    m_bIsAcquired = TTRUE;
    return TTRUE;
}

TBOOL TInputGCDeviceController::Unacquire()
{
    m_bIsAcquired = TFALSE;
    return TTRUE;
}

TBOOL TInputGCDeviceController::IsDown(Doodad a_iDoodad) const
{
    TINT iButton = GetButtonMask(a_iDoodad);
    if (iButton >= 0)
        return (m_uiButtons & iButton) != 0;

    return TInputDeviceController::IsDown(a_iDoodad);
}

TBOOL TInputGCDeviceController::WasDown(Doodad a_iDoodad) const
{
    TINT iButton = GetButtonMask(a_iDoodad);
    if (iButton >= 0)
        return (m_uiOldButtons & iButton) != 0;

    return TInputDeviceController::WasDown(a_iDoodad);
}

TINT TInputGCDeviceController::GetAxisInt(Doodad a_iDoodad, TINT a_iAxis) const
{
    return 0;
}

TFLOAT TInputGCDeviceController::GetAxisFloat(Doodad a_iDoodad, TINT a_iAxis) const
{
    if (a_iDoodad == STICK_LEFT) {
        if (a_iAxis == 0)
            return m_fStickX;
        if (a_iAxis == 1)
            return m_fStickY;
    }

    if (a_iDoodad == STICK_RIGHT) {
        if (a_iAxis == 0)
            return m_fSubStickX;
        if (a_iAxis == 1)
            return m_fSubStickY;
    }

    return 0.0f;
}

// The stick's dead zone is 30 and its end 90 (the C stick's 60 and 100):
// both give 0 to 1 either way.
TFLOAT TInputGCDeviceController::NormaliseStick(TINT8 a_iValue)
{
    if (a_iValue >= 0) {
        a_iValue = TMax(a_iValue, (TINT8)30);
        a_iValue = TMin(a_iValue, (TINT8)90) - 30;
    } else {
        a_iValue = TMin(a_iValue, (TINT8)-30);
        a_iValue = TMax(a_iValue, (TINT8)-90) + 30;
    }

    return a_iValue * (1.0f / 60.0f);
}

TFLOAT TInputGCDeviceController::NormaliseSubStick(TINT8 a_iValue)
{
    if (a_iValue >= 0) {
        a_iValue = TMax(a_iValue, (TINT8)60);
        a_iValue = TMin(a_iValue, (TINT8)100) - 60;
    } else {
        a_iValue = TMin(a_iValue, (TINT8)-60);
        a_iValue = TMax(a_iValue, (TINT8)-100) + 60;
    }

    return a_iValue * (1.0f / 40.0f);
}

void TInputGCDeviceController::Update(TFLOAT a_fDeltaTime)
{
    m_oOldStatus = m_oStatus;

    TINT8 iError = ms_aPadStatus[m_iPort].err;
    switch (iError) {
    case PAD_ERR_NO_CONTROLLER:
        ms_uiResetMask |= PAD_CHAN0_BIT >> m_iPort;
        if (m_oOldStatus.err != PAD_ERR_NO_CONTROLLER) {
            TInputInterface::DeviceStatusEvent oEvent(this, TInputInterface::DEVICESTATUS_DISCONNECTED);
            m_pInputInterface->m_DeviceStatusEmitter.Throw(oEvent);
        }
        m_oStatus.err = iError;
        break;
    case PAD_ERR_NOT_READY:
    case PAD_ERR_TRANSFER:
        m_oStatus = m_oOldStatus;
        break;
    default:
        if (m_oOldStatus.err == PAD_ERR_NO_CONTROLLER) {
            TInputInterface::DeviceStatusEvent oEvent(this, TInputInterface::DEVICESTATUS_CONNECTED);
            m_pInputInterface->m_DeviceStatusEmitter.Throw(oEvent);
        }
        m_oStatus = ms_aPadStatus[m_iPort];
        break;
    }

    m_uiOldButtons = m_uiButtons;
    m_fStickX = NormaliseStick(m_oStatus.stickX);
    m_fStickY = -NormaliseStick(m_oStatus.stickY);
    m_fSubStickX = NormaliseSubStick(m_oStatus.substickX);
    m_fSubStickY = -NormaliseSubStick(m_oStatus.substickY);
    m_uiButtons = m_oStatus.button;

    TUINT uiChanged = m_uiButtons ^ m_uiOldButtons;
    m_uiReleased = uiChanged & ~m_uiButtons;
    m_uiPressed = uiChanged & m_uiButtons;

    UpdateVirtualButtons();
}

TINT TInputGCDeviceController::ProcessEvents(EventEmitter &a_rEmitter, TFLOAT a_fDeltaTime)
{
    TINT iNumEvents = ProcessVirtualButtons(a_rEmitter, a_fDeltaTime);
    iNumEvents += ProcessRepeats(a_rEmitter, a_fDeltaTime);

    for (TINT i = 0; i < 16; i++) {
        TUINT uiButton = 1 << i;
        if (m_uiPressed & uiButton) {
            a_rEmitter.Throw(TInputInterface::InputEvent(this, GetDoodadFromButton(uiButton), TInputInterface::EVENT_TYPE_GONE_DOWN));
            iNumEvents++;
        } else if (m_uiReleased & uiButton) {
            a_rEmitter.Throw(TInputInterface::InputEvent(this, GetDoodadFromButton(uiButton), TInputInterface::EVENT_TYPE_GONE_UP));
            iNumEvents++;
        }
    }

    a_rEmitter.Throw(TInputInterface::InputEvent(this, STICK_LEFT, TInputInterface::EVENT_TYPE_VIRTUAL, m_fStickX, m_fStickY));
    iNumEvents++;
    a_rEmitter.Throw(TInputInterface::InputEvent(this, STICK_RIGHT, TInputInterface::EVENT_TYPE_VIRTUAL, m_fSubStickX, m_fSubStickY));
    iNumEvents++;

    return iNumEvents;
}

TInputDevice::Doodad TInputGCDeviceController::GetDoodadFromButton(TINT a_iButton) const
{
    switch (a_iButton) {
    case PAD_BUTTON_Y:
        return BUTTON_CONTEXT_1;
    case PAD_BUTTON_B:
        return BUTTON_CONTEXT_2;
    case PAD_BUTTON_A:
        return BUTTON_CONTEXT_3;
    case PAD_BUTTON_X:
        return BUTTON_CONTEXT_4;
    case PAD_TRIGGER_L:
        return BUTTON_SHOULDER_LEFT_1;
    case PAD_TRIGGER_R:
        return BUTTON_SHOULDER_RIGHT_1;
    case PAD_TRIGGER_Z:
        return BUTTON_SHOULDER_RIGHT_2;
    case PAD_BUTTON_START:
        return BUTTON_START;
    case PAD_BUTTON_UP:
        return BUTTON_DPAD_UP;
    case PAD_BUTTON_RIGHT:
        return BUTTON_DPAD_RIGHT;
    case PAD_BUTTON_DOWN:
        return BUTTON_DPAD_DOWN;
    case PAD_BUTTON_LEFT:
        return BUTTON_DPAD_LEFT;
    default:
        return 0;
    }
}

TINT TInputGCDeviceController::GetButtonMask(Doodad a_iDoodad) const
{
    switch (a_iDoodad) {
    case BUTTON_CONTEXT_1:
        return PAD_BUTTON_Y;
    case BUTTON_CONTEXT_2:
        return PAD_BUTTON_B;
    case BUTTON_CONTEXT_3:
        return PAD_BUTTON_A;
    case BUTTON_CONTEXT_4:
        return PAD_BUTTON_X;
    case BUTTON_SHOULDER_LEFT_1:
        return PAD_TRIGGER_L;
    case BUTTON_SHOULDER_RIGHT_1:
        return PAD_TRIGGER_R;
    case BUTTON_SHOULDER_RIGHT_2:
        return PAD_TRIGGER_Z;
    case BUTTON_START:
        return PAD_BUTTON_START;
    case BUTTON_DPAD_UP:
        return PAD_BUTTON_UP;
    case BUTTON_DPAD_RIGHT:
        return PAD_BUTTON_RIGHT;
    case BUTTON_DPAD_DOWN:
        return PAD_BUTTON_DOWN;
    case BUTTON_DPAD_LEFT:
        return PAD_BUTTON_LEFT;
    default:
        return -1;
    }
}

void TInputGCDeviceController::SetVibration(VIBRATION_ACTUATOR a_eActuator, TFLOAT a_fValue, TBOOL a_bUnknown)
{
    if (a_fValue > 0.0f)
        PADControlMotor(m_iPort, PAD_MOTOR_RUMBLE);
    else
        PADControlMotor(m_iPort, PAD_MOTOR_STOP);
}

void TInputGCDeviceController::SetMotor(const MotorCommand &a_rCommand)
{
    switch (a_rCommand.m_uiCommand) {
    case MotorCommand::COMMAND_RUMBLE:
        PADControlMotor(m_iPort, PAD_MOTOR_RUMBLE);
        break;
    case MotorCommand::COMMAND_STOP:
        PADControlMotor(m_iPort, PAD_MOTOR_STOP);
        break;
    case MotorCommand::COMMAND_STOP_HARD:
        PADControlMotor(m_iPort, PAD_MOTOR_STOP_HARD);
        break;
    }
}

void TInputGCDeviceController::StopMotorHard()
{
    PADControlMotor(m_iPort, PAD_MOTOR_STOP_HARD);
}

void TInputGCDeviceController::ReadPads()
{
    PADRead(ms_aPadStatus);
}

void TInputGCDeviceController::ResetPads()
{
    if (ms_uiResetMask != 0)
        PADReset(ms_uiResetMask);
    ms_uiResetMask = 0;
}

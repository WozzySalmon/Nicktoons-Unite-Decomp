// Unit 0x7F2A872C-0x7F2A92EC (was game/Unk7F2A872C.cpp):
// TInputDeviceController (include/toshi/TInputDeviceController.h), as in
// OpenBarnyard.

#include <new>
#include "toshi/TInputDeviceController.h"

TDEFINE_CLASS_NORUNTIME(TInputDeviceController, TInputDevice, 0x10000, 1);

TInputDeviceController::TInputDeviceController()
{
    m_CurrentState = new TBOOL[NUM_BUTTONS];
    m_OldState = new TBOOL[NUM_BUTTONS];
    for (TINT i = 0; i < NUM_BUTTONS; i++) {
        m_CurrentState[i] = TFALSE;
        m_OldState[i] = TFALSE;
    }
}

TInputDeviceController::~TInputDeviceController()
{
    delete[] m_CurrentState;
    delete[] m_OldState;
}

TBOOL TInputDeviceController::GetDoodadProperties(Doodad a_iDoodad, DoodadProperties &a_rProperties) const
{
    if (a_iDoodad < 0x10000 || VIRTSTK_DPAD < a_iDoodad)
        return TFALSE;

    if (a_iDoodad == STICK_LEFT || a_iDoodad == STICK_RIGHT || a_iDoodad == VIRTSTK_DPAD) {
        a_rProperties.m_iNumAxes = 2;
        a_rProperties.m_bFlag = TTRUE;
    } else {
        a_rProperties.m_iNumAxes = 0;
        a_rProperties.m_bFlag = TFALSE;
    }

    return TTRUE;
}

TBOOL TInputDeviceController::IsDown(Doodad a_iDoodad) const
{
    switch (a_iDoodad) {
    case VIRTBTN_STICK_LEFT_UP:
        return m_CurrentState[0];
    case VIRTBTN_STICK_LEFT_RIGHT:
        return m_CurrentState[1];
    case VIRTBTN_STICK_LEFT_DOWN:
        return m_CurrentState[2];
    case VIRTBTN_STICK_LEFT_LEFT:
        return m_CurrentState[3];
    case VIRTBTN_STICK_RIGHT_UP:
        return m_CurrentState[4];
    case VIRTBTN_STICK_RIGHT_RIGHT:
        return m_CurrentState[5];
    case VIRTBTN_STICK_RIGHT_DOWN:
        return m_CurrentState[6];
    case VIRTBTN_STICK_RIGHT_LEFT:
        return m_CurrentState[7];
    default:
        return TFALSE;
    }
}

TBOOL TInputDeviceController::WasDown(Doodad a_iDoodad) const
{
    switch (a_iDoodad) {
    case VIRTBTN_STICK_LEFT_UP:
        return m_OldState[0];
    case VIRTBTN_STICK_LEFT_RIGHT:
        return m_OldState[1];
    case VIRTBTN_STICK_LEFT_DOWN:
        return m_OldState[2];
    case VIRTBTN_STICK_LEFT_LEFT:
        return m_OldState[3];
    case VIRTBTN_STICK_RIGHT_UP:
        return m_OldState[4];
    case VIRTBTN_STICK_RIGHT_RIGHT:
        return m_OldState[5];
    case VIRTBTN_STICK_RIGHT_DOWN:
        return m_OldState[6];
    case VIRTBTN_STICK_RIGHT_LEFT:
        return m_OldState[7];
    default:
        return TFALSE;
    }
}

void TInputDeviceController::UpdateVirtualButtons()
{
    TBOOL *pOldState = m_OldState;
    m_OldState = m_CurrentState;
    m_CurrentState = pOldState;

    TFLOAT afX[2];
    TFLOAT afY[2];
    afX[0] = GetAxisFloat(STICK_LEFT, 0);
    afY[0] = GetAxisFloat(STICK_LEFT, 1);
    afX[1] = GetAxisFloat(STICK_RIGHT, 0);
    afY[1] = GetAxisFloat(STICK_RIGHT, 1);

    for (TINT i = 0; i < 2; i++) {
        if (m_OldState[i * 4 + 3] == TFALSE && !(afX[i] >= -0.75f))
            m_CurrentState[i * 4 + 3] = TTRUE;
        else if (m_OldState[i * 4 + 3] == TTRUE && !(afX[i] <= -0.5f))
            m_CurrentState[i * 4 + 3] = TFALSE;
        else
            m_CurrentState[i * 4 + 3] = m_OldState[i * 4 + 3];

        if (m_OldState[i * 4 + 1] == TFALSE && !(afX[i] <= 0.75f))
            m_CurrentState[i * 4 + 1] = TTRUE;
        else if (m_OldState[i * 4 + 1] == TTRUE && !(afX[i] >= 0.5f))
            m_CurrentState[i * 4 + 1] = TFALSE;
        else
            m_CurrentState[i * 4 + 1] = m_OldState[i * 4 + 1];

        if (m_OldState[i * 4 + 0] == TFALSE && !(afY[i] >= -0.75f))
            m_CurrentState[i * 4 + 0] = TTRUE;
        else if (m_OldState[i * 4 + 0] == TTRUE && !(afY[i] <= -0.5f))
            m_CurrentState[i * 4 + 0] = TFALSE;
        else
            m_CurrentState[i * 4 + 0] = m_OldState[i * 4 + 0];

        if (m_OldState[i * 4 + 2] == TFALSE && !(afY[i] <= 0.75f))
            m_CurrentState[i * 4 + 2] = TTRUE;
        else if (m_OldState[i * 4 + 2] == TTRUE && !(afY[i] >= 0.5f))
            m_CurrentState[i * 4 + 2] = TFALSE;
        else
            m_CurrentState[i * 4 + 2] = m_OldState[i * 4 + 2];
    }

    // Copied as words: a float copy gives lfs/stfs.
    *(TUINT32 *)&m_vOldMag.x = *(TUINT32 *)&m_vMag.x;
    *(TUINT32 *)&m_vOldMag.y = *(TUINT32 *)&m_vMag.y;

    if (IsDown(BUTTON_DPAD_LEFT))
        m_vMag.x = -1.0f;
    else if (IsDown(BUTTON_DPAD_RIGHT))
        m_vMag.x = 1.0f;
    else
        m_vMag.x = 0.0f;

    if (IsDown(BUTTON_DPAD_UP))
        m_vMag.y = -1.0f;
    else if (IsDown(BUTTON_DPAD_DOWN))
        m_vMag.y = 1.0f;
    else
        m_vMag.y = 0.0f;
}

TINT TInputDeviceController::ProcessVirtualButtons(EventEmitter &a_rEmitter, TFLOAT a_fDeltaTime)
{
    TINT iNumProcessed = 0;

    Doodad iDoodad = VIRTBTN_STICK_LEFT_UP;
    for (TINT i = 0; i < 8; i++) {
        if (m_CurrentState[i] != m_OldState[i]) {
            a_rEmitter.Throw(TInputInterface::InputEvent(this, iDoodad,
                                                         m_CurrentState[i] == TTRUE
                                                             ? TInputInterface::EVENT_TYPE_GONE_DOWN
                                                             : TInputInterface::EVENT_TYPE_GONE_UP));
            iNumProcessed += 1;
        }
        iDoodad++;
    }

    a_rEmitter.Throw(TInputInterface::InputEvent(this, VIRTSTK_DPAD, TInputInterface::EVENT_TYPE_VIRTUAL,
                                                 m_vMag.x, m_vMag.y));
    return iNumProcessed + 1;
}

const TCHAR *TInputDeviceController::GetButtonFromDoodad(Doodad a_iDoodad) const
{
    switch (a_iDoodad) {
    case BUTTON_CONTEXT_1:
        return "BUTTON_CONTEXT_1";
    case BUTTON_CONTEXT_2:
        return "BUTTON_CONTEXT_2";
    case BUTTON_CONTEXT_3:
        return "BUTTON_CONTEXT_3";
    case BUTTON_CONTEXT_4:
        return "BUTTON_CONTEXT_4";
    case BUTTON_DPAD_UP:
        return "BUTTON_DPAD_UP";
    case BUTTON_DPAD_RIGHT:
        return "BUTTON_DPAD_RIGHT";
    case BUTTON_DPAD_DOWN:
        return "BUTTON_DPAD_DOWN";
    case BUTTON_DPAD_LEFT:
        return "BUTTON_DPAD_LEFT";
    case BUTTON_SELECT:
        return "BUTTON_SELECT";
    case BUTTON_SHOULDER_LEFT_1:
        return "BUTTON_SHOULDER_LEFT_1";
    case BUTTON_SHOULDER_LEFT_2:
        return "BUTTON_SHOULDER_LEFT_2";
    case BUTTON_SHOULDER_RIGHT_1:
        return "BUTTON_SHOULDER_RIGHT_1";
    case BUTTON_SHOULDER_RIGHT_2:
        return "BUTTON_SHOULDER_RIGHT_2";
    case BUTTON_START:
        return "BUTTON_START";
    case BUTTON_STICK_LEFT:
        return "BUTTON_STICK_LEFT";
    case BUTTON_STICK_RIGHT:
        return "BUTTON_STICK_RIGHT";
    case STICK_LEFT:
        return "STICK_LEFT";
    case VIRTBTN_STICK_LEFT_UP:
        return "VIRTBTN_STICK_LEFT_UP";
    case VIRTBTN_STICK_LEFT_RIGHT:
        return "VIRTBTN_STICK_LEFT_RIGHT";
    case VIRTBTN_STICK_LEFT_DOWN:
        return "VIRTBTN_STICK_LEFT_DOWN";
    case VIRTBTN_STICK_LEFT_LEFT:
        return "VIRTBTN_STICK_LEFT_LEFT";
    case STICK_RIGHT:
        return "STICK_RIGHT";
    case VIRTBTN_STICK_RIGHT_UP:
        return "VIRTBTN_STICK_RIGHT_UP";
    case VIRTBTN_STICK_RIGHT_RIGHT:
        return "VIRTBTN_STICK_RIGHT_RIGHT";
    case VIRTBTN_STICK_RIGHT_DOWN:
        return "VIRTBTN_STICK_RIGHT_DOWN";
    case VIRTBTN_STICK_RIGHT_LEFT:
        return "VIRTBTN_STICK_RIGHT_LEFT";
    case VIRTSTK_DPAD:
        return "VIRTSTK_DPAD";
    default:
        return "UNKNOWN";
    }
}

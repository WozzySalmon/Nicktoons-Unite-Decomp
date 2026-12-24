// Unit 0x7F2ABEBC-0x7F2AC190: TVibrator, the rumble of the GUI
// (include/game/AVibratorManager.h).

#include <new>
#include "game/AVibratorManager.h"
#include "game/T2GUIElement.h"
#include "toshi/T2GUITransform.h"
#include "toshi/TVector2.h"
#include "toshi/TMemory.h"
#include "game/T2GUIFont.h"
#include "game/T2GUIFontManager.h"
#include "toshi/TUnk7F26245C.h"
#include <string.h>
#include "toshi/TStringManager.h"
#include "game/T2GUIRenderer.h"

TVibrator::TVibrator()
{
    m_uiFlags = 0;
    m_pController = TNULL;
    m_pSteps = TNULL;
    m_iNumSteps = 0;
    m_iStep = 0;
    m_fTime = 0.0f;
}

TVibrator::~TVibrator()
{
}

TBOOL TVibrator::Create(TInputGCDeviceController *a_pController)
{
    m_uiFlags |= 1;
    m_pController = a_pController;
    return TTRUE;
}

void TVibrator::Destroy()
{
    Reset();
    m_pController = TNULL;
    m_uiFlags = 0;
}

void TVibrator::Reset()
{
    m_pSteps = TNULL;
    m_iNumSteps = 0;
    m_iStep = 0;
    if (m_pController)
        m_pController->StopMotorHard();
}

void TVibrator::Enable(TINT a_iEnable)
{
    if (a_iEnable) {
        m_uiFlags |= 1;
    } else {
        m_uiFlags &= ~1;
        Reset();
    }
}

void TVibrator::Update(TFLOAT a_fDeltaTime)
{
    if (m_pController && (m_uiFlags & 1) && !(m_uiFlags & 2) && m_iStep < m_iNumSteps) {
        m_fTime += a_fDeltaTime;
        TInputGCDeviceController::MotorCommand *pStep = m_pSteps + m_iStep;
        if (pStep) {
            if (pStep->m_fTime <= m_fTime) {
                do {
                    m_pController->SetMotor(*pStep);
                    m_iStep++;
                    if (m_iStep < m_iNumSteps) {
                        pStep++;
                    } else {
                        m_pSteps = TNULL;
                        m_iNumSteps = 0;
                        m_iStep = 0;
                        pStep = TNULL;
                    }
                    if (pStep == TNULL)
                        break;
                } while (pStep->m_fTime <= m_fTime);
            }
        }
    }
}

void TVibrator::Pause(TINT a_iPause)
{
    if (m_pController) {
        if (a_iPause) {
            m_uiFlags |= 2;
            m_pController->StopMotorHard();
        } else {
            m_uiFlags &= ~2;
            Update(0.0f);
        }
    }
}

TBOOL TVibrator::RunScript(TInputGCDeviceController::MotorCommand *a_pSteps, TINT a_iNumSteps)
{
    if (m_pController && m_iStep >= m_iNumSteps) {
        m_pSteps = a_pSteps;
        m_iStep = 0;
        m_iNumSteps = a_iNumSteps;
        m_fTime = 0.0f;
        return TTRUE;
    }
    return TFALSE;
}

// Unit 0x7F2ABEBC-0x7F2AC190: TUnk7F2ABEBCEntry, the rumble of the GUI
// (include/game/TUnk7F02FA7C.h).

#include <new>
#include "game/TUnk7F02FA7C.h"
#include "game/TUnkGUIElement.h"
#include "toshi/T2GUITransform.h"
#include "toshi/TVector2.h"
#include "toshi/TMemory.h"
#include "game/T2GUIFont.h"
#include "game/T2GUIFontManager.h"
#include "toshi/TUnk7F26245C.h"
#include <string.h>
#include "toshi/TStringManager.h"
#include "game/TUnk7F2AE894.h"

TUnk7F2ABEBCEntry::TUnk7F2ABEBCEntry()
{
    m_uiFlags = 0;
    m_pController = TNULL;
    m_pSteps = TNULL;
    m_iNumSteps = 0;
    m_iStep = 0;
    m_fTime = 0.0f;
}

TUnk7F2ABEBCEntry::~TUnk7F2ABEBCEntry()
{
}

TBOOL TUnk7F2ABEBCEntry::Unk7F2ABF10(TInputGCDeviceController *a_pController)
{
    m_uiFlags |= 1;
    m_pController = a_pController;
    return TTRUE;
}

void TUnk7F2ABEBCEntry::Unk7F2ABF2C()
{
    Unk7F2ABF64();
    m_pController = TNULL;
    m_uiFlags = 0;
}

void TUnk7F2ABEBCEntry::Unk7F2ABF64()
{
    m_pSteps = TNULL;
    m_iNumSteps = 0;
    m_iStep = 0;
    if (m_pController)
        m_pController->StopMotorHard();
}

void TUnk7F2ABEBCEntry::Unk7F2ABFA4(TINT a_iEnable)
{
    if (a_iEnable) {
        m_uiFlags |= 1;
    } else {
        m_uiFlags &= ~1;
        Unk7F2ABF64();
    }
}

void TUnk7F2ABEBCEntry::Unk7F2ABFF0(TFLOAT a_fDeltaTime)
{
    if (m_pController && (m_uiFlags & 1) && !(m_uiFlags & 2) && m_iStep < m_iNumSteps) {
        m_fTime += a_fDeltaTime;
        TInputGCDeviceController::MotorCommand *pStep = m_pSteps + m_iStep;
        if (pStep) {
            if (!(pStep->m_fTime > m_fTime)) {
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

void TUnk7F2ABEBCEntry::Unk7F2AC0E0(TINT a_iPause)
{
    if (m_pController) {
        if (a_iPause) {
            m_uiFlags |= 2;
            m_pController->StopMotorHard();
        } else {
            m_uiFlags &= ~2;
            Unk7F2ABFF0(0.0f);
        }
    }
}

TBOOL TUnk7F2ABEBCEntry::Unk7F2AC144(TInputGCDeviceController::MotorCommand *a_pSteps, TINT a_iNumSteps)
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

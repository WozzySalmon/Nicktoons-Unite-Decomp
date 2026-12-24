// Unit 0x7F1C7E78-0x7F1C84DC (was game/Unk7F1C7E78.cpp): AFlyThroughState
// (include/game/AFlyThroughState.h).

#include <new>
// The original's .rodata has TRenderName.h's "[ERROR] %s is too long..."
// string between "bad_alloc" and the floats, so the file includes it or a
// header that does.
#include "toshi/TRenderName.h"
#include "game/AFlyThroughState.h"
#include "game/APropFlyThroughTrigger.h"


// The input map's name: a pooled string in another unit's .sbss.
extern TPString8 s_strUnk80196B8C __asm__("lbl_80196B8C");

TDEFINE_CLASS_NORUNTIME(AFlyThroughState, ANTGameState, 0x10000, 1);

AFlyThroughState::AFlyThroughState(APropFlyThroughTrigger *a_pTrigger, const TPString8 &a_rCameraAnim, TFLOAT a_fDuration)
    : m_Unk58(a_fDuration, a_rCameraAnim), m_Hud()
{
    m_pTrigger = a_pTrigger;
    m_iUnkC0 = (TINT)TNULL;
    m_iUnkC4 = (TINT)TNULL;
}

AFlyThroughState::~AFlyThroughState()
{
    Unk7F1C83C0(0);
}

TBOOL AFlyThroughState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return TFALSE;
}

void AFlyThroughState::OnInsertion()
{
    Unk7F1C83C0(1);
    m_iUnkC0 = !TUnk80195960::ms_pSingleton->Unk7F073118(m_Unk58.m_String);
    if (m_Unk58.m_fUnk5C == 0.0f)
        m_Unk58.m_fUnk5C = TUnk80195960::ms_pSingleton->Unk7F0736D4(m_Unk58.m_String);
    m_iUnkC4 = m_HUDParams.m_uiFlags;
    m_Unk58.m_fUnk58 = 0.5f;
    m_HUDParams.SetFlags(0x20);
    TUnk7F0154C0::ms_pSingleton->AddMessageBox(&m_Hud);
    m_pInputMap = TUnk801956AC::ms_pSingleton->GetInputMap(s_strUnk80196B8C);
    TUnk80195AE0::ms_pSingleton->Unk7F0C47C0(1);

    for (TINT i = 0; i < 4; i++)
        TUnk80195D14::ms_pSingleton->GetPlayer(i)->Unk7F0A3240();

    AGameState::OnInsertion();
    TUnk80195D14::ms_pSingleton->m_Unk2B0.Unk7F1DFD80(0);
    AGameStateController::ms_pSingleton->GetCurrentState()->SetColourIndex(1);
}

void AFlyThroughState::OnRemoval()
{
    TUnk80195D14::ms_pSingleton->m_Unk2B0.Unk7F1DFD80(1);
    AGameStateController::ms_pSingleton->GetCurrentState()->SetColourIndex(0);
    TUnk80195960::ms_pSingleton->Unk7F070FF4(2);
    TUnk80195AE0::ms_pSingleton->Unk7F0C47C0(0);
    TUnk7F0154C0::ms_pSingleton->RemoveMessageBox(&m_Hud);
    AGameState::OnRemoval();
    m_pTrigger->Unk7F151B80();
    m_HUDParams.SetFlags(m_iUnkC4);
    Unk7F1C83C0(0);
}

void AFlyThroughState::OnActivate()
{
    AGameState::OnActivate();
    Unk7F1C83C0(1);
    m_iUnkC4 = m_HUDParams.m_uiFlags;
    m_HUDParams.SetFlags(0x20);
}

void AFlyThroughState::OnDeactivate()
{
    Unk7F1C83C0(0);
    AGameState::OnDeactivate();
}

TBOOL AFlyThroughState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iUnkC0 != 0) {
        Unk7F0111E8();
        return TTRUE;
    }

    TUnk80195D14::ms_pSingleton->m_Unk2B0.Unk7F1DFD80(0);
    ANTEntityManager::ms_pSingleton->Unk7F0809E4(a_fDeltaTime);
    TUnk80195C20::ms_pSingleton->Unk7F16D41C(a_fDeltaTime);
    TUnk80195D30::ms_pSingleton->Unk7F1D8C40(a_fDeltaTime);
    TUnk80195960::ms_pSingleton->Unk7F082B5C(a_fDeltaTime);
    TUnk80195C50::ms_pSingleton->Unk7F1AC0D4(TUnk80195670::ms_pSingleton->GetUnk4());

    if (m_Unk58.m_fUnk5C > 0.0f) {
        m_Unk58.m_fUnk5C -= a_fDeltaTime;
        if (m_Unk58.m_fUnk5C <= 0.0f) {
            Unk7F0111E8();
            return TTRUE;
        }
    } else {
        if (!TUnk80195960::ms_pSingleton->Unk7F073500(m_Unk58.m_String)) {
            Unk7F0111E8();
            return TTRUE;
        }
    }

    if (m_Unk58.m_fUnk58 > 0.0f) {
        m_Unk58.m_fUnk58 -= a_fDeltaTime;
        if (m_Unk58.m_fUnk58 < 0.0f)
            m_Unk58.m_fUnk58 = 0.0f;
        AGameState::SetColour(1, (TINT)(2.0f * m_Unk58.m_fUnk58 * 255.0f));
    }

    if (m_Unk58.m_fUnk5C <= 0.5f)
        AGameState::SetColour(1, (TINT)((1.0f - 2.0f * m_Unk58.m_fUnk5C) * 255.0f));

    return AGameState::OnUpdate(a_fDeltaTime);
}

TBOOL AFlyThroughState::Unk7(void *a_pUnk)
{
    return TTRUE;
}

void AFlyThroughState::Unk7F1C83C0(TINT a_iValue)
{
    AVibrationManager *pSingleton = AVibrationManager::ms_pSingleton;
    TBOOL bCreated = TTRUE;
    if (!pSingleton)
        bCreated = TFALSE;
    if (bCreated == TTRUE)
        pSingleton->m_iUnk408 = a_iValue;
}

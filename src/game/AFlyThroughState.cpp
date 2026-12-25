// Unit 0x7F1C7E78-0x7F1C84DC (was game/AFlyThroughState.cpp): AFlyThroughState
// (include/game/AFlyThroughState.h).

#include <new>
// The original's .rodata has TRenderName.h's "[ERROR] %s is too long..."
// string between "bad_alloc" and the floats, so the file includes it or a
// header that does.
#include "toshi/TRenderName.h"
#include "game/AFlyThroughState.h"
#include "game/APropFlyThroughTrigger.h"


// The input map's name: a pooled string in another unit's .sbss.
extern TPString8 g_strANickToonsIngameState __asm__("g_strANickToonsIngameState");

TDEFINE_CLASS_NORUNTIME(AFlyThroughState, ANTGameState, 0x10000, 1);

AFlyThroughState::AFlyThroughState(APropFlyThroughTrigger *a_pTrigger, const TPString8 &a_rCameraAnim, TFLOAT a_fDuration)
    : m_oFlyThrough(a_fDuration, a_rCameraAnim), m_Hud()
{
    m_pTrigger = a_pTrigger;
    m_iFailed = (TINT)TNULL;
    m_iSavedHudFlags = (TINT)TNULL;
}

AFlyThroughState::~AFlyThroughState()
{
    SetVibrationAllowed(0);
}

TBOOL AFlyThroughState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return TFALSE;
}

void AFlyThroughState::OnInsertion()
{
    SetVibrationAllowed(1);
    m_iFailed = !ACameraController::ms_pSingleton->PlayFlyThrough(m_oFlyThrough.m_String);
    if (m_oFlyThrough.m_fTimeLeft == 0.0f)
        m_oFlyThrough.m_fTimeLeft = ACameraController::ms_pSingleton->GetFlyThroughLength(m_oFlyThrough.m_String);
    m_iSavedHudFlags = m_HUDParams.m_uiFlags;
    m_oFlyThrough.m_fInputDelay = 0.5f;
    m_HUDParams.SetFlags(0x20);
    AHudElementManager::ms_pSingleton->AddMessageBox(&m_Hud);
    m_pInputMap = AInputMapManagerView::ms_pSingleton->GetInputMap(g_strANickToonsIngameState);
    AEnemyManager::ms_pSingleton->SetAllFrozen(1);

    for (TINT i = 0; i < 4; i++)
        APlayerManager::ms_pSingleton->GetPlayer(i)->StopAttack();

    AGameState::OnInsertion();
    APlayerManager::ms_pSingleton->m_oColourMarkers.ShowAll(0);
    AGameStateController::ms_pSingleton->GetCurrentState()->SetColourIndex(1);
}

void AFlyThroughState::OnRemoval()
{
    APlayerManager::ms_pSingleton->m_oColourMarkers.ShowAll(1);
    AGameStateController::ms_pSingleton->GetCurrentState()->SetColourIndex(0);
    ACameraController::ms_pSingleton->SetMode(2);
    AEnemyManager::ms_pSingleton->SetAllFrozen(0);
    AHudElementManager::ms_pSingleton->RemoveMessageBox(&m_Hud);
    AGameState::OnRemoval();
    m_pTrigger->TriggerEndTarget();
    m_HUDParams.SetFlags(m_iSavedHudFlags);
    SetVibrationAllowed(0);
}

void AFlyThroughState::OnActivate()
{
    AGameState::OnActivate();
    SetVibrationAllowed(1);
    m_iSavedHudFlags = m_HUDParams.m_uiFlags;
    m_HUDParams.SetFlags(0x20);
}

void AFlyThroughState::OnDeactivate()
{
    SetVibrationAllowed(0);
    AGameState::OnDeactivate();
}

TBOOL AFlyThroughState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iFailed != 0) {
        RemoveSelf();
        return TTRUE;
    }

    APlayerManager::ms_pSingleton->m_oColourMarkers.ShowAll(0);
    ANTEntityManager::ms_pSingleton->Update(a_fDeltaTime);
    AProjectileManager::ms_pSingleton->Update(a_fDeltaTime);
    AEffectManagers::ms_pSingleton->UpdateManagers(a_fDeltaTime);
    ACameraController::ms_pSingleton->Tick(a_fDeltaTime);
    ALevelPieceManager::ms_pSingleton->Update(ACameraManager::ms_pSingleton->GetCurrentCamera());

    if (m_oFlyThrough.m_fTimeLeft > 0.0f) {
        m_oFlyThrough.m_fTimeLeft -= a_fDeltaTime;
        if (m_oFlyThrough.m_fTimeLeft <= 0.0f) {
            RemoveSelf();
            return TTRUE;
        }
    } else {
        if (!ACameraController::ms_pSingleton->IsFlyThroughPlaying(m_oFlyThrough.m_String)) {
            RemoveSelf();
            return TTRUE;
        }
    }

    if (m_oFlyThrough.m_fInputDelay > 0.0f) {
        m_oFlyThrough.m_fInputDelay -= a_fDeltaTime;
        if (m_oFlyThrough.m_fInputDelay < 0.0f)
            m_oFlyThrough.m_fInputDelay = 0.0f;
        AGameState::SetColour(1, (TINT)(2.0f * m_oFlyThrough.m_fInputDelay * 255.0f));
    }

    if (m_oFlyThrough.m_fTimeLeft <= 0.5f)
        AGameState::SetColour(1, (TINT)((1.0f - 2.0f * m_oFlyThrough.m_fTimeLeft) * 255.0f));

    return AGameState::OnUpdate(a_fDeltaTime);
}

TBOOL AFlyThroughState::OnDeviceRemoved(void *a_pUnk)
{
    return TTRUE;
}

void AFlyThroughState::SetVibrationAllowed(TINT a_iValue)
{
    AVibrationManager *pSingleton = AVibrationManager::ms_pSingleton;
    TBOOL bCreated = TTRUE;
    if (!pSingleton)
        bCreated = TFALSE;
    if (bCreated == TTRUE)
        pSingleton->m_iDisabled = a_iValue;
}

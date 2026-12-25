// Unit 0x7F06F144-0x7F06F61C (was game/ANTWorldGameState.cpp): ANTWorldGameState
// (include/game/ANTWorldGameState.h), plus members of ANickToonsWorldState
// that are emitted in this file.

#include "game/ANTWorldGameState.h"
#include "game/ANickToonsWorldState.h"

#include <new> // placement new in the class's create function
#include "game/ALevelWorld.h"
#include "game/ACameraController.h"
#include "game/ASoundManager.h"

// The 1/60f multiplier in the preceding unit's .rodata.
extern const TFLOAT g_afCameraStickScale[];

TBOOL ANickToonsWorldState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    TClass *pClass;
    TBOOL bUnk = m_iActiveGoddards > 0;
    if (bUnk)
        goto end;

    pClass = &TInputDeviceController::ms_oClass;
    if (a_pEvent->m_pSource->GetClass()->IsA(pClass)) {
        TInputDevice *pDevice = a_pEvent->m_pSource;
        if (a_iCommand == 0x39 && a_pEvent->m_eEventType == 0) {
            if (APlayerManager::ms_pSingleton->AssignDevice(pDevice)) {
                AInputDeviceManager::ms_pSingleton->AddDevice(pDevice);
                StartPlayerHudFades(5);
                ShowHUD();
                goto end;
            }
            ASoundManager::ms_pSingleton->PlayCue(1);
        }
    }

    TBOOL bResult;
    if (m_pCameraController->m_iMode == 0) {
        bResult = HandleCameraCommand(a_iCommand);
        if (bResult != 0)
            a_pEvent->StartRepeat();
    } else {
        bResult = APlayerManager::ms_pSingleton->ProcessInput(a_iCommand, a_pEvent);
    }
    if (bResult != 0)
        goto end;

    if (a_iCommand == 2 || a_iCommand == 6) {
        OpenPauseMenu(a_pEvent->m_pSource);
        goto end;
    }

    return AGameState::ProcessCommand(a_iCommand, a_pEvent);
end:
    return TTRUE;
}

TBOOL ANickToonsWorldState::HandleCameraSticks(const TInputInterface::InputEvent *a_pEvent)
{
    AStickAxes oAxes = GetStickAxes(this, a_pEvent, 0x1001A);
    TFLOAT fScale = g_afCameraStickScale[0];

    m_pCameraController->TurnCamera(oAxes.m_fX * fScale);
    m_pCameraController->TiltCamera(-(oAxes.m_fY * fScale));

    oAxes = GetStickAxes(this, a_pEvent, 0x10019);
    m_pCameraController->MoveForward(oAxes.m_fY * fScale);
    m_pCameraController->MoveRight(oAxes.m_fX * fScale);

    return TFALSE;
}

AStickAxes ANickToonsWorldState::GetStickAxes(ANTWorldGameState *a_pState,
                                                    const TInputInterface::InputEvent *a_pEvent,
                                                    TINT a_iDoodad)
{
    AStickAxes oAxes;
    oAxes.m_fX = a_pEvent->m_pSource->GetAxisFloat(a_iDoodad, 0);
    oAxes.m_fY = -a_pEvent->m_pSource->GetAxisFloat(a_iDoodad, 1);
    return oAxes;
}

TDEFINE_CLASS(ANTWorldGameState, ANTGameState, 0x10000, 4);

ANTWorldGameState::ANTWorldGameState()
{
    m_pLevelWorld = TNULL;
}

ANTWorldGameState::~ANTWorldGameState()
{
    delete m_pLevelWorld;
    m_pLevelWorld = TNULL;
}

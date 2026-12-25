// Unit 0x7F06F144-0x7F06F61C (was game/Unk7F06F144.cpp): ANTWorldGameState
// (include/game/ANTWorldGameState.h), plus members of ANickToonsWorldState
// that are emitted in this file.

#include "game/ANTWorldGameState.h"
#include "game/ANickToonsWorldState.h"

#include <new> // placement new in the class's create function

// The 1/60f multiplier in the preceding unit's .rodata.
extern const TFLOAT lbl_800529CC[];

extern ASoundManagerView *lbl_80195730 __asm__("_t10TSingleton1Z13ASoundManager.ms_pSingleton");

TBOOL ANickToonsWorldState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    TClass *pClass;
    TBOOL bUnk = m_iUnk98 > 0;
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
            lbl_80195730->PlayCue(1);
        }
    }

    TBOOL bResult;
    if (m_pViewport->m_iUnk160 == 0) {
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
    TUnk7F06F36C oAxes = GetStickAxes(this, a_pEvent, 0x1001A);
    TFLOAT fScale = lbl_800529CC[0];

    m_pViewport->TurnCamera(oAxes.m_fUnk0 * fScale);
    m_pViewport->TiltCamera(-(oAxes.m_fUnk4 * fScale));

    oAxes = GetStickAxes(this, a_pEvent, 0x10019);
    m_pViewport->MoveForward(oAxes.m_fUnk4 * fScale);
    m_pViewport->MoveRight(oAxes.m_fUnk0 * fScale);

    return TFALSE;
}

TUnk7F06F36C ANickToonsWorldState::GetStickAxes(ANTWorldGameState *a_pState,
                                                    const TInputInterface::InputEvent *a_pEvent,
                                                    TINT a_iDoodad)
{
    TUnk7F06F36C oAxes;
    oAxes.m_fUnk0 = a_pEvent->m_pSource->GetAxisFloat(a_iDoodad, 0);
    oAxes.m_fUnk4 = -a_pEvent->m_pSource->GetAxisFloat(a_iDoodad, 1);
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

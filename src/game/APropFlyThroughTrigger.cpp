// Unit 0x7F15186C-0x7F151E38: APropFlyThroughTrigger.
#include <new>
// The original's .rodata has TRenderName's two strings after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APropFlyThroughTrigger.h"
#include "game/AFlyThroughState.h"
#include "game/AApplication.h"
#include "game/ASSeqController.h"
#include "game/APlayerEntity.h"
#include "game/AEntityParams.h"
#include "toshi/TMemory.h"
#include "game/AGameStateController.h"

TDEFINE_CLASS(APropFlyThroughTrigger, APropTrigger, 0x10000, 16);

void APropFlyThroughTrigger::ProcessParams(AEntityParams *a_pProperties)
{
    APropTrigger::ProcessParams(a_pProperties);
    a_pProperties->GetString(m_strCameraAnim, "CameraAnim");
    a_pProperties->GetFloat(m_oStart.m_fDuration, "Duration");
    a_pProperties->GetString(m_strOnEndTarget, "OnEndTarget");
}

void APropFlyThroughTrigger::OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup)
{
    if (ASSeqController::ms_pSingleton->IsPlaying() != 1 && m_iHasFired == 0) {
        if (AcceptsObject(a_rObject) != 0) {
            ATriggerUtil::TriggerAllTargets(this);
            StartFlyThrough();
            m_iHasFired = 1;
        }
    }
}

void APropFlyThroughTrigger::StartFlyThrough()
{
    TPooledString8 *pString = m_strCameraAnim.GetPtr();
    TBOOL bEmpty = (pString != TNULL) ? pString->m_oString.Length() == 0 : 1;
    if (!bEmpty) {
        AGameStateController *pManager = AGameStateController::ms_pSingleton;
        AFlyThroughState *pState = new AFlyThroughState(this, m_strCameraAnim, m_oStart.m_fDuration);
        pManager->PushState(pState);
    }
}

void APropFlyThroughTrigger::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    if (ASSeqController::ms_pSingleton->IsPlaying() != 1 && m_iHasFired == 0) {
        ATriggerUtil::TriggerAllTargets(this);
        StartFlyThrough();
        m_iHasFired = 1;
    }
}

void APropFlyThroughTrigger::TriggerEndTarget()
{
    TPooledString8 *pString = m_strOnEndTarget.GetPtr();
    TBOOL bEmpty = (pString != TNULL) ? pString->m_oString.Length() == 0 : 1;
    if (!bEmpty) {
        ANTWorldEntity *pEntity = ANTWorldEntity::FindEntity(m_strOnEndTarget);
        if (pEntity)
            pEntity->OnTriggered(this, 0);
    }
}

TBOOL APropFlyThroughTrigger::AcceptsObject(TObject &a_rObject)
{
    TBOOL bResult = APropTrigger::AcceptsObject(a_rObject);
    if (bResult) {
        TClass *pPlayerClass = &APlayerEntity::ms_oClass;
        if (a_rObject.GetClass()->IsA(pPlayerClass)) {
            APlayerEntity &rPlayer = static_cast<APlayerEntity &>(a_rObject);
            bResult = rPlayer.IsPlayerControlled();
        }
    }
    return bResult;
}

// Unit 0x7F15186C-0x7F151E38: APropFlyThroughTrigger.
#include <new>
// The original's .rodata has TRenderName's two strings after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APropFlyThroughTrigger.h"
#include "game/AFlyThroughState.h"
#include "game/AApplication.h"
#include "game/TUnk80195F00.h"
#include "game/APlayerEntity.h"
#include "game/AEntityParams.h"
#include "toshi/TMemory.h"

TDEFINE_CLASS(APropFlyThroughTrigger, APropTrigger, 0x10000, 16);

void APropFlyThroughTrigger::ProcessParams(AEntityParams *a_pProperties)
{
    APropTrigger::ProcessParams(a_pProperties);
    a_pProperties->Unk7F069F8C(m_strCameraAnim, "CameraAnim");
    a_pProperties->Unk7F069C10(m_oUnk100.m_fDuration, "Duration");
    a_pProperties->Unk7F069F8C(m_strOnEndTarget, "OnEndTarget");
}

void APropFlyThroughTrigger::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (TUnk80195F00::ms_pSingleton->Unk7F23AC40() != 1 && m_iUnkE0 == 0) {
        if (Unk7F153FCC(a_rObject) != 0) {
            ATriggerUtil::TriggerAllTargets(this);
            Unk7F151A98();
            m_iUnkE0 = 1;
        }
    }
}

void APropFlyThroughTrigger::Unk7F151A98()
{
    TPooledString8 *pString = m_strCameraAnim.GetPtr();
    TBOOL bEmpty = (pString != TNULL) ? pString->m_oString.Length() == 0 : 1;
    if (!bEmpty) {
        AGameStateController *pManager = AGameStateController::ms_pSingleton;
        AFlyThroughState *pState = new AFlyThroughState(this, m_strCameraAnim, m_oUnk100.m_fDuration);
        pManager->Unk7F011918(pState);
    }
}

void APropFlyThroughTrigger::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (TUnk80195F00::ms_pSingleton->Unk7F23AC40() != 1 && m_iUnkE0 == 0) {
        ATriggerUtil::TriggerAllTargets(this);
        Unk7F151A98();
        m_iUnkE0 = 1;
    }
}

void APropFlyThroughTrigger::Unk7F151B80()
{
    TPooledString8 *pString = m_strOnEndTarget.GetPtr();
    TBOOL bEmpty = (pString != TNULL) ? pString->m_oString.Length() == 0 : 1;
    if (!bEmpty) {
        ANTWorldEntity *pEntity = ANTWorldEntity::FindEntity(m_strOnEndTarget);
        if (pEntity)
            pEntity->OnTriggered(this, 0);
    }
}

TBOOL APropFlyThroughTrigger::Unk7F153FCC(TObject &a_rObject)
{
    TBOOL bResult = APropTrigger::Unk7F153FCC(a_rObject);
    if (bResult) {
        TClass *pPlayerClass = &APlayerEntity::ms_oClass;
        if (a_rObject.GetClass()->IsA(pPlayerClass)) {
            APlayerEntity &rPlayer = static_cast<APlayerEntity &>(a_rObject);
            bResult = rPlayer.IsPlayerControlled();
        }
    }
    return bResult;
}

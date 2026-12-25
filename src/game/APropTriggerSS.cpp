#include <new>
// TRenderName.h's "[ERROR]" string follows "bad_alloc" in this unit's .rodata.
#include "toshi/TRenderName.h"
#include "game/APropTriggerSS.h"
#include "game/ASSeqController.h"
#include "game/ASSeqState.h"
#include "game/ASSeq.h"
#include "game/AApplication.h"
#include "game/APlayerEntity.h"
#include "game/AEntityParams.h"
#include "game/AGameStateController.h"

TDEFINE_CLASS(APropTriggerSS, APropTrigger, 0x10000, 16);

void APropTriggerSS::ProcessParams(AEntityParams *a_pProperties)
{
    APropTrigger::ProcessParams(a_pProperties);
    a_pProperties->GetString(m_strSequence, "Sequence");
    a_pProperties->GetIntAsBool(m_iEndLevel, "EndLevel");
}

void APropTriggerSS::OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup)
{
    if (AcceptsObject(a_rObject))
        StartSequence();
}

void APropTriggerSS::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    StartSequence();
}

void APropTriggerSS::StartSequence()
{
    TBOOL bNoName = m_strSequence.GetPtr()
                    ? !m_strSequence.GetPtr()->m_oString.Length() : 1;
    if (!bNoName && m_iStarted == 0
        && !ASSeqController::ms_pSingleton->IsPlaying()) {
        m_iStarted = 1;
        ATriggerUtil::TriggerAllTargets(this);

        if (!ASSeqController::ms_pSingleton->IsPlaying()) {
            if (ASSeqController::ms_pSingleton->FindScript(
                    ((const TString8 *)m_strSequence)->m_pBuffer) == TNULL
                || ASSeqController::ms_pSingleton->FindScript(
                    ((const TString8 *)m_strSequence)->m_pBuffer)->m_bWasPlayed != 1) {
                AGameStateController::ms_pSingleton->PushState(
                    new ASSeqState(*(const TString8 *)m_strSequence, m_iEndLevel));
            }
        }
    }
}

TBOOL APropTriggerSS::AcceptsObject(TObject &a_rObject)
{
    TBOOL bResult = APropTrigger::AcceptsObject(a_rObject);
    if (bResult) {
        TClass *pClass = &APlayerEntity::ms_oClass;
        if (a_rObject.GetClass()->IsA(pClass)) {
            ANTWorldEntity &a_rEntity = static_cast<ANTWorldEntity &>(a_rObject);
            bResult = static_cast<ANTCharEntity &>(a_rEntity).IsPlayerControlled();
        }
    }
    return bResult;
}

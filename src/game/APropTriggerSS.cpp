#include <new>
// TRenderName.h's "[ERROR]" string follows "bad_alloc" in this unit's .rodata.
#include "toshi/TRenderName.h"
#include "game/APropTriggerSS.h"
#include "game/ASSeqController.h"
#include "game/ASSeqState.h"
#include "game/TUnk7F23AC6C.h"
#include "game/AApplication.h"
#include "game/APlayerEntity.h"
#include "game/TUnk7F069E78.h"

TDEFINE_CLASS(APropTriggerSS, APropTrigger, 0x10000, 16);

void APropTriggerSS::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    APropTrigger::Unk7F0828CC(a_pProperties);
    a_pProperties->Unk7F069F8C(m_strSequence, "Sequence");
    a_pProperties->Unk7F069CC4(m_iUnk100, "EndLevel");
}

void APropTriggerSS::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (Unk7F153FCC(a_rObject))
        Unk7F154D98();
}

void APropTriggerSS::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    Unk7F154D98();
}

void APropTriggerSS::Unk7F154D98()
{
    TBOOL bNoName = m_strSequence.m_pPtr
                    ? !m_strSequence.m_pPtr->m_oString.Length() : 1;
    if (!bNoName && m_iUnk104 == 0
        && !ASSeqController::ms_pSingleton->Unk7F23AC40()) {
        m_iUnk104 = 1;
        TUnk7F13ED24::Unk7F13F230(this);

        if (!ASSeqController::ms_pSingleton->Unk7F23AC40()) {
            if (ASSeqController::ms_pSingleton->Unk7F23AC6C(
                    ((const TString8 *)m_strSequence)->m_pBuffer) == TNULL
                || ASSeqController::ms_pSingleton->Unk7F23AC6C(
                    ((const TString8 *)m_strSequence)->m_pBuffer)->m_iUnk3C != 1) {
                TUnk7F0115C4::ms_pSingleton->Unk7F011918(
                    new ASSeqState(*(const TString8 *)m_strSequence, m_iUnk100));
            }
        }
    }
}

TBOOL APropTriggerSS::Unk7F153FCC(TObject &a_rObject)
{
    TBOOL bResult = APropTrigger::Unk7F153FCC(a_rObject);
    if (bResult) {
        TClass *pClass = &APlayerEntity::ms_oClass;
        if (a_rObject.GetClass()->IsA(pClass)) {
            ANTWorldEntity &a_rEntity = static_cast<ANTWorldEntity &>(a_rObject);
            bResult = static_cast<ANTCharEntity &>(a_rEntity).Unk7F080388();
        }
    }
    return bResult;
}

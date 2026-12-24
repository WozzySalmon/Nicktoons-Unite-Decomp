// Unit 0x7F135324-0x7F135708: APropSectionRespawnPoint.
#include <new>
#include "toshi/TRenderName.h"
#include "game/APropSectionRespawnPoint.h"
#include "game/AEntityParams.h"
#include "game/TUnk80195D14.h"
#include "game/APlayerEntity.h"

TDEFINE_CLASS(APropSectionRespawnPoint, APropTrigger, 0x10000, 16);

APropSectionRespawnPoint::APropSectionRespawnPoint()
{
    m_iUnk100 = 0;
    m_vecUnk110 = TVector4::VEC_ZERO;
}

APropSectionRespawnPoint::~APropSectionRespawnPoint() {}

void APropSectionRespawnPoint::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TObject *pObject = &a_rObject;
    if (m_iUnk100 == 0 && Unk7F153FCC(a_rObject))
    {
        TClass *pClass = &ANTWorldEntity::ms_oClass;
        if (pObject->GetClass()->IsA(pClass))
        {
            Unk7F08467C(static_cast<ANTWorldEntity *>(pObject), 0);
            m_iUnk100 = 1;
        }
    }
}

void APropSectionRespawnPoint::Unk7F0828CC(AEntityParams *a_pProperties)
{
    APropTrigger::Unk7F0828CC(a_pProperties);
    a_pProperties->Unk7F069EB8(m_vecUnk110, "RespawnPoint");
}

void APropSectionRespawnPoint::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    TClass *pClass = &APlayerEntity::ms_oClass;
    if (a_pUnk->GetClass()->IsA(pClass))
    {
        TUnk80195D14::ms_pSingleton->m_vecUnk2F0 = m_vecUnk110;
    }
}

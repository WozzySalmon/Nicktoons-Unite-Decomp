// Unit 0x7F135324-0x7F135708: APropSectionRespawnPoint.
#include <new>
#include "toshi/TRenderName.h"
#include "game/APropSectionRespawnPoint.h"
#include "game/AEntityParams.h"
#include "game/APlayerManager.h"
#include "game/APlayerEntity.h"

TDEFINE_CLASS(APropSectionRespawnPoint, APropTrigger, 0x10000, 16);

APropSectionRespawnPoint::APropSectionRespawnPoint()
{
    m_iReached = 0;
    m_vRespawnPoint = TVector4::VEC_ZERO;
}

APropSectionRespawnPoint::~APropSectionRespawnPoint() {}

void APropSectionRespawnPoint::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TObject *pObject = &a_rObject;
    if (m_iReached == 0 && AcceptsObject(a_rObject))
    {
        TClass *pClass = &ANTWorldEntity::ms_oClass;
        if (pObject->GetClass()->IsA(pClass))
        {
            OnTriggered(static_cast<ANTWorldEntity *>(pObject), 0);
            m_iReached = 1;
        }
    }
}

void APropSectionRespawnPoint::ProcessParams(AEntityParams *a_pProperties)
{
    APropTrigger::ProcessParams(a_pProperties);
    a_pProperties->GetValue(m_vRespawnPoint, "RespawnPoint");
}

void APropSectionRespawnPoint::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    TClass *pClass = &APlayerEntity::ms_oClass;
    if (a_pUnk->GetClass()->IsA(pClass))
    {
        APlayerManager::ms_pSingleton->m_vSpawnPosition = m_vRespawnPoint;
    }
}

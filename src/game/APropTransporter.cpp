// Unit 0x7F139F50-0x7F13A40C (was game/APropTransporter.cpp): APropTransporter
// (include/game/APropTransporter.h).

#include <new>
// The original's .rodata has TRenderName.h's "[ERROR]" message after
// "bad_alloc"; no function here uses it.
#include "toshi/TRenderName.h"
#include "game/APropTransporter.h"
#include "game/ACollisionManager2.h"
#include "game/ANTEntityManager.h"
#include "toshi/TPString8Pool.h"
#include "toshi/TStringManager.h"
#include "toshi/Defines.h"

TDEFINE_CLASS(APropTransporter, ANTWorldEntity, 0x10000, 16);

APropTransporter::APropTransporter()
{
    m_vDestination = TVector4(0.0f, 0.0f, 0.0f);
    m_fUnkF0 = 0.0f;
}

APropTransporter::~APropTransporter()
{
}

void APropTransporter::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntity::ProcessParams(a_pProperties);
    ATriggerUtil::ProcessParams(a_pProperties);

    const AEntityParam *pPoint = a_pProperties->FindParam("DestinationPoint");
    if (pPoint && pPoint->m_iType == 7) {
        const TFLOAT *pValues = (const TFLOAT *)pPoint->m_pNames;
        TVector4 vPoint;
        vPoint.x = pValues[0];
        vPoint.y = pValues[1];
        vPoint.z = pValues[2];
        vPoint.w = 1.0f;
        m_vDestination = vPoint;
        m_fUnkF0 = 0.0f;
    }
}

void APropTransporter::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    ANTEntityManager *pSingleton = ANTEntityManager::ms_pSingleton;
    TPString8Pool *pPool = TStringPools::GetTPString8Pool();
    ATriggerUtil *pList = this;

    pList->SetTargetEntity(pSingleton->FindEntity(TPString8::Create(pPool, pList->GetTargetName(0))), 0);
    MoveEntityTo(ATriggerUtil::GetFirstTarget(), &m_vDestination);
}

TBOOL APropTransporter::MoveEntityTo(ANTWorldEntity *a_pEntity, TVector4 *a_pVector)
{
    if (ACollisionManager2::ms_pSingleton->CollideAABB(*a_pVector, a_pEntity->GetHalfSize(),
                                                  a_pEntity->m_pCollision, TNULL, 0, -0x41, 0x27) != 0)
        return TFALSE;
    a_pEntity->SetPosition(*a_pVector);
    return TTRUE;
}

TFLOAT APropTransporter::UnkStripped1()
{
    return -1.0f;
}

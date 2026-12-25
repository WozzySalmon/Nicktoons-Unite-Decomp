// Unit 0x7F15D79C-0x7F15DC10: ABarrier (include/game/ABarrier.h).

#include <new>
#include "game/ABarrier.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AEntityParams.h"

TDEFINE_CLASS(ABarrier, ANTWorldEntity, 0x10000, 16);

ABarrier::ABarrier()
{
    m_pCollision = new ACollisionObject(this, 0);
}

ABarrier::~ABarrier()
{
    delete m_pCollision;
}

void ABarrier::ProcessParams(AEntityParams *a_pProperties)
{
    TVector4 oVec;
    a_pProperties->GetValue(oVec, "AABBDimensions");
    TVector4 *pVec = &oVec;
    pVec->Multiply(0.5f);
    SetHalfSize(*pVec);

    m_pCollision->m_vHalfSize = *pVec;

    AEntityParam *pMask = a_pProperties->FindParam("CollisionMask");
    if (pMask) {
        TINT iMask = 0;
        if (pMask->m_iType == 7) {
            const char **pArr = pMask->m_pNames;
            for (TINT i = 0; i < pMask->m_iCount; i++)
                iMask |= GetCollisionMask(pArr[i]);
        } else {
            iMask = GetCollisionMask((const char *)pMask->m_pNames);
        }
        m_pCollision->m_iFlags = iMask;
    } else {
        m_pCollision->m_iFlags = g_uiSolidCollisionFlags;
    }
}

// Stand-in: the -1.0f in the original's .rodata, after slot 34's 0.5f and
// before the vtables, belongs to a member the original linker removed.
TSTRIPPED TFLOAT ABarrier::UnkStripped2()
{
    return -1.0f;
}

void ABarrier::SetMatrix(const TMatrix44 &a_rcTransform)
{
    ANTWorldEntity::SetMatrix(a_rcTransform);
    TVector4 oVec = GetCentre();
    m_pCollision->m_vCentre = oVec;
}

void ABarrier::SetPosition(const TVector4 &a_rcPosition)
{
    ANTWorldEntity::SetPosition(a_rcPosition);
    TVector4 oVec = GetCentre();
    m_pCollision->m_vCentre = oVec;
}

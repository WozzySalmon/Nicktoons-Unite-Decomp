// Unit 0x7F15D3E0-0x7F15D79C: AAvoidanceBarrier (was game/AAvoidanceBarrier.cpp).

#include <new>
#include "game/AAvoidanceBarrier.h"
#include "game/ACameraCollisionEdge.h"

TDEFINE_CLASS(AAvoidanceBarrier, ANTWorldEntity, 0x10000, 16);

TFLOAT AAvoidanceBarrier::UnkStripped1(TFLOAT a_fValue)
{
    if (a_fValue < 0.0f)
        return -1.0f;
    return 0.0f;
}

AAvoidanceBarrier::AAvoidanceBarrier()
{
    m_pCollision = new ACollisionObject(static_cast<TObject *>(this), 4);
}

AAvoidanceBarrier::~AAvoidanceBarrier()
{
    delete m_pCollision;
}

void AAvoidanceBarrier::SetMatrix(const TMatrix44 &a_rcTransform)
{
    ANTWorldEntity::SetMatrix(a_rcTransform);
    TVector4 oVec = GetCentre();
    m_pCollision->m_vCentre = oVec;
}

void AAvoidanceBarrier::SetPosition(const TVector4 &a_rcPosition)
{
    ANTWorldEntity::SetPosition(a_rcPosition);
    TVector4 oVec = GetCentre();
    m_pCollision->m_vCentre = oVec;
}

void AAvoidanceBarrier::SetHalfSize(const TVector4 &a_rcColour)
{
    ANTWorldEntity::SetHalfSize(a_rcColour);
    m_pCollision->m_vHalfSize = a_rcColour;
    UpdateRadius();
}

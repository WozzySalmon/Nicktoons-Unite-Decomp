// Unit 0x7F15D3E0-0x7F15D79C: AAvoidanceBarrier (was game/Unk7F15D3E0.cpp).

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
    m_pUnk20 = new ACollisionObject(static_cast<TObject *>(this), 4);
}

AAvoidanceBarrier::~AAvoidanceBarrier()
{
    delete m_pUnk20;
}

void AAvoidanceBarrier::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    ANTWorldEntity::Unk7F083FF4(a_rcTransform);
    TVector4 oVec = Unk7F0847A8();
    m_pUnk20->m_vUnk10 = oVec;
}

void AAvoidanceBarrier::Unk7F084118(const TVector4 &a_rcPosition)
{
    ANTWorldEntity::Unk7F084118(a_rcPosition);
    TVector4 oVec = Unk7F0847A8();
    m_pUnk20->m_vUnk10 = oVec;
}

void AAvoidanceBarrier::Unk7F082B04(const TVector4 &a_rcColour)
{
    ANTWorldEntity::Unk7F082B04(a_rcColour);
    m_pUnk20->m_vUnk20 = a_rcColour;
    Unk7F0827A0();
}

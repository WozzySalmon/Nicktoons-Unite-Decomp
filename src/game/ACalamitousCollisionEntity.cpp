// Unit 0x7F11B138-0x7F11B4D0: ACalamitousCollisionEntity
// (include/game/ACalamitousCollisionEntity.h).

#include <new>
#include "game/ACalamitousCollisionEntity.h"

extern TINT lbl_80197CF8;
extern const TINT lbl_80197CFC;

TDEFINE_CLASS(ACalamitousCollisionEntity, ANTWorldEntity, 0x10000, 16);

ACalamitousCollisionEntity::ACalamitousCollisionEntity()
{
    m_pUnk20 = new ACollisionObject(static_cast<TObject *>(this), lbl_80197CF8);

    TVector4 oVector(3.5f, 10.0f, 3.0f, 1.0f);
    ACalamitousCollisionEntity::Unk7F082B04(oVector);

    m_pUnk20->m_iUnk38 = 0x211;
    m_iUnk24 = lbl_80197CFC | 0xA;
}

ACalamitousCollisionEntity::~ACalamitousCollisionEntity()
{
    delete m_pUnk20;
}

void ACalamitousCollisionEntity::Unk7F084118(const TVector4 &a_rcPosition)
{
    ANTWorldEntity::Unk7F084118(a_rcPosition);
    TVector4 oVector = Unk7F0847A8();
    m_pUnk20->m_vUnk10 = oVector;
}

void ACalamitousCollisionEntity::Unk7F082B04(const TVector4 &a_rcColour)
{
    m_pUnk20->m_vUnk20 = a_rcColour;
    ANTWorldEntity::Unk7F082B04(a_rcColour);
    Unk7F0827A0();
}

TSTRIPPED TFLOAT ACalamitousCollisionEntity::UnkStripped2() { return -1.0f; }

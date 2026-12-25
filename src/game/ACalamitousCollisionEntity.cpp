// Unit 0x7F11B138-0x7F11B4D0: ACalamitousCollisionEntity
// (include/game/ACalamitousCollisionEntity.h).

#include <new>
#include "game/ACalamitousCollisionEntity.h"
#include "game/ADefaultCollisionFlags.h"

extern TINT g_uiSolidCollisionFlags;

TDEFINE_CLASS(ACalamitousCollisionEntity, ANTWorldEntity, 0x10000, 16);

ACalamitousCollisionEntity::ACalamitousCollisionEntity()
{
    m_pCollision = new ACollisionObject(static_cast<TObject *>(this), g_uiSolidCollisionFlags);

    TVector4 oVector(3.5f, 10.0f, 3.0f, 1.0f);
    ACalamitousCollisionEntity::SetHalfSize(oVector);

    m_pCollision->m_iFlags = 0x211;
    m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 0xA;
}

ACalamitousCollisionEntity::~ACalamitousCollisionEntity()
{
    delete m_pCollision;
}

void ACalamitousCollisionEntity::SetPosition(const TVector4 &a_rcPosition)
{
    ANTWorldEntity::SetPosition(a_rcPosition);
    TVector4 oVector = GetCentre();
    m_pCollision->m_vCentre = oVector;
}

void ACalamitousCollisionEntity::SetHalfSize(const TVector4 &a_rcColour)
{
    m_pCollision->m_vHalfSize = a_rcColour;
    ANTWorldEntity::SetHalfSize(a_rcColour);
    UpdateRadius();
}

TSTRIPPED TFLOAT ACalamitousCollisionEntity::UnkStripped2() { return -1.0f; }

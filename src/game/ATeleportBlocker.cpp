// Unit 0x7F1AAE5C-0x7F1AB218: ATeleportBlocker
// (include/game/ATeleportBlocker.h). Its .rodata starts with the
// "bad_alloc" at 0x80095A38.

#include <new>
#include "game/ATeleportBlocker.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AEntityParams.h"

TDEFINE_CLASS(ATeleportBlocker, ANTWorldEntity, 0, 16);

ATeleportBlocker::ATeleportBlocker()
    : m_iPreventTeleportIntoArea(1)
    , m_iPreventTeleportOutOfArea(0)
{
}

ATeleportBlocker::~ATeleportBlocker()
{
    delete m_pCollision;
}

// Stand-in, not code: the 0.0f follows this file's "bad_alloc" in the
// original's .rodata, before slot 34's strings.
TFLOAT ATeleportBlocker::UnkStrippedZero()
{
    return 0.0f;
}

void ATeleportBlocker::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntity::ProcessParams(a_pProperties);

    TVector4 oVec;
    a_pProperties->GetVector(oVec, "AABBDimensions");
    SetHalfSize(oVec);
    UpdateRadius();

    m_pCollision = new ACollisionObject(this, 0);
    a_pProperties->GetFlag(m_iPreventTeleportIntoArea, "PreventTeleportIntoArea");
    a_pProperties->GetFlag(m_iPreventTeleportOutOfArea, "PreventTeleportOutOfArea");
}

// Stand-in, not code: the -1.0f follows this function's strings in the
// original's .rodata, before the class's vtables.
TFLOAT ATeleportBlocker::UnkStrippedNegOne()
{
    return -1.0f;
}

void ATeleportBlocker::PostCreate()
{
    TVector4 oVec = GetCentre();
    m_pCollision->m_vCentre = oVec;
    m_pCollision->m_vHalfSize = *GetHalfSize();
}

// game/AFollowPositions.cpp (0x7F0A8010-0x7F0A87F4): the player's list of nearby
// targets (include/game/AFollowPositions.h), kept in a fan around the player.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AFollowPositions.h"
#include "game/APlayerEntity.h"
#include "game/ANTCharEntity.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"

extern const TFLOAT lbl_801984C8 __asm__("lbl_801984C8");
extern const TFLOAT lbl_80195A40 __asm__("lbl_80195A40");

// The fan's angle (a static of this unit).
static TFLOAT s_fFanAngle = lbl_801984C8 * 0.8f;

AFollowPositions::AFollowPositions(APlayerEntity *a_pPlayer)
    : m_iCount(0)
{
    m_pPlayer = a_pPlayer;
}

void AFollowPositions::Destruct(TINT a_iFlags)
{
    if (a_iFlags & 1)
        TFree(this);
}

void AFollowPositions::Add(ANTCharEntity *a_pTarget)
{
    PushBack()->m_pTarget = a_pTarget;
    UpdatePositions();
}

void *AFollowPositions::GetPosition(ANTCharEntity *a_pTarget)
{
    for (TINT i = 0; i < GetNumFollowers(); i++) {
        if (m_aEntries[i].m_pTarget == a_pTarget)
            return &m_aEntries[i].m_vPosition;
    }
    return (void *)&TVector4::VEC_ZERO;
}

void AFollowPositions::Remove(ANTWorldEntity *a_pOwner)
{
    for (TINT i = 0; i < GetNumFollowers(); i++) {
        AFollowPosition *pEntries = m_aEntries;
        if (pEntries[i].m_pTarget == (ANTCharEntity *)a_pOwner) {
            pEntries[i].m_pTarget = TNULL;
            EraseEntry(GetIterator(i));
            UpdatePositions();
            return;
        }
    }
}

void AFollowPositions::UpdatePositions()
{
    if (GetNumFollowers() <= 0)
        return;

    TFLOAT fStart = lbl_801984C8 - s_fFanAngle * 0.5f;
    TFLOAT fStep;
    if (GetNumFollowers() > 1)
        fStep = s_fFanAngle / (TFLOAT)(GetNumFollowers() - 1);
    else
        fStep = 0.0f;

    TVector4 vForward = m_pPlayer->GetFacing();
    TVector4 *pLook;
    if (m_pPlayer->m_pPossessedCharacter == TNULL)
        pLook = m_pPlayer->GetHalfSize();
    else
        pLook = m_pPlayer->m_pPossessedCharacter->GetHalfSize();
    TVector4 vLook = *pLook;
    TFLOAT fReach = TMath::Max(vLook.x, vLook.z);
    if (fReach > 0.15f)
        vForward *= fReach + lbl_80195A40;
    else
        vForward *= lbl_80195A40;
    if (GetNumFollowers() <= 1)
        vForward.RotateY(lbl_801984C8);
    else
        vForward.RotateY(fStart);

    ANTCharEntity *apTargets[4];
    TINT iCount = 0;
    TINT i;
    for (i = 0; i < GetNumFollowers(); i++) {
        apTargets[iCount] = m_aEntries[i].m_pTarget;
        iCount++;
        m_aEntries[i].m_vPosition = m_pPlayer->m_vTranslation + vForward;
        vForward.RotateY(fStep);
    }

    for (i = 0; i < GetNumFollowers(); i++) {
        TVector4 vWanted;
        TVector4 vDirection;
        vWanted = GetEntries()[i].m_vPosition - m_pPlayer->m_vTranslation;
        vWanted.Normalise();
        TFLOAT fBest = -2.0f;
        TINT iBest = -1;
        for (TINT j = 0; j < iCount; j++) {
            ANTCharEntity *pTarget = apTargets[j];
            if (pTarget == TNULL)
                continue;
            vDirection = pTarget->m_vTranslation - m_pPlayer->m_vTranslation;
            vDirection.Normalise();
            TFLOAT fDot = TVector4::DotProduct3(vDirection, vWanted);
            if (fDot < fBest)
                continue;
            fBest = fDot;
            iBest = j;
        }
        GetEntries()[i].m_pTarget = apTargets[iBest];
        apTargets[iBest] = TNULL;
    }
}

AFollowPosition *AFollowPositions::PushBack()
{
    return &m_aEntries[m_iCount++];
}

AFollowPositionsIterator AFollowPositions::GetIterator(TINT a_iIndex)
{
    return AFollowPositionsIterator(this, a_iIndex);
}

// The empty entry is of a type made from AFollowPosition: that class's
// constructor gets `this` through a register, not as r1 + 8
// (docs/prodg/regs_loads_stores.md). The type isn't known.
struct TUnk7F0A8644Entry : public AFollowPosition {};

AFollowPositionsIterator AFollowPositions::EraseEntry(const AFollowPositionsIterator &a_rcIterator)
{
    TINT i = a_rcIterator.m_iIndex;
    while (i < m_iCount - 1) {
        m_aEntries[i] = m_aEntries[i + 1];
        i++;
    }
    m_aEntries[m_iCount - 1] = TUnk7F0A8644Entry();
    m_iCount--;
    return AFollowPositionsIterator(this, a_rcIterator.m_iIndex);
}

inline AFollowPosition::AFollowPosition()
{
    m_pTarget = TNULL;
}

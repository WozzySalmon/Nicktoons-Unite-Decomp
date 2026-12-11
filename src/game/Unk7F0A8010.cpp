// game/Unk7F0A8010.cpp (0x7F0A8010-0x7F0A87F4): the player's list of nearby
// targets (include/game/TUnk7F0A8010.h), kept in a fan around the player.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/TUnk7F0A8010.h"
#include "game/APlayerEntity.h"
#include "game/ANTCharEntity.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"

extern const TFLOAT lbl_801984C8 __asm__("lbl_801984C8");
extern const TFLOAT lbl_80195A40 __asm__("lbl_80195A40");

// The fan's angle (a static of this unit).
static TFLOAT s_fFanAngle = lbl_801984C8 * 0.8f;

TUnk7F0A8010::TUnk7F0A8010(APlayerEntity *a_pPlayer)
    : m_iUnk00(0)
{
    m_pPlayer = a_pPlayer;
}

void TUnk7F0A8010::Unk7F0A806C(TINT a_iFlags)
{
    if (a_iFlags & 1)
        TFree(this);
}

void TUnk7F0A8010::Unk7F0A8094(ANTCharEntity *a_pTarget)
{
    Unk7F0A8614()->m_pTarget = a_pTarget;
    Unk7F0A81DC();
}

void *TUnk7F0A8010::Unk7F0A80D0(ANTCharEntity *a_pTarget)
{
    for (TINT i = 0; i < Unk7F0A7104(); i++) {
        if (m_aEntries[i].m_pTarget == a_pTarget)
            return &m_aEntries[i].m_vPosition;
    }
    return (void *)&TVector4::VEC_ZERO;
}

void TUnk7F0A8010::Unk7F0A8144(ANTWorldEntity *a_pOwner)
{
    for (TINT i = 0; i < Unk7F0A7104(); i++) {
        if (m_aEntries[i].m_pTarget == (ANTCharEntity *)a_pOwner) {
            m_aEntries[i].m_pTarget = TNULL;
            TUnk7F0A8010Iterator oResult;
            TUnk7F0A8010Iterator oIterator(this, i);
            Unk7F0A8644(&oResult, this, &oIterator);
            Unk7F0A81DC();
            break;
        }
    }
}

void TUnk7F0A8010::Unk7F0A81DC()
{
    if (Unk7F0A7104() <= 0)
        return;

    TFLOAT fStart = lbl_801984C8 - s_fFanAngle * 0.5f;
    TFLOAT fStep;
    if (Unk7F0A7104() > 1)
        fStep = s_fFanAngle / (TFLOAT)(Unk7F0A7104() - 1);
    else
        fStep = 0.0f;

    TVector4 vForward = m_pPlayer->Unk7F084050();
    TVector4 *pLook;
    if (m_pPlayer->m_pUnk44C == TNULL)
        pLook = m_pPlayer->Unk7F084640();
    else
        pLook = m_pPlayer->m_pUnk44C->Unk7F084640();
    TVector4 vLook = *pLook;
    TFLOAT fReach = TMath::Max(vLook.x, vLook.z);
    if (fReach > 0.15f)
        vForward.Multiply(fReach + lbl_80195A40);
    else
        vForward.Multiply(lbl_80195A40);
    if (Unk7F0A7104() <= 1)
        vForward.RotateY(lbl_801984C8);
    else
        vForward.RotateY(fStart);

    ANTCharEntity *apTargets[4];
    TINT iCount = 0;
    for (TINT i = 0; i < Unk7F0A7104(); i++) {
        apTargets[iCount] = m_aEntries[i].m_pTarget;
        iCount++;
        m_aEntries[i].m_vPosition = m_pPlayer->m_vTranslation + vForward;
        vForward.RotateY(fStep);
    }

    for (TINT i = 0; i < Unk7F0A7104(); i++) {
        TVector4 vWanted;
        vWanted = m_aEntries[i].m_vPosition - m_pPlayer->m_vTranslation;
        vWanted.Normalise();
        TFLOAT fBest = -2.0f;
        TINT iBest = -1;
        for (TINT j = 0; j < iCount; j++) {
            ANTCharEntity *pTarget = apTargets[j];
            if (pTarget == TNULL)
                continue;
            TVector4 vDirection;
            vDirection = pTarget->m_vTranslation - m_pPlayer->m_vTranslation;
            vDirection.Normalise();
            TFLOAT fDot = vDirection.Unk7F299154(vWanted);
            if (fDot < fBest)
                continue;
            fBest = fDot;
            iBest = j;
        }
        m_aEntries[i].m_pTarget = apTargets[iBest];
        apTargets[iBest] = TNULL;
    }
}

TUnk7F0A8010Entry *TUnk7F0A8010::Unk7F0A8614()
{
    return &m_aEntries[m_iUnk00++];
}

TUnk7F0A8010Iterator::TUnk7F0A8010Iterator(TUnk7F0A8010 *a_pList, TINT a_iIndex)
{
    m_iIndex = a_iIndex;
    m_pList = a_pList;
}

void TUnk7F0A8010::Unk7F0A8644(TUnk7F0A8010Iterator *a_pOut, TUnk7F0A8010 *a_pList,
                               const TUnk7F0A8010Iterator *a_pIterator)
{
    TINT i = a_pIterator->m_iIndex;
    while (i < a_pList->m_iUnk00 - 1) {
        a_pList->m_aEntries[i] = a_pList->m_aEntries[i + 1];
        i++;
    }
    TUnk7F0A8010Entry *pLast = &a_pList->m_aEntries[a_pList->m_iUnk00 - 1];
    TUnk7F0A8010Entry oEmpty;
    *pLast = oEmpty;
    a_pList->m_iUnk00--;
    a_pOut->m_pList = a_pList;
    a_pOut->m_iIndex = a_pIterator->m_iIndex;
}

inline TUnk7F0A8010Entry::TUnk7F0A8010Entry()
{
    m_pTarget = TNULL;
}

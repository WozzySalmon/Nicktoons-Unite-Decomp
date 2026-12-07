// Unit 0x7F109C5C-0x7F10A73C: APlanktonBehaviour (to become
// src/game/APlanktonBehaviour.cpp).

#include <new>
// The original's .rodata has TRenderName's "[ERROR]" message after
// "bad_alloc", then the "centreway" string parsed from APlanktonSchedule.h.
#include "toshi/TRenderName.h"
#include "game/APlanktonBehaviour.h"
#include "game/APlankton.h"
#include "game/APlanktonSchedule.h"
#include "game/AAINavigator.h"
#include "game/ANTWorldEntity.h"
#include "game/ANTCharEntity.h"
#include "game/TUnk80195F00.h"
#include "game/TUnk7F0AEBDCNode.h"
#include "toshi/T2DList.h"
#include "toshi/TMath.h"

TDEFINE_CLASS(APlanktonBehaviour, AEnemyBehaviour, 0x10000, 16);

APlanktonBehaviour::APlanktonBehaviour() {}

APlanktonBehaviour::~APlanktonBehaviour() {}

TBOOL APlanktonBehaviour::Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2)
{
    switch (a_iArg2) {
    case 0xB2: ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x74, -1.0f); break;
    case 0xB5: ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x4E, -1.0f); break;
    case 0xB6: ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x75, -1.0f); break;
    case 0xB3: ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x67, -1.0f); break;
    case 0xB4: ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x68, -1.0f); break;
    case 0xB7: ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x76, -1.0f); break;
    case 0xB8: ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x77, -1.0f); break;
    case 0xB9: ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x78, -1.0f); break;
    case 0xBA: ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x79, -1.0f); break;
    case 0xBB: ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x1D, -1.0f); break;
    default: return AEnemyBehaviour::Unk7F1B9C20(a_iArg1, a_iArg2);
    }
    return 1;
}

void APlanktonBehaviour::Unk7F1B7760()
{
    APlankton *pPlankton = (APlankton *)((TUINT8 *)m_pUnk0C - 0x10);
    if (m_fUnk18 > 0.0f)
        return;
    if (TUnk80195F00::ms_pSingleton->Unk7F23AC40() != 0)
        return;

    Unk7F1B8028();
    pPlankton->Unk7F107A98();
    TINT iSchedule = 0x8A;
    switch (pPlankton->m_iUnk428) {
    case 0: break;
    case 1: iSchedule = 0x8B; break;
    case 2: iSchedule = 0x8C; break;
    }
    if (pPlankton->Unk7F1072A0() == 1)
        iSchedule = 0x8D;

    APlanktonSchedule *pSchedule = ((ANTWorldEntity *)m_pUnk0C)->FindComponent<APlanktonSchedule>();
    pSchedule->Unk7F1C1548(iSchedule);
}

TBOOL APlanktonBehaviour::Unk7F0C14B8(ANTWorldEntity *a_pTarget, TINT a_iUnk)
{
    if (a_pTarget == TNULL)
        return TFALSE;

    TVector4 vDir = a_pTarget->m_vTranslation - ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation;
    vDir.NormaliseXZ();

    APlankton *pPlankton = (APlankton *)((TUINT8 *)m_pUnk0C - 0x10);
    if (pPlankton->m_iUnk428 == 2) {
        // Keep the direction between the floorway points on either side.
        TVector4 v0 = pPlankton->GetFloorway(1) - pPlankton->GetFloorway(0);
        TVector4 v1 = pPlankton->GetFloorway(5) - pPlankton->GetFloorway(0);
        TVector4 v2 = pPlankton->GetFloorway(3) - pPlankton->GetFloorway(0);
        v0.NormaliseXZ();
        v1.NormaliseXZ();
        v2.NormaliseXZ();
        TFLOAT fA = TMath::AngleBetweenXZ(v0, v2);
        TFLOAT fB = TMath::AngleBetweenXZ(v2, v1);
        TFLOAT fC = TMath::AngleBetweenXZ(vDir, v2);
        TFLOAT fD = TMath::AngleBetweenXZ(v2, vDir);
        const TVector4 &rDir = vDir;
        TFLOAT fCross = v2.x * rDir.z - v2.z * rDir.x;
        if (!(fCross >= 0.0f)) {
            if (!(fC >= fA))
                vDir = v0;
        } else if (!(fCross <= 0.0f)) {
            if (!(fD >= fB))
                vDir = v1;
        }
    }

    TBOOL bResult;
    if (a_iUnk == 0) {
        bResult = !((ANTWorldEntity *)m_pUnk0C)->m_oComponents.m_pNavigator->FaceDirection(vDir);
    } else {
        ((ANTWorldEntity *)m_pUnk0C)->m_oComponents.m_pMotor->Unk25(vDir);
        bResult = TTRUE;
    }
    return bResult;
}

TUnk7F0AEBDCNode *APlanktonBehaviour::Unk7F1B9C6C()
{
    TVector4 oPosition = ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation;
    TUnk7F0AEBDCNode *pBest = TNULL;
    TUnk7F0AEBDCNode *pAlternate = TNULL;
    TFLOAT fBest = -1.0f;
    TFLOAT fAlternate = fBest;

    for (T2DList<TUnk7F0AEBDCNode>::Iterator it = m_pUnk24.Begin(); it != m_pUnk24.End(); it++) {
        ANTCharEntity *pEntity = it->m_pUnk08;
        if (pEntity->Unk7F084688())
            continue;
        if (pEntity->Unk7F080388()) {
            TFLOAT fDistance = TVector4::DistanceSq(oPosition, it->m_pUnk08->m_vTranslation);
            if (fBest == -1.0f || !(fDistance >= fBest)) {
                fBest = fDistance;
                pBest = it;
            }
        } else {
            TFLOAT fDistance = TVector4::DistanceSq(oPosition, it->m_pUnk08->m_vTranslation);
            if (fAlternate == -1.0f || !(fDistance >= fAlternate)) {
                pAlternate = it;
                fAlternate = fDistance;
            }
        }
    }

    if (pBest != TNULL)
        return pBest;
    if (pAlternate != TNULL)
        return pAlternate;
    Unk7F0C35D4();
    return (TUnk7F0AEBDCNode *)Unk7F1B9280();
}

TBOOL APlanktonBehaviour::Unk7F0C227C(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iUnk)
{
    if (a_iUnk == -1)
        a_iUnk = ((ANTCharEntity *)m_pUnk0C)->m_iUnk174;
    if (a_iUnk == 0x1C) {
        *a_pf1 = 0.0f;
        *a_pf2 = 3.5f;
        *a_pf3 = 1.0f;
        return 1;
    }
    return AEnemyBehaviour::Unk7F0C227C(a_pf1, a_pf2, a_pf3, -1);
}

TFLOAT APlanktonBehaviour::UnkStripped() { return -1.0f; }


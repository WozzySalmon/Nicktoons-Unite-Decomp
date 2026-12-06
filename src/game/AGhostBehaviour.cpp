// Unit 0x7F0D9524-0x7F0DADD4: AGhostBehaviour (the base of the ghost
// behaviours). The class registration is written out because the original
// has its constructor between the create functions and the class functions.
#include <new>
// This header's "[ERROR] %s is to long..." is in the original's .rodata,
// between "bad_alloc" and the constructor's floats.
#include "toshi/TRenderName.h"
#include "game/AGhostBehaviour.h"
#include "game/AGhost.h"
#include "game/AGhostSchedule.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ANTWorldEntity.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk7F1C2928.h"
#include "game/TUnk7F0AEBDCNode.h"
#include "game/AEntityHash.h"
#include "game/ARandom.h"
#include "game/AEnemy.h"
#include "toshi/TVector4.h"
#include "toshi/TMath.h"
#include "toshi/TRef.h"

#include "game/TUnk7F076068.h"

TClass *AGhostBehaviour::GetClass() const { return &ms_oClass; }
TObject *AGhostBehaviour::CreateTObject() { return new AGhostBehaviour(); }
TObject *AGhostBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGhostBehaviour(); }

AGhostBehaviour::AGhostBehaviour()
{
    m_iUnk120 = 2;
    m_pUnk124 = TNULL;
    m_fUnkCC = 4.0f;
    m_fUnk18 = 0.0f;
}

extern TUnk7F1C2928 g_oAGhostBehaviourTasks;

void AGhostBehaviour::InitialiseClass() { g_oAGhostBehaviourTasks.Unk7F1C296C(); }
void AGhostBehaviour::DeinitialiseClass() { g_oAGhostBehaviourTasks.Unk7F1C29DC(); }

TClass AGhostBehaviour::ms_oClass("AGhostBehaviour", &AEnemyBehaviour::ms_oClass, AGhostBehaviour::CreateTObject,
                                  AGhostBehaviour::CreateTObjectInPlace, AGhostBehaviour::InitialiseClass,
                                  AGhostBehaviour::DeinitialiseClass, 0x10000, sizeof(AGhostBehaviour), 16);

TUnk7F1C2928 g_oAGhostBehaviourTasks;

AEnemy *AGhostBehaviour::Unk7F0D9640()
{
    // The behaviour sits at +0x20 of its owner component; the AEnemy part
    // of the entity starts 0x10 before that component (docs/prodg_notes.md).
    return (AEnemy *)((TUINT8 *)m_pUnk0C - 0x10);
}

void AGhostBehaviour::Unk7F1B9C00(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x30:
    case 0x31:
    case 0x33:
    case 0x34:
        AEnemyBehaviour::Unk7F1B9C00(a_iUnk);
        break;
    }
}

void AGhostBehaviour::Unk7F1B7740(TINT a_iUnk, void *a_pUnk)
{
    if (a_iUnk == 0x34 && a_pUnk != TNULL) {
        Unk7F0D9640();
        static_cast<AGhost *>(Unk7F0D9640())->Unk7F0D7B20(3);
    }
    if (a_iUnk == 0x33 && a_pUnk != TNULL) {
        if (m_pUnk124 != TNULL) {
            ((TObject *)m_pUnk124)->Delete();
            if (((TObject *)m_pUnk124)->GetClass()->IsA(&AZombieBase::ms_oClass) == TTRUE)
                ((AZombieBase *)m_pUnk124)->Unk7F1A63CC((ANTCharEntity *)m_pUnk0C);
        }
        AAnimatableObject *pAnim = static_cast<ANTWorldEntityAnimated *>(Unk7F0D9640())->m_pAnimD0;
        {
            TRef<AModelInstance> oModel(pAnim->GetModelRef());
            oModel->Unk7F05C5A0(1.0f);
        }
        Unk7F0D9640();
        static_cast<AGhost *>(Unk7F0D9640())->Unk7F0D7B20(3);
    }
    if (a_iUnk == 0x30) {
        AEnemyBehaviour::Unk7F1B7740(0x30, a_pUnk);
    } else if (a_iUnk == 0x31) {
        ((ANTCharEntity *)m_pUnk0C)->m_iUnk180 = 0;
        AEnemyBehaviour::Unk7F1B7740(0x31, a_pUnk);
    } else if (a_iUnk >= 0x11 && a_iUnk <= 0x12) {
        ((AEnemyBehaviour *)this)->Unk7F0C16F8();
    } else if (a_iUnk == 0x34) {
        ANTCharEntity *pEntity = (ANTCharEntity *)m_pUnk0C;
        ((ANTWorldEntity *)m_pUnk0C)->m_oComponents.m_pMotor->Unk13(pEntity->m_fUnk15C * pEntity->m_fUnk160 + pEntity->m_fUnk15C);
        AEnemy *pEnemy = Unk7F0D9640();
        TINT iFlags = static_cast<ANTCharEntity *>(pEnemy)->Unk7F0803CC();
        static_cast<ANTCharEntity *>(pEnemy)->m_iUnk164 = iFlags & ~4;
    } else {
        AAIBehaviour::Unk7F1B7740(a_iUnk, a_pUnk);
    }
}

void AGhostBehaviour::Unk7F1B7760()
{
    if (m_fUnk18 > 0.0f || ((ANTCharEntity *)m_pUnk0C)->Unk7F084624() == 0x83)
        return;
    // m_pUnk0C is the ghost's ANTCharEntity part, 0x10 into the AGhost.
    ANTCharEntity &rOwner = *GetOwner();
    AGhost &rGhost = static_cast<AGhost &>(rOwner);
    if (rGhost.m_iUnk430 == 1) {
        rOwner.FindComponent<AGhostSchedule>()->Unk7F1C1548(0x17);
    } else {
        switch (rGhost.m_iUnk430) {
        case 0:
            Unk7F0D9A58();
            break;
        case 3:
            Unk7F0D9CF4();
            break;
        default:
            rGhost.Unk7F0D7B20(0);
        }
    }
}

void AGhostBehaviour::Unk7F0D9A58()
{
    TINT iSchedule = 1;
    Unk7F1B8028();
    TFLOAT fDistance = Unk7F0C3568();
    ANTCharEntity &rOwner = *GetOwner();
    AGhost &rGhost = static_cast<AGhost &>(rOwner);
    if (IsUnk1CSet(4) && (Unk7F1B9338() == TNULL || !(fDistance <= 25.0f)) && Unk7F1B9C0C() != TNULL) {
        iSchedule = 0xF;
    } else {
        if (Unk7F1B9338() != TNULL && IsUnkC4AtZero()) {
            switch (Unk7F0DA5FC(fDistance)) {
            case 0xD: {
                iSchedule = 0x30;
                ANTCharEntity &rChar = *Unk7F0D9640();
                rChar.Unk7F0803DC(0xD);
                break;
            }
            case 0xC: {
                iSchedule = 0x31;
                ANTCharEntity &rChar = *Unk7F0D9640();
                rChar.Unk7F0803DC(0xC);
                break;
            }
            case 5:
                iSchedule = 0x12;
                break;
            default:
                iSchedule = 0xD;
                break;
            }
        } else if (rGhost.m_iUnk40C == 1 && ARandom::GetSingleton()->m_oRandom.GetInt(100) <= 0x1D) {
            iSchedule = 0xF;
        }
    }
    GetOwner()->FindComponent<AGhostSchedule>()->Unk7F1C1548(iSchedule);
}

void AGhostBehaviour::Unk7F0D9CF4()
{
    TINT iSchedule = 1;
    ANTCharEntity &rOwner = *GetOwner();
    AGhost &rGhost = static_cast<AGhost &>(rOwner);
    if (rGhost.m_iUnk414 == 1 && Unk7F0DA7B8() == 0) {
        iSchedule = 0x33;
        rGhost.Unk7F0803DC(0xE);
    }
    if (iSchedule != 1)
        GetOwner()->FindComponent<AGhostSchedule>()->Unk7F1C1548(iSchedule);
    else
        Unk7F0D9A58();
}

TBOOL AGhostBehaviour::Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2)
{
    switch (a_iArg2) {
    case 0x26: ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x1F, -1.0f); break;
    case 0x28: ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x1E, -1.0f); break;
    case 0x29: ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x20, -1.0f); break;
    case 0x4C: ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x32, -1.0f); break;
    case 0x4F: ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x33, -1.0f); break;
    case 0x48: ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x34, -1.0f); break;
    case 0x53: ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x35, -1.0f); break;
    case 0x46: ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(1, -1.0f); break;
    case 0x55: ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x37, -1.0f); break;
    default:
        return AEnemyBehaviour::Unk7F1B9C20(a_iArg1, a_iArg2);
    }
    return TTRUE;
}

TBOOL AGhostBehaviour::Unk7F1B9C28(TINT a_iSchedule, TINT a_iTask, TBOOL a_bFailed) { return TFALSE; }

TINT AGhostBehaviour::Unk7F0C1E2C(TINT a_iArg1, TINT a_iArg2, TINT a_iArg3)
{
    if ((TUINT)((AGhost *)Unk7F0D9640())->m_iUnk430 > 1 && a_iArg2 != 0x11)
        static_cast<AGhost *>(Unk7F0D9640())->Unk7F0D7B20(0);
    return AEnemyBehaviour::Unk7F0C1E2C(a_iArg1, a_iArg2, a_iArg3);
}

TINT AGhostBehaviour::Unk7F0C3610(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    TUnk7F0AEBDCNode *p = Unk7F0C1308(a_iUnk2);
    if (p != TNULL && !g_oAGhostBehaviourTasks.Unk7F1C2A14(p->m_pUnk08)) {
        Unk7F1B9C64(p);
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AGhostBehaviour::Unk7F0C1E6C(TINT a_iUnk1, TINT a_iUnk2, const TVector4 *a_pUnk3)
{
    AEnemy *pEnemy = (AEnemy *)((TUINT8 *)m_pUnk0C - 0x10); // the enemy owner starts 0x10 before its behaviour component
    pEnemy->Unk7F0BE470();
    return TTRUE;
}

void AGhostBehaviour::Unk7F0DA0C4(TINT a_iUnk1, TINT a_iUnk2, const TVector4 *a_pVector) { Unk7F0DAAB0(); }

void AGhostBehaviour::Unk7F1B9C64(TUnk7F0AEBDCNode *a_pTarget)
{
    TUnk7F0AEBDCNode *pOld = m_pUnkC4;
    if (pOld != TNULL)
        g_oAGhostBehaviourTasks.Unk7F1C2D34(pOld->m_pUnk08);
    if (a_pTarget != TNULL)
        g_oAGhostBehaviourTasks.Unk7F1C2C54(a_pTarget->m_pUnk08);
    m_pUnkC4 = a_pTarget;
}

void AGhostBehaviour::Unk7F0DA148()
{
    if (Unk7F1B9338() != TNULL) {
        if (g_oAGhostBehaviourTasks.Unk7F1C2A14((ANTCharEntity *)Unk7F1B9338()))
            g_oAGhostBehaviourTasks.Unk7F1C2D34((ANTCharEntity *)Unk7F1B9338());
    }
}

TBOOL AGhostBehaviour::Unk7F0C227C(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iUnk)
{
    if (a_iUnk == -1)
        a_iUnk = ((ANTCharEntity *)m_pUnk0C)->m_iUnk174;
    TUnk80195B28Inner *pOffsets = TUnk80195B28::ms_pSingleton->m_pUnk8;
    switch (a_iUnk) {
    case 0xD:
        *a_pf1 = pOffsets->m_fUnk0;
        *a_pf2 = pOffsets->m_fUnk4;
        *a_pf3 = pOffsets->m_fUnk8;
        return TTRUE;
    case 0xC:
        *a_pf1 = pOffsets->m_fUnk14;
        *a_pf2 = pOffsets->m_fUnk18;
        *a_pf3 = pOffsets->m_fUnk1C;
        return TTRUE;
    case 0xE: {
        ANTCharEntity &rOwner = *GetOwner();
        TFLOAT fBase = static_cast<AGhost &>(rOwner).m_fUnk418;
        // The target's larger x or z extent (slot 28's vector) is added.
        TFLOAT fOffset = 0.0f;
        if (m_pUnk124 != TNULL) {
            TVector4 v = *((ANTWorldEntity *)m_pUnk124)->Unk7F084640();
            fOffset = v.z;
            if (!(v.z >= v.x))
                fOffset = v.x;
        }
        TFLOAT f = fBase + fOffset;
        *a_pf1 = f;
        *a_pf2 = f + 1.0f;
        *a_pf3 = 0.4f;
        return TTRUE;
    }
    default:
        return AEnemyBehaviour::Unk7F0C227C(a_pf1, a_pf2, a_pf3, -1);
    }
}

TINT AGhostBehaviour::Unk7F0C35EC()
{
    switch (((ANTCharEntity *)m_pUnk0C)->m_iUnk174) {
    case 0xD:
        return ((TINT *)TUnk80195B28::ms_pSingleton->m_pUnk4)[4];
    case 0xC:
        return ((TINT *)TUnk80195B28::ms_pSingleton->m_pUnk4)[5];
    case 0xE:
        return ((TINT *)TUnk80195B28::ms_pSingleton->m_pUnk4)[6];
    default:
        return 6;
    }
}

TINT AGhostBehaviour::Unk7F0DA5FC(TFLOAT a_fDistance)
{
    if (a_fDistance < 0.0f || Unk7F1B9338() == TNULL)
        return -1;
    ANTCharEntity &rOwner = *GetOwner();
    if (static_cast<AGhost &>(rOwner).m_iUnk430 == 0 &&
        ((ANTCharEntity *)Unk7F1B9338())->Unk7F0803B8() == TNULL)
        return 0xC;
    if (((ANTCharEntity *)Unk7F1B9338())->Unk7F0803B8() != TNULL)
        return 0xD;
    // 0xC beyond the first range, 0xD inside the second (and 75% of the
    // time between them). When slot 48 gives more than 1 for id 0x31, 0xC
    // becomes 0xD, or 5 in 60% of cases.
    TINT i;
    TUnk80195B28Inner *pRanges = TUnk80195B28::ms_pSingleton->m_pUnk8;
    if (!(a_fDistance > pRanges->m_fUnk10 * pRanges->m_fUnk10)) {
        if (a_fDistance <= pRanges->m_fUnk20 * pRanges->m_fUnk20)
            i = 0xD;
        else
            i = ARandom::GetSingleton()->m_oRandom.GetInt(100) <= 0x4A ? 0xD : 0xC;
    } else
        i = 0xC;
    TINT iId = i == 0xC ? 0x31 : 0x30;
    if (Unk7F0C17FC(iId, TNULL) > 1 && i == 0xC) {
        i = 0xD;
        if (ARandom::GetSingleton()->m_oRandom.GetInt(100) <= 0x3B)
            i = 5;
    }
    return i;
}

void AGhostBehaviour::Unk7F0DA3AC(TVector4 &a_rOut)
{
    AEnemy *pEnemy = Unk7F0D9640();
    TVector4 vFacing = static_cast<ANTCharEntity *>(pEnemy)->Unk7F084050();
    vFacing.NormaliseXZ();
    TVector4 vSide;
    vSide.Unk7F2995A8(vFacing);
    TVector4 vNormalised = vSide;
    vNormalised.NormaliseXZ();
    TVector4 vStep = vSide;
    vStep.Multiply(TUnk80195B28::ms_pSingleton->m_pUnk0->m_fUnk10);
    for (TINT i = 0; i <= 1; i++) {
        TVector4 vStart = static_cast<ANTWorldEntity *>(pEnemy)->m_vTranslation + vStep;
        TVector4 vHit;
        TINT iOut;
        TFLOAT fDist = 0.0f;
        TUnk7F068444 *pFilter = (TUnk7F068444 *)((ANTWorldEntity *)m_pUnk0C)->m_pUnk20;
        TUnk801958E8::ms_pSingleton->Unk7F063110(vStart,
            *static_cast<ANTCharEntity *>(pEnemy)->Unk7F084640(), vNormalised, &fDist, &vHit, 0.0f, &iOut,
            pFilter, 0, 0, -0x93, 0x27);
        if (iOut == 0) {
            a_rOut = static_cast<ANTWorldEntity *>(pEnemy)->m_vTranslation + vStep;
            return;
        }
        vStep.Multiply(-1.0f);
    }
    a_rOut = TVector4::VEC_ZERO;
}

TINT AGhostBehaviour::Unk7F0DA7B8()
{
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
    TUnk7F076068 oCallback(pOwner);
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(
        &pOwner->m_vTranslation, &uiCount, &oCallback, 0, 0x1F4, 0, 5.0f);
    TVector4 vOrigin = pOwner->m_vTranslation;
    vOrigin.y -= static_cast<ANTCharEntity *>(Unk7F0D9640())->Unk7F084050().y;
    TFLOAT fBest = -1.0f;
    TINT iBest = -1;
    TUnk801958E8 *pWorld = TUnk801958E8::ms_pSingleton;
    for (TUINT i = 0; i < uiCount; i++) {
        if (!Unk7F0DABB8(pResults[i].m_pEntity))
            continue;
        ANTWorldEntity *pEntity = pResults[i].m_pEntity;
        TFLOAT fDistSq = TVector4::DistanceSq(vOrigin, pEntity->m_vTranslation);
        TVector4 vTarget = pEntity->m_vTranslation;
        TFLOAT fY = vTarget.y - static_cast<ANTCharEntity *>(pEntity)->Unk7F084050().y;
        TVector4 vDir(vTarget.x - vOrigin.x, fY - vOrigin.y, vTarget.z - vOrigin.z, vTarget.w);
        TFLOAT fLength = vDir.Magnitude();
        vDir.Divide(fLength);
        if (pWorld->Unk7F063D0C(vOrigin, vDir, fLength, pOwner->m_pUnk20, Unk7F1B9C5C(), 0, -0xB1, 0x27) == TNULL &&
            (fDistSq <= fBest || fBest == -1.0f)) {
            fBest = fDistSq;
            iBest = i;
        }
    }
    if (iBest != -1) {
        m_pUnk124 = pResults[iBest].m_pEntity;
        if (((TObject *)m_pUnk124)->GetClass()->IsA(&AZombieBase::ms_oClass) == TTRUE) {
            m_iUnk120 = 0;
            return 0;
        }
    }
    m_iUnk120 = 2;
    return 2;
}

void AGhostBehaviour::Unk7F0DAAB0()
{
    if (m_iUnk120 == 0) {
        ((AZombieBase *)m_pUnk124)->Unk7F1A63CC((ANTCharEntity *)m_pUnk0C);
        static_cast<AGhost *>(Unk7F0D9640())->m_pUnk42C = m_pUnk124;
        ((ANTWorldEntity *)m_pUnk124)->m_oComponents.m_pMotor->Unk37(0);
    }
    m_pUnk124 = TNULL;
    m_iUnk120 = 2;
}

TBOOL AGhostBehaviour::Unk7F0DAB34(void *a_pEntity)
{
    m_pUnk124 = a_pEntity;
    ANTWorldEntity *pEntity = (ANTWorldEntity *)a_pEntity;
    if (pEntity->IsA(&AZombieBase::ms_oClass)) {
        m_iUnk120 = 0;
        ((AZombieBase *)pEntity)->Unk7F1A54C0((ANTCharEntity *)m_pUnk0C);
        return TTRUE;
    }
    return TFALSE;
}

// Whether the zombie is free for this ghost: not while its 0x2EC timer is
// positive, its spawn type is set (not -1) or it has a ghost, and only if
// Unk7F1A6350 accepts this owner.
TBOOL AGhostBehaviour::Unk7F0DABB8(void *a_pEntity)
{
    AZombieBase *pZombie = (AZombieBase *)a_pEntity;
    if (pZombie->IsA(&AZombieBase::ms_oClass)) {
        TBOOL bResult = TFALSE;
        if (!(pZombie->m_fUnk2EC > 0.0f)) {
            TBOOL bBusy = TFALSE;
            if (pZombie->m_oSpawn.m_iType != -1 || pZombie->m_pGhost != TNULL)
                bBusy = TTRUE;
            if (!bBusy && pZombie->Unk7F1A6350((ANTCharEntity *)m_pUnk0C))
                bResult = TTRUE;
        }
        return bResult;
    }
    return TFALSE;
}


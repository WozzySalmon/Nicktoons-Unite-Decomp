// Unit 0x7F0AFAF8-0x7F0B2868 (was game/Unk7F0AFAF8.cpp):
// APlayerBehaviour (include/game/APlayerBehaviour.h) and the target
// search object at +0x130 (include/game/TUnk7F0B2034.h).

#include <new>
// The original's .rodata has "[ERROR] %s is too long..." and the two
// TTextureFactory HAL names; see game/TUnk7F0AFAF8.h for the strings.
#include "game/TUnk7F068444.h"
#include "game/TUnk7F0AFAF8.h"
#include "game/AJackFenton.h"
#include "game/APlayerBehaviour.h"
#include "game/TUnk7F0B2760.h"
#include "game/AAIBehaviour.h"
#include "game/ADoomsdayTrooper.h"
#include "game/AEnemy.h"
#include "game/AEnemyBoss.h"
#include "game/AGiantClam.h"
#include "game/AAIPathFinder.h"
#include "game/AAIBehaviour.h"
#include "game/AGndMotorComponent.h"
#include "game/AGhostGuard.h"
#include "game/APlayerSchedule.h"
#include "game/APlayerEntity.h"
#include "game/TUnk80195D14.h"

#include "game/TUnk7F1C2928.h"
#include "game/TUnk80195B28.h"
#include "game/TUnk7F0AEBDCNode.h"

#include "game/APropDoor.h"
#include "game/APropSeesaw.h"
#include "game/APropTramp.h"
#include "game/ASyndicateGrunt.h"
#include "game/ATeleportBlocker.h"
#include "game/ARandom.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk80195960.h"
#include "game/ASBL1SandyEscortState.h"
#include "game/AAINetwork.h"
#include "game/TUnk80195D48.h"
#include "game/AAINode.h"
#include "game/TUnk7F1F6A24.h"
#include "toshi/T2DList.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TVector4.h"
#include <string.h>


// Constants this unit owns. The .sdata ones are defined here; the .rodata
// ones are written as literals in the functions that use them.
static TFLOAT s_fAPlayerBehaviourSpeed = 2.0f;
static TFLOAT s_fAPlayerBehaviourBound = 2.0f;
static TFLOAT s_fAPlayerBehaviourAccel = 3.0f;
static TFLOAT s_fAPlayerBehaviourCloseRange = 1.2f;
static TFLOAT s_fAPlayerBehaviourSearchRange = 5.0f;
static TINT s_iAPlayerBehaviourMaxNodes = 20;
static TFLOAT s_fAPlayerBehaviourMaxDistance = 3.402823466e38f;
static TINT s_iAPlayerBehaviourNoHealth = 0x7FFFFFFF;

// Functions of other units, named after their addresses.


TINT Unk7F0768D4(TINT a_iId) __asm__("fn_7F0768D4");
TBOOL Unk7F077700(TINT a_iId) __asm__("fn_7F077700");
TINT Unk7F077050(TINT a_iId) __asm__("fn_7F077050");
TINT Unk7F077784(TINT a_iId) __asm__("fn_7F077784");























TFLOAT Unk7F299154(const TVector4 &a_rVec1, const TVector4 &a_rVec2) __asm__("Unk7F299154__C8TVector4RC8TVector4");

// Globals read by this unit (sdata).
extern TINT *lbl_80195A54 __asm__("lbl_80195A54");
extern TClass *lbl_80195A68[1];
// The most candidate nodes of the target search (100; two floats, 0.5f and
// 1.0f, follow it).
extern TINT lbl_80195A70;
extern TUnk7F0B2034 *lbl_80195A7C __asm__("lbl_80195A7C");








extern TPString8 lbl_80196FC0 __asm__("lbl_80196FC0");

// The 0x10-byte root of the player-target list, in this unit's .bss.
TUnk7F1C2928 s_aAPlayerBehaviourList;
static T2GenericDList::Node s_oAPlayerBehaviourEndNode;

// The three enemy classes whose attributes modify the behaviour's speed,
// followed by the pointer to the matching values. The original's table has
// four words; only the first three are iterated over.
static const TFLOAT s_afAPlayerBehaviourValues[4] = { 1.0f, 0.5f, 0.75f, 0.0f };
static const TAPlayerBehaviourEnemyTable s_oAPlayerBehaviourEnemyTable = {
    { &AEnemyBoss::ms_oClass, &ASyndicateGrunt::ms_oClass, &AGhostGuard::ms_oClass },
    s_afAPlayerBehaviourValues,
};

TClass *APlayerBehaviour::GetClass() const { return &ms_oClass; }
TObject *APlayerBehaviour::CreateTObject() { return new APlayerBehaviour(); }
TObject *APlayerBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APlayerBehaviour(); }

TFLOAT APlayerBehaviour::Unk7F1B9C38()
{
    TFLOAT fResult = 1.0f;
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
    const TClass *const *pEnd = s_oAPlayerBehaviourEnemyTable.m_aClasses + 2;
    const TClass *const *p = s_oAPlayerBehaviourEnemyTable.m_aClasses;
    TINT iOffset = 0;
    do {
        TClass *pClass = pOwner->GetClass();
        if (pClass->IsA(*p) != 0) {
            fResult = s_oAPlayerBehaviourEnemyTable.m_pValues[iOffset / 4];
            break;
        }
        iOffset += 4;
        p++;
    } while (p <= pEnd);
    if (m_pUnk12C == pOwner)
        return 99.0f;
    return fResult;
}

void APlayerBehaviour::InitialiseClass()
{
    s_aAPlayerBehaviourList.Unk7F1C296C();
}

void APlayerBehaviour::DeinitialiseClass()
{
    s_aAPlayerBehaviourList.Unk7F1C29DC();
}

APlayerBehaviour::APlayerBehaviour()
    : m_iUnkF0(0), m_vUnk100(TVector4::VEC_ZERO), m_vUnk110(TVector4::VEC_ZERO), m_fUnk120(0.0f), m_iUnk124(0),
      m_pUnk128(TNULL), m_pUnk12C(TNULL)
{
    m_fUnkCC = 2.0f;
    TFLOAT fSpeed = m_fUnkCC;
    m_fUnkD0 = Unk7F1B9C14() + fSpeed;
    TUtil::MemClear(m_afUnkE0, 0x10);
}

APlayerBehaviour::~APlayerBehaviour()
{
}

void APlayerBehaviour::Unk7F1B9C00(TINT a_iUnk)
{
    if (a_iUnk == 0x70)
        ((ANTCharEntity *)m_pUnk0C)->m_fUnk160 = 0.5f;
}

void APlayerBehaviour::Unk7F1B7740(TINT a_iUnk, void *a_pUnk)
{
    ((ANTCharEntity *)m_pUnk0C)->m_fUnk160 = 0.0f;
    AAIBehaviour::Unk7F1B7740(a_iUnk, a_pUnk);
}

TINT APlayerBehaviour::Unk7F0AFDF0()
{
    if (m_iUnkF0 != 0)
        return 0;
    void *pFound = TNULL;
    TUnk801958E8 *pWorld = TUnk801958E8::ms_pSingleton;
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
    // The collision query reads the owner's filter from two virtual slots;
    // those slots are not declared by ANTWorldEntity.h yet.
    TVector4 vFilter = TVector4::VEC_ZERO;
    pWorld->Unk7F062DA0(vFilter, TNULL, pOwner->m_pUnk20, &pFound, 2, -177, 0x27);
    if (pFound != TNULL)
        return 0;
    if ((pOwner->m_ucUnkB8 & 0x10) != 0 || m_fUnk120 > 2.0f)
        return 0;
    TFLOAT fBest = 2.0f;
    const TVector4 *pBoxes = TUnk80195960::ms_pSingleton->m_pUnk164->m_aBoxes;
    for (TINT i = 0; i < 4; i++) {
        const TVector4 &rBox = pBoxes[i];
        TFLOAT fDist = pOwner->m_vTranslation.x * rBox.x + pOwner->m_vTranslation.y * rBox.y +
                       pOwner->m_vTranslation.z * rBox.z - rBox.w;
        if (fDist < fBest)
            fBest = fDist;
    }
    if (fBest <= s_fAPlayerBehaviourBound) {
        m_fUnk120 = s_fAPlayerBehaviourSpeed;
        if (Unk7F0B1CB0() != 0)
            return 1;
        return 2;
    }
    return 0;
}

void APlayerBehaviour::Unk7F1B7760()
{
    if (m_iUnkF0 == 0)
        ;
    else if (m_iUnkF0 == 1) {
        Unk7F0B1AA0();
        return;
    }
    Unk7F0B1334();
}

void APlayerBehaviour::Unk9(TFLOAT a_fDeltaTime)
{
    AAIBehaviour::Unk9(a_fDeltaTime);
    for (TINT i = 0; i < 4; i++)
        m_afUnkE0[i] -= a_fDeltaTime;
    if (((ANTWorldEntity *)m_pUnk0C)->m_ucUnkB8 & 0x10)
        m_fUnk120 = s_fAPlayerBehaviourSpeed;
    else
        m_fUnk120 -= a_fDeltaTime;
}

void APlayerBehaviour::Unk7F1B8028()
{
    TBOOL bFound = TFALSE;
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->m_apPlayers[i];
        if (pPlayer != TNULL && pPlayer->Unk7F07FAA4() && pPlayer->m_pUnk16C != TNULL &&
            Unk7F0B121C() &&
            (pPlayer->Unk7F07FAA4() || pPlayer->m_fUnk178 <= 4.0f) &&
            pPlayer->Unk7F07FAA4()) {
            bFound = TTRUE;
            m_afUnkE0[i] = s_fAPlayerBehaviourAccel;
        } else if (pPlayer != TNULL && pPlayer->Unk7F07FAA4()) {
            bFound = TTRUE;
        }
    }
    if (bFound != TFALSE)
        m_oFlags1C.m_Values[0] |= 8;
    else
        m_oFlags1C.m_Values[0] &= ~8;
    AAIBehaviour::Unk7F1B8028();
    TFLOAT fBase = (m_oFlags1C.m_Values[0] & 0x10) ? 2.0f : -1.0f;
    m_fUnkCC = fBase;
    m_fUnkD0 = 0.0f;
    if (m_pUnk12C != TNULL && ((ANTCharEntity *)m_pUnk12C)->m_pUnk16C != TNULL)
        m_pUnk12C = TNULL;
}

TINT APlayerBehaviour::Unk7F1B91EC(ANTCharEntity *a_pEntity)
{
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
    if ((pOwner->m_ucUnkB8 & 0x10) == 0)
        return 0;
    TClass *pClass = pOwner->GetClass();
    if (pClass->IsA(&ADoomsdayTrooper::ms_oClass) != 0) {
        ADoomsdayTrooper *pTrooper = (ADoomsdayTrooper *)pOwner;
        if (pTrooper->Unk7F0D0ADC() != 0)
            return 0;
        Unk7F1B91EC(a_pEntity);
        return 0;
    }
    if (pClass->IsA(&AEnemyBoss::ms_oClass) != 0) {
        // AEnemy's list node sits 0x10 bytes before its world entity.
        AEnemyBoss *pBoss = (AEnemyBoss *)(((TUINT8 *)pOwner) - 0x10);
        if (pBoss->Unk7F08470C() != 0)
            return 0;
        Unk7F1B91EC(a_pEntity);
        return 0;
    }
    if (pClass->IsA(&AGiantClam::ms_oClass) != 0 || pClass->IsA(&AJackFenton::ms_oClass) != 0)
        return 0;
    if (pClass->IsA(&AEnemy::ms_oClass) != 0) {
        // AEnemy's list node sits 0x10 bytes before its world entity.
        AEnemy *pEnemy = (AEnemy *)(((TUINT8 *)pOwner) - 0x10);
        if (pEnemy->Unk7F08470C() == 1)
            return 0;
    }
    Unk7F1B91EC(a_pEntity);
    return 0;
}
TINT APlayerBehaviour::Unk7F1B833C(ANTCharEntity *a_pEntity)
{
    TClass *pClass = a_pEntity->GetClass();
    if (pClass->IsA(&ANTCharEntity::ms_oClass) != 0 && a_pEntity->m_iUnk2B4 == 0)
        return 0;
    if (pClass->IsA(&AGiantClam::ms_oClass) != 0 || pClass->IsA(&AJackFenton::ms_oClass) != 0)
        return 0;
    for (TINT i = 0; i < 1; i++) {
        if (lbl_80195A68[i] != TNULL && pClass->IsA(lbl_80195A68[i]) != 0)
            return 1;
    }
    return 0;
}

TBOOL APlayerBehaviour::Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2)
{
    if (a_iArg1 == 0x70 && a_iArg2 == 4) {
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(1, -1.0f);
        return TTRUE;
    }
    return TFALSE;
}

void APlayerBehaviour::Unk7F1B88AC(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk)
{
    if (m_iUnkF0 != 0 || Unk7F077700(a_iId) == 0)
        return;
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
    ANTCharEntity *pChar = (ANTCharEntity *)pOwner;
    if (pChar->m_pUnk16C != TNULL)
        return;
    if (Unk7F077700(a_iId) == 1 && a_pSender->GetClass()->IsA(&ANTCharEntity::ms_oClass) != 0)
        Unk7F1B75E4(5.0f);
    if (Unk7F0B067C() == 0 || a_iId == 0x4A || a_iId == 0x42 || a_iId == 0x52)
        return;
    AAISchedule *pSchedule = pOwner->FindComponent<AAISchedule>();
    if (pSchedule->Unk7F1C168C(0x73) == TFALSE)
        return;
    pSchedule = pOwner->FindComponent<AAISchedule>();
    pSchedule->Unk7F1C168C(4);
    if (pChar->m_fUnk178 > 0.25f)
        return;
    pChar->Unk7F07FAF0();
    TVector4 vDir(a_rcUnk.x - pOwner->m_vTranslation.x, a_rcUnk.y - (pOwner->m_vTranslation.y + 4.0f),
                  a_rcUnk.z - (pOwner->m_vTranslation.z + 8.0f), a_rcUnk.w);
    vDir.NormaliseXZ();
    TVector4 vPos;
    pOwner->Unk7F084724(vPos);
    TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196FC0, vPos, vDir, TTRUE);
    TUnk80195D48::ms_pSingleton->Unk7F1D9870(pChar);
    if (pChar->Unk7F08466C() == 0) {
        TINT iDir = Unk7F077784(a_iId);
        if (iDir == 1) {
            TVector4 vTarget;
            pChar->Unk7F084724(vTarget);
        } else if (iDir == 2 && pChar->GetClass()->IsA(&APlayerEntity::ms_oClass) != 0) {
            ((APlayerEntity *)pChar)->Unk7F0A0190(-Unk7F0768D4(a_iId));
        }
    }
    if (pChar->Unk7F07EA70() != 0)
        return;
    if (&a_rcUnk != TNULL) {
        TVector4 vVec(pOwner->m_vTranslation.x - a_rcUnk.x, pOwner->m_vTranslation.y - a_rcUnk.y,
                      pOwner->m_vTranslation.z - a_rcUnk.z, pOwner->m_vTranslation.w);
        pChar->Unk7F07DD00(Unk7F077050(a_iId), &vVec);
    }
    else if (a_pSender != (TObject *)0x18) {
        TVector4 *pSrc = (TVector4 *)((TUINT8 *)a_pSender + 0x48);
        TVector4 vVec(pOwner->m_vTranslation.x - pSrc->x, pOwner->m_vTranslation.y - pSrc->y,
                      pOwner->m_vTranslation.z - pSrc->z, pOwner->m_vTranslation.w);
        pChar->Unk7F07DD00(Unk7F077050(a_iId), &vVec);
    }
}

TINT APlayerBehaviour::Unk7F0B05B4()
{
    TINT iValue = ((ANTCharEntity *)m_pUnk0C)->m_iUnk180;
    if (iValue > 0x59)
        return lbl_80195A54[0];
    if (iValue > 0x4F)
        return lbl_80195A54[1];
    if (iValue > 0x45)
        return lbl_80195A54[2];
    if (iValue > 0x3B)
        return lbl_80195A54[3];
    if (iValue > 0x31)
        return lbl_80195A54[4];
    if (iValue > 0x27)
        return lbl_80195A54[5];
    if (iValue > 0x1D)
        return lbl_80195A54[6];
    if (iValue > 0x13)
        return lbl_80195A54[7];
    if (iValue > 9)
        return lbl_80195A54[8];
    return lbl_80195A54[9];
}

TBOOL APlayerBehaviour::Unk7F0B067C()
{
    TINT iThreshold = Unk7F0B05B4();
    return ARandom::GetSingleton()->m_oRandom.GetInt(100) < iThreshold;
}

void APlayerBehaviour::Unk7F1B9C64(TUnk7F0AEBDCNode *a_pTarget)
{
    TUnk7F0AEBDCNode *pOld = m_pUnkC4;
    if (pOld != a_pTarget) {
        if (pOld != TNULL)
            s_aAPlayerBehaviourList.Unk7F1C2D34(pOld->m_pUnk08);
        if (a_pTarget != TNULL)
            s_aAPlayerBehaviourList.Unk7F1C2C54(a_pTarget->m_pUnk08);
    }
    m_pUnkC4 = a_pTarget;
}

TUnk7F0AEBDCNode *APlayerBehaviour::Unk7F1B9C6C()
{
    if (m_iUnkF0 != 0)
        return TNULL;
    TUnk7F0AEBDCNodeList::Iterator pNode = m_pUnk24.Begin();
    TUnk7F0AEBDCNodeList::Iterator pEnd = m_pUnk24.End();
    while (pNode != pEnd) {
        TUnk7F0AEBDCNode *pItem = static_cast<TUnk7F0AEBDCNode *>(pNode);
        T2GenericDList::Node *pNext = pNode->m_pNext;
        if (pItem != TNULL) {
            if (s_aAPlayerBehaviourList.Unk7F1C2A14(pItem->m_pUnk08) == 0 ||
                pItem->m_pUnk08 == (ANTCharEntity *)m_pUnk12C)
                return pItem;
        }
        pNode = pNext;
    }
    return TNULL;
}

TFLOAT APlayerBehaviour::Unk7F1B9C44()
{
    TINT iUnk = 1;
    if (!(m_oFlags1C.m_Values[0] & 0x10))
        iUnk = 0;
    if (iUnk != 0)
        return 6.0f;
    return 2.5f;
}

TFLOAT APlayerBehaviour::Unk7F1B9C14()
{
    TINT iUnk = 1;
    if (!(m_oFlags1C.m_Values[0] & 0x10))
        iUnk = 0;
    if (iUnk == 1)
        return 25.0f;
    return 6.0f;
}

void APlayerBehaviour::Unk7F0B0E4C(ANTWorldEntity *a_pCaller)
{
    if (m_iUnkF0 == 0) {
        AAISchedule *pSchedule = ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AAISchedule>();
        pSchedule->Unk7F1C168C(2);
        pSchedule->Unk7F1C1548(2);
    }
}

// Slot 48: sends the owner's schedule to the end of a_pSeesaw farther from a_pEntity.
TBOOL APlayerBehaviour::Unk7F0B0F9C(ANTWorldEntity *a_pEntity, APropSeesaw *a_pSeesaw)
{
    if (m_iUnkF0 != 0)
        return TFALSE;
    AAINode *pA;
    AAINode *pB;
    a_pSeesaw->Unk7F15BEA0(&pA, &pB);
    const TVector4 &rPosition = a_pEntity->m_vTranslation;
    TFLOAT fDistA = TVector4::DistanceSq(rPosition, pA->m_vPosition);
    AAINode *pNode;
    if (!(fDistA <= TVector4::DistanceSq(rPosition, pB->m_vPosition)))
        pNode = pA;
    else
        pNode = pB;
    return ((ANTWorldEntity *)m_pUnk0C)->FindComponent<APlayerSchedule>()->Unk7F0B4634(pNode);
}

TBOOL APlayerBehaviour::Unk7F0B10DC(TINT a_iUnk, void *a_pEntity)
{
    m_pUnk12C = a_pEntity;
    return TTRUE;
}

TINT APlayerBehaviour::Unk7F0B10E8(TBOOL a_bUnk)
{
    if (a_bUnk != 0)
        Unk7F1B8028();
    TBOOL bUnk = TTRUE;
    if (!m_oFlags1C.IsSet(4))
        bUnk = TFALSE;
    if (bUnk != TFALSE && m_pUnk24.IsEmpty() != 0)
        return 1;
    TUINT uiFlags = m_oFlags1C.m_Values[0];
    TBOOL bCanMove = TFALSE;
    if (!(uiFlags & 1)) {
        if ((uiFlags & 0x20) != 0 && (uiFlags & 8) == 0)
            bCanMove = TTRUE;
    }
    if (bCanMove == TFALSE && !(m_oFlags20.m_Values[0] & 4) && Unk7F0B192C() == 0)
        return 0;
    return TUnk80195D14::ms_pSingleton->Unk7F1C6644(((ANTWorldEntity *)m_pUnk0C)->m_vTranslation, 1) != 0;
}

TBOOL APlayerBehaviour::Unk7F0B121C()
{
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
    if (pOwner->m_oComponents.m_pMotor == TNULL)
        return TFALSE;
    if (pOwner->m_oComponents.m_pMotor->GetClass()->IsA(&AGndMotorComponent::ms_oClass) == 0)
        return TFALSE;
    ANTWorldEntity *pChild = ((AGndMotorComponent *)pOwner->m_oComponents.m_pMotor)->m_pUnk8C;
    if (pChild == TNULL)
        return TFALSE;
    TClass *pClass = pChild->GetClass();
    if (pClass->IsA(&APropSeesaw::ms_oClass) != 0 || pClass->IsA(&APropTramp::ms_oClass) != 0 ||
        pClass->IsA(&AAbilityPod::ms_oClass) != 0)
        return TTRUE;
    return TFALSE;
}

void APlayerBehaviour::Unk7F0B1334()
{
    if (m_fUnk18 > 0.0f)
        return;
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
    if (pOwner->Unk7F084614() != 0x83)
        return;
    AAISchedule *pSchedule = pOwner->FindComponent<AAISchedule>();
    TINT iSchedule = 0;
    TBOOL bFlag = (m_oFlags20.m_Values[0] & 4) != 0;
    TBOOL bReady = bFlag;
    if (!bFlag) {
        if ((m_oFlags1C.m_Values[0] & 0x10) != 0 || (m_oFlags1C.m_Values[0] & 8) != 0)
            bReady = TTRUE;
    }
    if (((APlayerEntity *)pOwner)->m_pUnk4E0 != TNULL) {
        iSchedule = 0x74;
    } else if (m_oUnk130.m_bUnkFB8 != 0) {
        if (m_oUnk130.Unk7F0B21B0() != 0) {
            iSchedule = 1;
        } else if (m_oUnk130.m_bUnkFBC == 0) {
            m_fUnk18 = 0.0f;
            return;
        } else {
            ((APlayerEntity *)pOwner)->Unk7F0A33DC();
        }
    } else if (bReady != TFALSE) {
        if ((m_oFlags20.m_Values[0] & 1) != 0 && (m_oFlags1C.m_Values[0] & 2) == 0) {
            if (pSchedule->Unk7F1C1548(0) != 0 && bReady != TFALSE)
                iSchedule = 0x70;
        } else if (Unk7F0B121C() == TFALSE) {
            if (Unk7F0B10E8(0) != 0)
                iSchedule = 2;
            else if (TUnk80195D14::ms_pSingleton->Unk7F1C6A0C() != 0)
                iSchedule = Unk7F0B19B0();
        }
    }
    if (Unk7F0AFDF0() == 1)
        iSchedule = 0;
    T2SList<ANTEntityComponent>::Iterator end = &pOwner->m_oComponentList.m_oRoot;
    T2SList<ANTEntityComponent>::Iterator it = pOwner->m_oComponentList.m_oRoot.Next();
    while (it != end) {
        if (it->GetClass()->IsA(&AAISchedule::ms_oClass) == 1) {
            AAISchedule *pFound = static_cast<AAISchedule *>((ANTEntityComponent *)it);
            pFound->Unk7F1C1548(iSchedule);
            return;
        }
        it++;
    }
    pSchedule->Unk7F1C1548(iSchedule);
}

TBOOL APlayerBehaviour::Unk7F0B192C()
{
    TINT i = 0;
    APlayerEntity **ppPlayer = TUnk80195D14::ms_pSingleton->m_apPlayers.GetArray();
    do {
        APlayerEntity *pPlayer = *ppPlayer++;
        if (pPlayer != TNULL && (APlayerEntity *)m_pUnk0C != pPlayer) {
            if (TVector4::Distance(pPlayer->m_vTranslation, ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation) >= s_fAPlayerBehaviourCloseRange) {
                i++;
                continue;
            }
            return TFALSE;
        }
        i++;
    } while (i <= 3);
    return TTRUE;
}

TINT APlayerBehaviour::Unk7F0B19B0()
{
    TBOOL bUnk = TTRUE;
    if (!(m_oFlags1C.m_Values[0] & 0x10))
        bUnk = TFALSE;
    if (bUnk == TTRUE && m_pUnk24.IsEmpty() == 0)
        return 1;
    if (m_iUnk124 != 0) {
        m_iUnk124 = 0;
        return 2;
    }
    if (Unk7F0B192C() == 0) {
        TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
        for (TINT i = 0; i < 4; i++) {
            APlayerEntity *pPlayer = pPlayers->m_apPlayers[i];
            if (pPlayer != TNULL && (APlayerEntity *)m_pUnk0C != pPlayer &&
                pPlayer->Unk7F080388() == 0)
                pPlayer->m_oComponents.m_pBehaviour->Unk7F0B1A94();
        }
        return 2;
    }
    return 1;
}

void APlayerBehaviour::Unk7F0B1A94() { m_iUnk124 = 1; }

void APlayerBehaviour::Unk7F0B1AA0()
{
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
    T2SList<ANTEntityComponent>::Iterator end = &pOwner->m_oComponentList.m_oRoot;
    T2SList<ANTEntityComponent>::Iterator it = pOwner->m_oComponentList.m_oRoot.Next();
    while (it != end) {
        if (it->GetClass()->IsA(&AAISchedule::ms_oClass) == 1) {
            AAISchedule *pSchedule = static_cast<AAISchedule *>((ANTEntityComponent *)it);
            pSchedule->Unk7F1C1548(0x72);
            return;
        }
        it++;
    }
}

void APlayerBehaviour::Unk7F0B1B84(const TVector4 &a_rStart, const TVector4 &a_rTarget)
{
    APlayerEntity *pPlayer = (APlayerEntity *)m_pUnk0C;
    pPlayer->Unk7F084118(a_rStart);
    pPlayer->Unk7F0A33DC();
    m_iUnkF0 = 1;
    m_vUnk100 = a_rStart;
    m_vUnk110 = a_rTarget;
}

void APlayerBehaviour::Unk7F0B1C28()
{
    ((APlayerEntity *)m_pUnk0C)->Unk7F0A33DC();
    m_iUnkF0 = 0;
    m_vUnk100 = TVector4::VEC_ZERO;
    m_vUnk110 = TVector4::VEC_ZERO;
}

TINT APlayerBehaviour::Unk7F0B1CB0()
{
    if (m_iUnkF0 != 0 || !AAINetwork::IsSingletonCreated())
        return 0;
    m_fUnk120 = s_fAPlayerBehaviourSpeed;
    ANTWorldEntity *pTarget = (ANTWorldEntity *)m_pUnk128;
    if (pTarget != TNULL) {
        const TVector4 *pPosition = TUnk80195960::ms_pSingleton->Unk7F0729A4();
        TFLOAT fRange = TUnk80195960::ms_pSingleton->Unk7F07293C();
        m_oUnk130.Unk7F0B2070(pPosition, lbl_80195A70, pTarget, m_pUnk0C, fRange);
    }
    return 0;
}

TVector4 APlayerBehaviour::Unk7F1B79E8(APlayerEntity **a_ppPlayer, TFLOAT *a_pfDistance)
{
    APlayerEntity *pBest = TNULL;
    TINT iBest = s_iAPlayerBehaviourNoHealth;
    TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = pPlayers->m_apPlayers[i];
        if (pPlayer != TNULL && pPlayer->Unk7F080388() != 0 && pPlayer->Unk7F0A69E0() < iBest) {
            iBest = pPlayer->Unk7F0A69E0();
            pBest = pPlayer;
        }
    }
    if (pBest != (APlayerEntity *)m_pUnk128) {
        if (m_pUnk128 != TNULL)
            ((APlayerEntity *)m_pUnk128)->Unk7F0A69BC((ANTWorldEntity *)m_pUnk0C);
        m_pUnk128 = pBest;
        if (m_pUnk128 != TNULL)
            ((APlayerEntity *)m_pUnk128)->Unk7F0A6998((ANTCharEntity *)m_pUnk0C);
    }
    if (m_pUnk128 != TNULL)
        return *(TVector4 *)((APlayerEntity *)m_pUnk128)->Unk7F0A6A04((ANTCharEntity *)m_pUnk0C);
    return ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation;
}

TFLOAT APlayerBehaviour::Unk7F1B9C50()
{
    TFLOAT fResult = 1.5f;
    if (m_iUnkD4 != -1) {
        APlayerEntity *pPlayer = (m_iUnkD4 <= 3)
            ? TUnk80195D14::ms_pSingleton->m_apPlayers[m_iUnkD4] : TNULL;
        if (pPlayer != TNULL) {
            TClass *pClass = pPlayer->GetClass();
            TVector4 oPos = pPlayer->m_vTranslation;
            if (oPos.z > 0.15f)
                fResult = oPos.z + 3.0f;
        }
    }
    return fResult;
}

void APlayerBehaviour::SetUnk10(TINT a_iUnk)
{
    m_iUnk10 = a_iUnk;
    if (a_iUnk == 0 && m_pUnk128 != TNULL) {
        ((APlayerEntity *)m_pUnk128)->Unk7F0A69BC((ANTWorldEntity *)m_pUnk0C);
        m_pUnk128 = (void *)a_iUnk;
    }
}

void APlayerBehaviour::Unk8()
{
    if (m_pUnk128 != TNULL) {
        ((APlayerEntity *)m_pUnk128)->Unk7F0A69BC((ANTWorldEntity *)m_pUnk0C);
        m_pUnk128 = TNULL;
    }
    TUnk7F0B2034 *pUnk = &m_oUnk130;
    if (pUnk->m_bUnkFB8 != 0)
        pUnk->Unk7F0B2194();
    AAIBehaviour::Unk8();
}

TUnk7F0B2034::TUnk7F0B2034()
{
    m_pUnkFD0 = TNULL;
    m_fUnkFD4 = s_fAPlayerBehaviourMaxDistance;
    m_pUnkFAC = TNULL;
    m_pUnkFB0 = TNULL;
    m_pUnkFB4 = TNULL;
    m_bUnkFB8 = 0;
    m_bUnkFBC = 0;
}

TUnk7F0B2034::~TUnk7F0B2034()
{
    if (lbl_80195A7C == this)
        lbl_80195A7C = TNULL;
}

void TUnk7F0B2034::Unk7F0B2070(const TVector4 *a_pPosition, TINT a_iMaxNodes, ANTWorldEntity *a_pOwner, void *a_pBehaviour, TFLOAT a_fRange)
{
    m_oNodes.Clear();
    AAINetwork::GetSingleton()->GetClosestNodes(*a_pPosition, m_oNodes, a_iMaxNodes, a_fRange, 0x80);
    m_pUnkFAC = AAINetwork::GetSingleton()->GetClosestNode(a_pOwner->m_vTranslation, s_fAPlayerBehaviourSearchRange, TNULL, 0);
    if (m_pUnkFAC != TNULL) {
        if (a_pPosition != TNULL && ((TUnk7F01F518 *)m_pUnkFAC)->Unk7F01F974(((AAINode *)m_pUnkFAC)->m_vPosition) == TNULL)
            m_pUnkFAC = TNULL;
    }
    m_pUnkFB4 = a_pBehaviour;
    m_pUnkFB0 = a_pOwner;
    m_bUnkFB8 = 1;
    m_fUnkFD4 = s_fAPlayerBehaviourMaxDistance;
    m_bUnkFBC = 0;
    m_pUnkFD0 = TNULL;
    m_itCandidate = m_oNodes.Begin();
}

void TUnk7F0B2034::Unk7F0B2194()
{
    m_bUnkFB8 = 0;
    if (lbl_80195A7C == this)
        lbl_80195A7C = TNULL;
}
TBOOL TUnk7F0B2034::Unk7F0B21B0()
{
    if (lbl_80195A7C != TNULL && this != lbl_80195A7C)
        return TFALSE;
    if (lbl_80195A7C == TNULL)
        lbl_80195A7C = this;
    if (m_pUnkFAC == TNULL) {
        m_bUnkFBC = 0;
        Unk7F0B2194();
        return TFALSE;
    }
    AAINetwork::ClosestNodes::Iterator itEnd = m_oNodes.End();
    T2DynamicVector<AAINode *> oVector(&lbl_80197624, 0x20, 0x20);
    AAIPathFinder *pPath = TNULL;
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnkFB4;
    T2SList<ANTEntityComponent>::Iterator end = &pOwner->m_oComponentList.m_oRoot;
    T2SList<ANTEntityComponent>::Iterator it = pOwner->m_oComponentList.m_oRoot.Next();
    while (it != end) {
        if (it->GetClass()->IsA(&AAIPathFinder::ms_oClass) == 1) {
            pPath = static_cast<AAIPathFinder *>((ANTEntityComponent *)it);
            break;
        }
        it++;
    }
    TINT iMode = (pPath != TNULL) ? pPath->m_iUnk1C : 0;
    ANTWorldEntity *pTarget = (ANTWorldEntity *)m_pUnkFB0;
    TVector4 vDir = pTarget->m_vTranslation;
    vDir.NormaliseXZ();
    TINT iCount = 0;
    for (;;) {
        if (m_itCandidate.m_iIndex == 0 && m_itCandidate.m_pVector == TNULL)
            break;
        if (iCount >= s_iAPlayerBehaviourMaxNodes) {
            return 1;
        }
        AAINode *pCandidate = m_itCandidate.m_pVector->m_aItems[m_itCandidate.m_iIndex].pNode;
        TBOOL bFound = TFALSE;
        if (pCandidate->m_uiSegmentID == ((AAINode *)m_pUnkFAC)->m_uiSegmentID &&
            (pCandidate->m_uiFlags & 0x100) != 0) {
            bFound = TTRUE;
        } else {
            TVector4 vDelta = pTarget->m_vTranslation;
            vDelta.x -= pCandidate->m_vPosition.x;
            vDelta.y -= pCandidate->m_vPosition.y;
            vDelta.z -= pCandidate->m_vPosition.z;
            vDelta.NormaliseXZ();
            if (vDelta.Unk7F299154(vDir) >= -0.3f &&
                ((TUnk7F01F518 *)m_pUnkFAC)->Unk7F01F974(((AAINode *)m_pUnkFAC)->m_vPosition) != TNULL) {
                bFound = TTRUE;
            }
        }
        if (bFound != TFALSE) {
            TFLOAT fOut = 0.0f;
            if (AAINetwork::GetSingleton()->FindPath(pCandidate, (AAINode *)m_pUnkFAC, &oVector, pOwner, iMode, 0,
                                                     &fOut) != TFALSE) {
                void *pFilter = TNULL;
                TUnk801958E8::ms_pSingleton->Unk7F062DA0(pCandidate->m_vPosition,
                            TNULL, (void *)pOwner,
                            &pFilter, 2, -177, 0x27);
                bFound = TFALSE;
            }
            if (bFound != TFALSE) {
                m_pUnkFD0 = pCandidate;
                m_fUnkFD4 = fOut;
            }
        }
        if (m_pUnkFD0 != TNULL) {
            m_vUnkFC0 = m_pUnkFD0->m_vPosition;
            m_bUnkFBC = 1;
            break;
        }
        if (m_pUnkFB0 != TNULL) {
            TVector4 vPos = ((ANTWorldEntity *)m_pUnkFB0)->m_vTranslation;
            AAINetwork::GetSingleton()->GetClosestNode(vPos, s_fAPlayerBehaviourSearchRange, TNULL, 0);
        }
        iCount++;
        m_itCandidate.m_iIndex++;
    }
    Unk7F0B2194();
    return TFALSE;
}

TClass APlayerBehaviour::ms_oClass("APlayerBehaviour", &AAIBehaviour::ms_oClass, APlayerBehaviour::CreateTObject, APlayerBehaviour::CreateTObjectInPlace,
                                   APlayerBehaviour::InitialiseClass, APlayerBehaviour::DeinitialiseClass, 0x10000,
                                   sizeof(APlayerBehaviour), 16);

// Written after the class registration so that GCC emits it after the
// static initialiser, as in the original unit.
TBOOL TUnk7F0B2760::Unk7F0B2760(ANTWorldEntity *a_pEntity)
{
    // a_pEntity is a collision object: its owner is at 0x34.
    TObject *pObject = ((TUnk7F068444 *)a_pEntity)->m_pUnk34;
    if (pObject->GetClass()->IsA(&ATeleportBlocker::ms_oClass) == 0)
        return TFALSE;
    ATeleportBlocker *pBlocker = static_cast<ATeleportBlocker *>(static_cast<ANTWorldEntity *>(pObject));
    if ((pBlocker->m_iUnkD0 != 0 && m_iUnk08 == 0) ||
        (pBlocker->m_iUnkD4 != 0 && m_iUnk0C == 0)) {
        m_bUnk04 = 1;
        return TTRUE;
    }
    return TFALSE;
}


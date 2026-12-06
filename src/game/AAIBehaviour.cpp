// Unit 0x7F1B73E4-0x7F1B9EFC: AAIBehaviour, the base of the game's AI
// behaviours. Its enemies, their pool and the timers are the ones of
// OpenToshi's AAIBehaviour; the pool's virtual functions are OpenToshi's
// TUnk7F1B9D9C's.
#include <new>
// Nothing here calls these, but the original's .rodata has their strings.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"

#include "game/AAIBehaviour.h"
#include "toshi/TUnk7F1B9D9C.h"
#include "game/AAISchedule.h"
#include "game/AAINavigator.h"
#include "game/AAIMoveProbe.h"
#include "game/ARandom.h"
#include "game/ANTWorldEntity.h"
#include "game/ANTCharEntity.h"
#include "game/AEnemyBoss.h"
#include "game/TUnk7F0AEBDCNode.h"
#include "game/TUnk80195B28.h"
#include "game/TUnk80195D14.h"
#include "game/AEntityHash.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk7F063540.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"

extern const TFLOAT lbl_80195CC8;
extern const TFLOAT lbl_80195CCC;
extern const TINT lbl_801984F8[8];
TBOOL Unk7F07768C(TINT a_iId) __asm__("fn_7F07768C");
TINT Unk7F095B70(TINT *a_piRecords) __asm__("Unk7F095B70__12TUnk7F0958F0");
TINT Unk7F095A74(TINT *a_piRecords, TVector4 *a_pOut, TINT a_iRecord, void *a_pOwner, TFLOAT a_fRadius) __asm__("Unk7F095A74__12TUnk7F0958F0P8TVector4iif");
void Unk7F095BAC(TINT *a_piRecords, void *a_pOwner) __asm__("Unk7F095BAC__12TUnk7F0958F0i");
APlayerEntity *Unk7F1C68D4(TUnk80195D14 *a_pPlayers, TINT a_iUnk, TINT *a_piIndex, TINT a_iCandidate) __asm__("fn_7F1C68D4");
TINT Unk7F1C7450(TUnk80195D14 *a_pPlayers, TINT a_iIndex, TFLOAT *a_pPosition) __asm__("fn_7F1C7450");
TFLOAT Unk7F1B6EEC(TVector4 &a_rvDirection) __asm__("fn_7F1B6EEC");
void Unk7F1B6F5C(TVector4 &a_rvOut, TFLOAT a_fUnk) __asm__("fn_7F1B6F5C");
TBOOL Unk7F1B6FD8(ANTWorldEntity *a_pOwner, const TVector4 &a_rvOut, ANTWorldEntity *a_pTarget, TFLOAT a_fUnk) __asm__("fn_7F1B6FD8");
void Unk7F28F958(const TVector4 &a_rvStart, const TVector4 &a_rvDir, TVector4 &a_rvOut) __asm__("fn_7F28F958");
ANTWorldEntity *Unk7F1C6644(TUnk80195D14 *a_pPlayers, const TVector4 &a_rvPosition, TINT a_iUnk) __asm__("fn_7F1C6644");
TUnk7F063540Result *Unk7F063D0C(void *a_pWorld, TVector4 *a_pOld, TVector4 *a_pDirection, TFLOAT *a_pMagnitude,
                                TINT a_iUnk, void *a_pCallback, TINT a_iFlags1, TINT a_iFlags2,
                                TINT a_iUnk9);

#include "game/TUnk7F1B93D4.h"
#include "game/TUnk7F1B8028Callback.h"

TDEFINE_CLASS(AAIBehaviour, ANTEntityComponent, 0x10000, 16);

AAIBehaviour::AAIBehaviour()
{
    m_fUnk18 = 0.0f;
    m_uiUnk1C = 0;
    T2GenericDList::Node *pRoot = &m_pUnk24.m_oRoot;
    void *pPool = &m_oEnemyPool;
    void *pObjects = ((TUnk7F1B9D9C *)pPool)->m_aObjects;
    m_uiUnk20 = 0;
    pRoot->m_pNext = pRoot;
    pRoot->m_pPrev = pRoot;
    ((TUnk7F1B9D9C *)pPool)->Initialise(pObjects, 5, 0x18);
    m_pUnkC8 = 0;
    m_fUnkCC = 2.0f;
    m_fUnkD0 = 6.0f;
    m_iUnkD4 = -1;
    m_fUnkDC = 0.0f;
    m_fUnkC0 = 0.0f;
    m_pUnkC4 = TNULL;
    m_fAttackedTimer = 0.0f;
}

AAIBehaviour::~AAIBehaviour()
{
    TUnk7F0AEBDCNodeList *pList = &m_pUnk24;
    while (!pList->IsEmpty()) {
        AAIBehaviourEnemy *pEnemy = (AAIBehaviourEnemy *)pList->Back();
        pEnemy->Remove();
        m_oEnemyPool.Free(pEnemy);
    }
}

void AAIBehaviour::Unk7F1B75E4(TFLOAT a_fTime)
{
    this->m_uiUnk20 |= 4;
    this->m_fAttackedTimer = TMath::Max(this->m_fAttackedTimer, a_fTime);
}

void AAIBehaviour::Unk9(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnk18 <= 0.0f))
        m_fUnk18 -= a_fDeltaTime;
    TFLOAT fNew = m_fUnkCC + a_fDeltaTime;
    m_fUnkCC = fNew;
    if (!(fNew < 0.5f)) {
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F08465C(fNew);
        m_fUnkCC = 0.0f;
    }
    if ((m_uiUnk20 & 4) != 0) {
        m_fAttackedTimer -= a_fDeltaTime;
        if (!(m_fAttackedTimer > 0.0f))
            m_uiUnk20 &= ~4;
    }
    if ((m_uiUnk20 & 0x10) != 0) {
        m_fUnkDC -= a_fDeltaTime;
        if (!(m_fUnkDC > 0.0f))
            m_uiUnk20 &= ~0x10;
    }
}

void AAIBehaviour::Unk7F1B7740(TINT a_iUnk, void *a_pUnk)
{
    if (a_pUnk != TNULL)
        m_fUnk18 = 0.1f;
}

TBOOL AAIBehaviour::Unk7F1B7758() { return TFALSE; }

void AAIBehaviour::Unk7F1B7760()
{
    if (!(m_fUnk18 > 0.0f)) {
        AAISchedule *pSchedule = ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AAISchedule>();
        if (pSchedule != TNULL)
            pSchedule->Unk7F1C1548(0);
    }
}

TVector4 AAIBehaviour::Unk7F1B7858(TFLOAT a_fDeltaTime)
{
    TVector4 vOut;
    ((ANTWorldEntity *)m_pUnk0C)->Unk7F0840F0(vOut);
    TFLOAT fRandom = ARandom::ms_pSingleton->m_oRandom.GetFloat();
    vOut.x += a_fDeltaTime * 2.0f * fRandom - a_fDeltaTime;
    fRandom = ARandom::ms_pSingleton->m_oRandom.GetFloat();
    vOut.y += a_fDeltaTime * 2.0f * fRandom - a_fDeltaTime;
    fRandom = ARandom::ms_pSingleton->m_oRandom.GetFloat();
    vOut.z += a_fDeltaTime * 2.0f * fRandom - a_fDeltaTime;
    return vOut;
}

TVector4 AAIBehaviour::Unk7F1B79E8(TINT *a_piPlayer, TFLOAT *a_pfDistance)
{
    TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
    TINT iCandidate = lbl_801984F8[0];
    if (m_iUnkD4 != -1) {
        iCandidate = Unk7F095B70(&pPlayers->m_aiControllers[0]);
        if (iCandidate <= 1)
            iCandidate = 0;
    }
    TINT iFound = 0;
    APlayerEntity *pPlayer = Unk7F1C68D4(pPlayers, 1, &iFound, iCandidate);
    if (pPlayer == TNULL) {
        if (m_iUnkD4 <= 3)
            pPlayer = pPlayers->GetPlayer(m_iUnkD4);
        iFound = m_iUnkD4;
        if (pPlayer != TNULL && ((ANTWorldEntity *)pPlayer)->Unk7F08469C() == 0)
            pPlayer = Unk7F1C68D4(pPlayers, 1, &iFound, lbl_801984F8[0]);
    }
    if (m_iUnkD4 != -1)
        Unk7F095BAC(&pPlayers->m_aiControllers[m_iUnkD4], m_pUnk0C);

    TINT iRange = 0;
    if (pPlayer != TNULL) {
        iRange = Unk7F1C7450(pPlayers, iFound, &((ANTWorldEntity *)m_pUnk0C)->m_vTranslation.x);
        TVector4 vOut;
        TFLOAT fRadius = ((lbl_80195CCC - lbl_80195CC8) * ARandom::ms_pSingleton->m_oRandom.GetFloat()) + lbl_80195CC8;
        if (Unk7F095A74(&pPlayers->m_aiControllers[iFound], &vOut, iRange, m_pUnk0C, fRadius) != -1) {
            m_iUnkD4 = iFound;
            TINT iPlayer = (iFound <= 3) ? pPlayers->m_aiControllers[iFound] : 0;
            if (a_piPlayer != TNULL)
                *a_piPlayer = iPlayer;
            TMatrix44 oMatrix = ((ANTWorldEntity *)pPlayer)->Unk7F083F24();
            TVector4 vDir;
            TMatrix44::RotateVector(vDir, oMatrix, vDir);
            // The original calls Normalise and stores the length its square
            // root left in f1; NormaliseMag returns the same value.
            if (a_pfDistance != TNULL)
                *a_pfDistance = vDir.NormaliseMag();
            TVector4 vResult;
            {
                TVector4 vOffset;
                if (m_pUnk24.IsEmpty() == 0) {
                    Unk7F1B7DA0();
                } else {
                    void *pTarget = Unk7F1B9338();
                    if (pTarget != TNULL)
                        vOffset = ((ANTWorldEntity *)pTarget)->m_vTranslation;
                    else
                        vOffset = TVector4::VEC_ZERO;
                }
                vDir.Multiply(vOffset);
                vResult = ((ANTWorldEntity *)pPlayer)->m_vTranslation + vDir;
            }
            return vResult;
        }
    }
    if (a_piPlayer != TNULL)
        *a_piPlayer = 0;
    m_iUnkD4 = -1;
    return ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation;
}

void AAIBehaviour::Unk7F1B7DA0()
{
    TVector4 vOut;
    if (m_pUnk24.IsEmpty() != 0)
        return;
    if (Unk7F1B7F84(&vOut) == 0)
        return;
    TFLOAT fMin, fMax;
    this->Unk7F1B7F64(&fMin, &fMax);
    TFLOAT fDist = ((fMax - fMin) * 0.15f) + fMin;
    TVector4 vForward = ((ANTWorldEntity *)m_pUnk0C)->Unk7F084050();
    TVector4 vPos;
    ((ANTWorldEntity *)m_pUnk0C)->Unk7F0840F0(vPos);
    vForward.NormaliseXZ();
    vForward.Multiply(fDist);
    TFLOAT fRandom = ARandom::ms_pSingleton->m_oRandom.GetFloat();
    vForward.RotateY((lbl_801984C8 * 2.0f * fRandom) - lbl_801984C8);
    vOut.x -= vForward.x;
    vOut.y -= vForward.y;
    vOut.z -= vForward.z;
}

void AAIBehaviour::Unk7F1B8028()
{
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
    ANTWorldEntity *pNear = Unk7F1C6644(TUnk80195D14::ms_pSingleton, pOwner->m_vTranslation, 1);
    if (pNear != TNULL) {
        TFLOAT fRadius = m_fUnkCC;
        if (!(TVector4::DistanceSq(pNear->m_vTranslation, pOwner->m_vTranslation) > fRadius * fRadius))
            m_uiUnk20 |= 1;
        else
            m_uiUnk20 &= ~1;
        m_uiUnk20 |= 2;
    } else {
        m_uiUnk20 &= ~3;
    }
    TUnk7F1B8028Callback oCallback;
    oCallback.m_pUnk04 = m_pUnk0C;
    TUINT32 uiCount = 0;
    TFLOAT fSight = m_fUnkCC * m_fUnkCC;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(
        &pOwner->m_vTranslation, &uiCount, &oCallback, 0, 0x1F4, 0, 0.0f);
    for (TUINT32 i = 0; i < uiCount; i++) {
        ANTWorldEntity *pEntity = pResults[i].m_pEntity;
        TFLOAT fDx = pEntity->m_vTranslation.x - pOwner->m_vTranslation.x;
        TFLOAT fDz = pEntity->m_vTranslation.z - pOwner->m_vTranslation.z;
        if (!((fDx * fDx + fDz * fDz) > fSight)) {
            if (pEntity->GetClass()->IsA(&AEnemyBoss::ms_oClass)) {
                if (pEntity->Unk7F084688() == 0) {
                    m_uiUnk20 |= 0x10;
                    m_fUnkDC = 5.0f;
                }
            }
            if (pEntity->Unk7F084614() != 0 && pEntity->Unk7F084674() != 0 &&
                Unk7F1B8344(pEntity) == 0) {
                Unk7F1B83D4(pEntity);
            }
        }
    }
    Unk7F1B9C6C();
    m_fUnkCC = 0.0f;
}

void AAIBehaviour::Unk7F1B83D4(ANTWorldEntity *a_pEntity)
{
    AAIBehaviourEnemy *pEnemy;
    if (this->m_oEnemyPool.GetNumFreeObjects() == 5) {
        pEnemy = (AAIBehaviourEnemy *)this->m_pUnk24.Back();
        pEnemy->Remove();
    } else {
        pEnemy = (AAIBehaviourEnemy *)this->m_oEnemyPool.Malloc(0x18);
        pEnemy->m_pNext = pEnemy;
        pEnemy->m_pPrev = pEnemy;
    }
    pEnemy->m_pEnemy = a_pEntity;
    pEnemy->m_fLostTime = 0.0f;
    pEnemy->m_fThreatRating = 0.0f;
    pEnemy->m_fDistanceSq = TVector4::DistanceSq(((ANTWorldEntity *)this->m_pUnk0C)->m_vTranslation, a_pEntity->m_vTranslation);
    T2GenericDList::Node *pNode = this->m_pUnk24.m_oRoot.m_pNext;
    T2GenericDList::Node *pEnd = &this->m_pUnk24.m_oRoot;
    while (pNode != pEnd) {
        TFLOAT fThreat = pEnemy->m_fThreatRating;
        TFLOAT fOther = ((AAIBehaviourEnemy *)pNode)->m_fThreatRating;
        if (fThreat >= fOther)
            break;
        pNode = pNode->m_pNext;
    }
    pNode = this->m_pUnk24.InsertBefore(T2DList<TUnk7F0AEBDCNode>::Iterator(pNode),
                                        (TUnk7F0AEBDCNode *)pEnemy).m_pNode;
}

TBOOL AAIBehaviour::Unk7F1B854C(const TVector4 &a_rDirection, TFLOAT a_fRadius)
{
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
    if (pOwner == TNULL || (m_uiUnk20 & 2) != 0)
        return TFALSE;
    AAISchedule *pSchedule = pOwner->FindComponent<AAISchedule>();
    AAINavigator *pNavigator = pOwner->FindComponent<AAINavigator>();
    if (pSchedule == TNULL || pNavigator == TNULL || pSchedule->m_iUnk1C == 0)
        return TFALSE;
    TVector4 vGoal = pOwner->m_vTranslation + a_rDirection;
    TINT iResult = pOwner->m_oComponents.m_pMoveProbe->CheckGroundMove(pOwner->m_vTranslation, vGoal, 1);
    TBOOL bFound = TFALSE;
    if (iResult == 5 || (iResult >= 0 && iResult < 3 &&
        !(TVector4::DistanceSq(pOwner->m_vTranslation, vGoal) < a_fRadius * a_fRadius)))
        bFound = TTRUE;
    if (!bFound || pNavigator->Unk7F1BD1FC(vGoal, TNULL, 0.01f, 0) != 0)
        return TFALSE;
    return pSchedule->Unk7F1C0EC0(3) != 0;
}


void AAIBehaviour::Unk7F1B88AC(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk)
{
    if (Unk7F07768C(a_iId) && a_iId != 4 && a_iId != 5) {
        AAISchedule *pSchedule = ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AAISchedule>();
        if (pSchedule != TNULL && pSchedule->Unk7F1C0EC0(4)) {
            pSchedule = ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AAISchedule>();
            if (pSchedule != TNULL)
                pSchedule->Unk7F1C0C58(4, 0);
        }
    }
}

void AAIBehaviour::Unk7F1B8A80()
{
    T2GenericDList::Node *pNode;
    T2GenericDList::Node *pEnd;
    pNode = m_pUnk24.Begin().m_pNode;
    pEnd = m_pUnk24.End().m_pNode;
    T2DList<AAIBehaviourEnemy> oBest;
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
    TVector4 vOwner = pOwner->m_vTranslation;
    vOwner.y -= pOwner->Unk7F084640()->y;
    TUnk801958E8 *pWorld = TUnk801958E8::ms_pSingleton;
    while (pNode != pEnd) {
        T2GenericDList::Node *pNext = pNode->m_pNext;
        AAIBehaviourEnemy *pEnemy = (AAIBehaviourEnemy *)pNode;
        ANTWorldEntity *pEntity = pEnemy->m_pEnemy;
        if (pEntity->Unk7F084688() == 0 && pEntity->Unk7F084614() != 0 &&
            Unk7F1B91EC((ANTCharEntity *)pEntity) == 0) {
            TVector4 vDelta(pEntity->m_vTranslation.x - vOwner.x,
                            pEntity->m_vTranslation.y - vOwner.y,
                            pEntity->m_vTranslation.z - vOwner.z,
                            pEntity->m_vTranslation.w);
            TFLOAT fDist = vDelta.Magnitude();
            vDelta.Divide(fDist);
            TFLOAT fRange = 2.5f;
            TUnk7F063540Result *pHit = Unk7F063D0C(pWorld, &vOwner, &vDelta, &fRange,
                                                   pOwner->m_iUnk24, 0, 0, -0xB1, 0);
            if (!(fRange > m_fUnkCC)) {
                if (pHit != TNULL && static_cast<TObject *>(pHit) == static_cast<TObject *>(pEntity)) {
                    pEnemy->m_fLostTime = 0.0f;
                    T2GenericDList::Node *pBest;
                    T2GenericDList::Node *pBestEnd;
                    pBest = oBest.Begin().m_pNode;
                    pBestEnd = oBest.End().m_pNode;
                    while (pBest != pBestEnd) {
                        if (pEnemy->m_fThreatRating >= ((AAIBehaviourEnemy *)pBest)->m_fThreatRating)
                            break;
                        pBest = pBest->m_pNext;
                    }
                    pBest = oBest.InsertBefore(T2DList<AAIBehaviourEnemy>::Iterator(pBest), pEnemy).m_pNode;
                } else {
                    pEnemy->m_fLostTime += 1.0f;
                    pEnemy->Remove();
                    T2GenericDList::Node *pInsert;
                    T2GenericDList::Node *pInsertEnd;
                    pInsert = oBest.Begin().m_pNode;
                    pInsertEnd = oBest.End().m_pNode;
                    while ((T2GenericDList::Node *)pInsert != pInsertEnd) {
                        if (pEnemy->m_fThreatRating >= ((AAIBehaviourEnemy *)pInsert)->m_fThreatRating)
                            break;
                        pInsert = pInsert->m_pNext;
                    }
                    pInsert = oBest.InsertBefore(T2DList<AAIBehaviourEnemy>::Iterator(pInsert), pEnemy).m_pNode;
                }
            } else {
                pEnemy->Remove();
                Unk7F1B9C6C();
                if (m_pUnkC8 == (TUnk7F1B93D4 *)pEntity)
                    pOwner->Unk7F084810(0, -1.0f);
            }
        }
        pNode = pNext;
    }

    T2GenericDList::Node *pBest;
    T2GenericDList::Node *pBestEnd;
    pBest = oBest.Begin().m_pNode;
    pBestEnd = oBest.End().m_pNode;
    TFLOAT fMinDist = 0.0f;
    while (pBest != pBestEnd) {
        AAIBehaviourEnemy *pEnemy = (AAIBehaviourEnemy *)pBest;
        pEnemy->m_fDistanceSq = TVector4::DistanceSq(pOwner->m_vTranslation, pEnemy->m_pEnemy->m_vTranslation);
        if (!(pEnemy->m_fDistanceSq > fMinDist))
            fMinDist = pEnemy->m_fDistanceSq;
        pBest = pBest->m_pNext;
    }
    pBest = oBest.Begin().m_pNode;
    TFLOAT fScale = 1.0f / fMinDist;
    while (pBest != pBestEnd) {
        AAIBehaviourEnemy *pEnemy = (AAIBehaviourEnemy *)pBest;
        TFLOAT fThreat = 1.0f - (pEnemy->m_fDistanceSq * fScale);
        pEnemy->m_fThreatRating = fThreat * 1.0f;
        pBest = pBest->m_pNext;
    }
    while (m_pUnk24.IsEmpty() == 0) {
        AAIBehaviourEnemy *pEnemy = (AAIBehaviourEnemy *)m_pUnk24.PopBack();
        T2GenericDList::Node *pInsert = (T2GenericDList::Node *)pEnemy;
        T2GenericDList::Node *pInsertEnd = &m_pUnk24.m_oRoot;
        while (pInsert != pInsertEnd) {
            if (pEnemy->m_fThreatRating >= ((AAIBehaviourEnemy *)pInsert)->m_fThreatRating)
                break;
            pInsert = pInsert->m_pNext;
        }
        pInsert = m_pUnk24.InsertBefore(T2DList<TUnk7F0AEBDCNode>::Iterator(pInsert), (TUnk7F0AEBDCNode *)pEnemy).m_pNode;
    }
    m_uiUnk20 &= ~1;
    T2GenericDList::Node *pFirst = m_pUnk24.m_oRoot.m_pNext;
    T2GenericDList::Node *pLast = &m_pUnk24.m_oRoot;
    while (pFirst != pLast) {
        if (!(((AAIBehaviourEnemy *)pFirst)->m_fLostTime > 20.0f))
            m_uiUnk20 |= 1;
        pFirst = pFirst->m_pNext;
    }
    if (m_pUnk24.IsEmpty() == 0)
        m_uiUnk1C |= 0x20;
    m_uiUnk20 &= ~2;
    if (m_pUnk24.IsEmpty() == 0)
        m_uiUnk20 |= 0x20;
    if (Unk7F1B9CA0())
        pOwner->Unk7F084810(0, -1.0f);
}

TINT AAIBehaviour::Unk7F1B91EC(ANTCharEntity *a_pEntity)
{
    ANTCharEntity *pOwner = (ANTCharEntity *)m_pUnk0C;
    if (a_pEntity->Unk7F0803B8() == (void *)1 && pOwner->Unk7F0803B8() == 0) {
        if ((m_uiUnk1C & 0x10) != 0)
            return 1;
    }
    return 0;
}

void AAIBehaviour::Unk7F1B9520(TVector4 &a_rOut, const TVector4 &a_rvTarget, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    TFLOAT fMin, fMax;
    this->Unk7F1B7F64(&fMin, &fMax);
    fMin += a_fUnk2;
    fMax += a_fUnk2;
    TVector4 vDir;
    Unk7F1B6F5C(vDir, a_fUnk1);
    TVector4 vStart = a_rvTarget;
    if (fMin > 0.0f) {
        TVector4 vStep;
        vStep.Multiply(vDir, fMin);
        vStart = a_rvTarget + vStep;
    }
    TVector4 vGoal;
    Unk7F28F958(((ANTWorldEntity *)this->m_pUnk0C)->m_vTranslation, vStart, vGoal);
    TVector4 vStep;
    vStep.Multiply(vDir, fMax);
    vGoal = vGoal + vStep;
    vStep.Multiply(vDir, a_fUnk1);
    a_rOut = vGoal + vStep;
}

void AAIBehaviour::Unk7F1B97F0(TVector4 *a_pOut)
{
    if (m_pUnk24.IsEmpty() != 0)
        return;
    ANTWorldEntity *pEnemy = (ANTWorldEntity *)Unk7F1B9338();
    if (pEnemy == TNULL)
        return;
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
    TVector4 *pSize = pEnemy->Unk7F084640();
    TFLOAT fDist = pSize->z * 1.05f;
    TVector4 vDelta(pOwner->m_vTranslation.x - pEnemy->m_vTranslation.x,
                    pOwner->m_vTranslation.y - pEnemy->m_vTranslation.y,
                    pOwner->m_vTranslation.z - pEnemy->m_vTranslation.z,
                    pOwner->m_vTranslation.w);
    vDelta.NormaliseXZ();
    TFLOAT fAngle = Unk7F1B6EEC(vDelta);
    Unk7F1B9520(*a_pOut, pEnemy->m_vTranslation, fAngle, fDist);
    a_pOut->y -= pOwner->Unk7F0846AC();
    if (Unk7F1B6FD8(pOwner, *a_pOut, pEnemy, 0.1f) == 0) {
        vDelta.NormaliseXZ();
        fAngle = Unk7F1B6EEC(vDelta);
        TFLOAT fRandom = ARandom::ms_pSingleton->m_oRandom.GetFloat();
        fAngle += ((60.0f - -60.0f) * fRandom) + -60.0f;
        fAngle += 360.0f;
        fAngle -= 360.0f;
        Unk7F1B9520(*a_pOut, pEnemy->m_vTranslation, fAngle, fDist);
        a_pOut->y -= pOwner->Unk7F0846AC();
    }
}


TBOOL AAIBehaviour::Unk7F1B7F64(TFLOAT *a_pfMin, TFLOAT *a_pfMax)
{
    *a_pfMin = 0.7f;
    *a_pfMax = 1.0f;
    return TTRUE;
}

TBOOL AAIBehaviour::Unk7F1B7F84(TVector4 *a_pOut)
{
    if (m_pUnk24.IsEmpty() != 0)
        return TFALSE;
    ANTWorldEntity *pTarget = (ANTWorldEntity *)Unk7F1B9338();
    if (pTarget == TNULL)
        return TFALSE;
    *a_pOut = pTarget->m_vTranslation;
    return TTRUE;
}

void AAIBehaviour::Unk7F1B8318()
{
    this->m_uiUnk1C |= 0x10;
    this->m_fUnkDC = 10.0f;
}

TBOOL AAIBehaviour::Unk7F1B8344(ANTWorldEntity *a_pEntity)
{
    T2GenericDList::Node *pNode;
    T2GenericDList::Node *pEnd;
    pNode = this->m_pUnk24.Begin().m_pNode;
    pEnd = this->m_pUnk24.End().m_pNode;
    while (pNode != pEnd) {
        if (((TUnk7F0AEBDCNode *)pNode)->m_pUnk08 == (ANTCharEntity *)a_pEntity)
            return TTRUE;
        pNode = (T2GenericDList::Node *)pNode->m_pNext;
    }
    return TFALSE;
}

TINT AAIBehaviour::Unk7F1B833C(ANTCharEntity *a_pEntity) { return 0; }

T2GenericDList::Node *AAIBehaviour::Unk7F1B9280()
{
    T2GenericDList::Node *pNode;
    T2GenericDList::Node *pEnd;
    pNode = m_pUnk24.Begin().m_pNode;
    pEnd = m_pUnk24.End().m_pNode;
    TUnk7F0AEBDCNode *pBest = TNULL;
    TFLOAT fMin = lbl_801984EC;
    while (pNode != pEnd) {
        TFLOAT fDist = TVector4::DistanceSq(((ANTWorldEntity *)m_pUnk0C)->m_vTranslation,
                                            ((TUnk7F0AEBDCNode *)pNode)->m_pUnk08->m_vTranslation);
        if (!(fDist > fMin)) {
            pBest = (TUnk7F0AEBDCNode *)pNode;
            fMin = fDist;
        }
        pNode = (T2GenericDList::Node *)pNode->m_pNext;
    }
    return (T2GenericDList::Node *)pBest;
}

void *AAIBehaviour::Unk7F1B9338()
{
    if (m_pUnkC4 != TNULL)
        return m_pUnkC4->m_pUnk08;
    return TNULL;
}

TINT AAIBehaviour::Unk7F1B9350(TINT a_iUnk)
{
    TFLOAT fUnk = (TFLOAT)a_iUnk;
    TFLOAT fMin, fMax;
    this->Unk7F1B7F64(&fMin, &fMax);
    if (fUnk - 0.5f > fMax * fMax)
        return 0;
    return (fUnk + 0.5f >= fMin * fMin) ? 1 : 0;
}

TVector4 AAIBehaviour::Unk7F1B93D4()
{
    if (m_pUnkC8 == TNULL)
        return TVector4::VEC_ZERO;
    return m_pUnkC8->m_vTranslation;
}

void AAIBehaviour::Unk7F1B9434()
{
    if (m_pUnkC8 != TNULL)
        m_pUnkC8 = static_cast<TUnk7F1B93D4 *>(m_pUnkC8)->m_pUnkD8;
}

void AAIBehaviour::Unk8()
{
    while (m_pUnk24.IsEmpty() == 0) {
        AAIBehaviourEnemy *pEnemy = (AAIBehaviourEnemy *)m_pUnk24.Back();
        pEnemy->Remove();
        m_oEnemyPool.Free(pEnemy);
    }
    m_uiUnk20 = 0;
    ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0, -1.0f);
    m_fUnk18 = 0.3f;
}

// Inline functions (after the static initialiser in the original).
inline void AAIBehaviour::Unk7F1B9C00(TINT a_iUnk) {}

inline void AAIBehaviour::Unk7F1B9C04(ANTWorldEntity *a_pEntity) { m_pUnkC8 = a_pEntity; }

inline ANTWorldEntity *AAIBehaviour::Unk7F1B9C0C() { return m_pUnkC8; }

inline TFLOAT AAIBehaviour::Unk7F1B9C14() { return 5.0f; }

inline TBOOL AAIBehaviour::Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2) { return TFALSE; }

inline TBOOL AAIBehaviour::Unk7F1B9C28(TINT a_iSchedule, TINT a_iTask, TBOOL a_bFailed) { return TFALSE; }

inline TINT AAIBehaviour::Unk7F1B9C30() { return 0; }

inline TFLOAT AAIBehaviour::Unk7F1B9C38() { return 1.0f; }

inline TFLOAT AAIBehaviour::Unk7F1B9C44() { return 2.5f; }

inline TFLOAT AAIBehaviour::Unk7F1B9C50() { return 1.3f; }

inline void *AAIBehaviour::Unk7F1B9C5C() { return TNULL; }

inline TBOOL AAIBehaviour::Unk7F1B889C() { return TTRUE; }

inline TBOOL AAIBehaviour::Unk7F1B88A4(TINT a_iMoveResult) { return TFALSE; }

inline void AAIBehaviour::Unk7F1B9C64(TUnk7F0AEBDCNode *a_pTarget) { m_pUnkC4 = a_pTarget; }

inline TUnk7F0AEBDCNode *AAIBehaviour::Unk7F1B9C6C() { return (TUnk7F0AEBDCNode *)Unk7F1B9280(); }

inline TBOOL AAIBehaviour::Unk7F1B9CA0()
{
    if (m_pUnkC4 != TNULL && Unk7F1B833C(m_pUnkC4->m_pUnk08) != 0)
        return TFALSE;
    if (m_pUnk24.IsEmpty() != 0)
        return TFALSE;
    return TTRUE;
}

void *TUnk7F1B9D9C::Malloc(TUINT a_uiSize) { return GetObject(); }

void *TUnk7F1B9D9C::Malloc(TUINT a_uiSize, TUINT a_uiAlignment) { return TNULL; }

void TUnk7F1B9D9C::Free(void *a_pPtr) { ReturnObject(a_pPtr); }

TBOOL TUnk7F1B9D9C::CanAllocate(TUINT a_uiSize) const { return m_ppHead != TNULL; }

void *TUnk7F1B9D9C::TryMalloc(TUINT a_uiSize)
{
    TBOOL bCan = 1;
    if (m_ppHead == TNULL)
        bCan = 0;
    if (bCan != 0)
        return GetObject();
    return TNULL;
}

void *TUnk7F1B9D9C::TryMalloc(TUINT a_uiSize, TUINT a_uiAlignment) { return TNULL; }

TUINT TUnk7F1B9D9C::GetUsedSize() { return (5 - GetNumFreeObjects()) * 0x18; }

TUINT TUnk7F1B9D9C::GetCapacity() const { return 0x78; }

TBOOL TUnk7F1B9D9C::IsAddressInPool(const void *a_pAddress) const
{
    const TUINT8 *pStart = m_aObjects;
    TBOOL bRet = 0;
    do {
        if ((const TUINT8 *)a_pAddress < pStart)
            break;
        bRet = (const TUINT8 *)a_pAddress < m_aObjects + sizeof(m_aObjects);
    } while (0);
    return bRet;
}

void TUnk7F1B9D9C::Unk7F1B9D14(TINT a_iFlag)
{
    this->~TUnk7F1B9D9C();
    if ((a_iFlag & 1) != 0)
        TFree(this);
}

TBOOL TUnk7F1B8028Callback::Unk1(ANTWorldEntity *a_pEntity)
{
    a_pEntity->Unk7F084680();
    if (m_pUnk04 == (void *)a_pEntity)
        return TFALSE;
    return TTRUE;
}

// The pool's free-list functions are declared once, in main's AEntityHash.h.
void TUnk7F1B9D9C::Initialise(void *a_pObjects, TINT a_iCount, TINT a_iStride)
{
    static_cast<TUnk7F0760B4 *>(static_cast<void *>(this))->Unk7F29A52C(a_pObjects, a_iCount, a_iStride);
}

TINT TUnk7F1B9D9C::GetNumFreeObjects() const
{
    return static_cast<TUnk7F0760B4 *>(static_cast<void *>(const_cast<TUnk7F1B9D9C *>(this)))->Unk7F29A560();
}

void *TUnk7F1B9D9C::GetObject()
{
    return static_cast<TUnk7F0760B4 *>(static_cast<void *>(this))->Unk7F29A584();
}

void TUnk7F1B9D9C::ReturnObject(void *a_pObject)
{
    static_cast<TUnk7F0760B4 *>(static_cast<void *>(this))->Unk7F29A598(a_pObject);
}


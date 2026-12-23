// Unit 0x7F1B73E4-0x7F1B9EFC: AAIBehaviour, the base of the game's AI
// behaviours. Its enemies, their pool and the timers are the ones of
// OpenToshi's AAIBehaviour; the pool is a T2ObjectPool<AAIBehaviourEnemy, 5>.
#include <new>
// Nothing here calls these, but the original's .rodata has their strings.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"

#include "game/AAIBehaviour.h"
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
#include "game/TUnk7F1B93D4.h"
#include "game/TUnk7F1B8028Callback.h"

extern const TFLOAT lbl_80195CC8;

extern const TFLOAT lbl_80195CCC;

extern const TINT lbl_801984F8;

TBOOL Unk7F07768C(TINT a_iId) __asm__("fn_7F07768C");

APlayerEntity *Unk7F1C68D4(TUnk80195D14 *a_pPlayers, TINT a_iUnk, TINT *a_piIndex, TINT a_iCandidate) __asm__("Unk7F1C68D4__12TUnk80195D14iPii");

TINT Unk7F1C7450(TUnk80195D14 *a_pPlayers, TINT a_iIndex, TFLOAT *a_pPosition) __asm__("Unk7F1C7450__12TUnk80195D14iRC8TVector4");

TFLOAT Unk7F1B6EEC(TVector4 &a_rvDirection) __asm__("fn_7F1B6EEC");

void Unk7F1B6F5C(TVector4 &a_rvOut, TFLOAT a_fUnk) __asm__("fn_7F1B6F5C");

TBOOL Unk7F1B6FD8(ANTWorldEntity *a_pOwner, const TVector4 &a_rvOut, ANTWorldEntity *a_pTarget, TFLOAT a_fUnk) __asm__("fn_7F1B6FD8");

ANTWorldEntity *Unk7F1C6644(TUnk80195D14 *a_pPlayers, const TVector4 &a_rvPosition, TINT a_iUnk) __asm__("Unk7F1C6644__12TUnk80195D14RC8TVector4i");

TUnk7F063540Result *Unk7F063D0C(void *a_pWorld, TVector4 *a_pOld, TVector4 *a_pDirection, TFLOAT *a_pMagnitude,
                                TINT a_iUnk, void *a_pCallback, TINT a_iFlags1, TINT a_iFlags2,
                                TINT a_iUnk9);

TDEFINE_CLASS(AAIBehaviour, ANTEntityComponent, 0x10000, 16);

// The enemy list is kept sorted by threat (OpenToshi's m_Enemies.Push).
static inline T2DList<TUnk7F0AEBDCNode>::Iterator PushEnemy(TUnk7F0AEBDCNodeList &a_rList, AAIBehaviourEnemy *a_pEnemy)
{
    T2DList<TUnk7F0AEBDCNode>::Iterator it;
    for (it = a_rList.Begin(); it != a_rList.End(); ++it) {
        if (AAIBehaviourEnemy::CompareThreat(*a_pEnemy, *(AAIBehaviourEnemy *)it.m_pNode) < 0)
            break;
    }
    return a_rList.InsertBefore(it, (TUnk7F0AEBDCNode *)a_pEnemy);
}

AAIBehaviour::AAIBehaviour()
    : m_fUnk18(0.0f), m_fUnkC0(0.0f), m_pUnkC4(TNULL), m_pUnkC8(TNULL), m_fUnkCC(2.0f), m_fUnkD0(6.0f),
      m_iUnkD4(-1), m_fAttackedTimer(0.0f), m_fUnkDC(0.0f)
{
}

AAIBehaviour::~AAIBehaviour()
{
    while (m_pUnk24.IsEmpty() == 0) {
        AAIBehaviourEnemy *pEnemy = (AAIBehaviourEnemy *)m_pUnk24.Back();
        pEnemy->Remove();
        m_oEnemyPool.DeleteObject(pEnemy);
    }
}

void AAIBehaviour::Unk7F1B75E4(TFLOAT a_fTime)
{
    m_oFlags20.Set(2, TTRUE);
    this->m_fAttackedTimer = TMath::Max(this->m_fAttackedTimer, a_fTime);
}

void AAIBehaviour::Unk9(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnk18 <= 0.0f))
        m_fUnk18 -= a_fDeltaTime;
    TFLOAT fTime = m_fUnkC0 + a_fDeltaTime;
    m_fUnkC0 = fTime;
    if (!(fTime < 0.5f)) {
        Unk7F1B8A80(fTime);
        m_fUnkC0 = 0.0f;
    }
    if (m_oFlags20.IsSet(2)) {
        m_fAttackedTimer -= a_fDeltaTime;
        if (!(m_fAttackedTimer > 0.0f))
            m_oFlags20.m_Values[0] &= ~4;
    }
    if (m_oFlags1C.IsSet(4)) {
        m_fUnkDC -= a_fDeltaTime;
        if (!(m_fUnkDC > 0.0f))
            m_oFlags1C.m_Values[0] &= ~0x10;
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
    if (!(m_fUnk18 > 0.0f))
        ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AAISchedule>()->Unk7F1C1548(0);
}

TVector4 AAIBehaviour::Unk7F1B7858(TFLOAT a_fDeltaTime)
{
    TVector4 vOut;
    ((ANTWorldEntity *)m_pUnk0C)->Unk7F0840F0(vOut);
    vOut.x += ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(-a_fDeltaTime, a_fDeltaTime);
    vOut.z += ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(-a_fDeltaTime, a_fDeltaTime);
    return vOut;
}

// Claims the slot a_iIndex around player a_iPlayer for a_pOwner, or a free
// one; a_rDirection gets its direction. Returns the slot, -1 when all are
// taken. (The name is a guess; written out, the call doesn't keep the
// direction's address in a register as the original does.)
static inline TINT ClaimSlot(TUnk80195D14 *a_pPlayers, TINT a_iPlayer, TVector4 &a_rDirection, TINT a_iIndex,
                             void *a_pOwner, TFLOAT a_fTime)
{
    return a_pPlayers->m_aUnk60[a_iPlayer].Unk7F095A74(&a_rDirection, a_iIndex, a_pOwner, a_fTime);
}

TVector4 AAIBehaviour::Unk7F1B79E8(APlayerEntity **a_ppPlayer, TFLOAT *a_pfDistance)
{
    TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
    TINT iCandidate = lbl_801984F8;
    if (m_iUnkD4 != -1) {
        iCandidate = pPlayers->m_aUnk60[m_iUnkD4].Unk7F095B70();
        if (iCandidate <= 1)
            iCandidate = 0;
    }
    TINT iFound = 0;
    APlayerEntity *pPlayer = Unk7F1C68D4(pPlayers, 1, &iFound, iCandidate);
    if (pPlayer == TNULL) {
        TINT iLast = m_iUnkD4;
        if (iLast <= 3)
            pPlayer = pPlayers->m_apPlayers[iLast];
        iFound = iLast;
        if (!((ANTCharEntity *)pPlayer)->Unk7F080388())
            pPlayer = Unk7F1C68D4(pPlayers, 1, &iFound, lbl_801984F8);
    }
    if (m_iUnkD4 != -1)
        pPlayers->m_aUnk60[m_iUnkD4].Unk7F095BAC(m_pUnk0C);

    if (pPlayer != TNULL) {
        TINT iRange = Unk7F1C7450(pPlayers, iFound, &((ANTWorldEntity *)m_pUnk0C)->m_vTranslation.x);
        TFLOAT fRadius = ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(lbl_80195CC8, lbl_80195CCC);
        TVector4 vDir;
        if (ClaimSlot(pPlayers, iFound, vDir, iRange, m_pUnk0C, fRadius) != -1) {
            m_iUnkD4 = iFound;
            if (a_ppPlayer != TNULL)
                *a_ppPlayer = pPlayers->GetPlayer(iFound);
            TMatrix44 oMatrix = ((ANTWorldEntity *)pPlayer)->Unk7F083F24();
            TMatrix44::RotateVector(vDir, oMatrix, vDir);
            if (a_pfDistance != TNULL) {
                vDir.Normalise();
                vDir *= *a_pfDistance;
                return ((ANTWorldEntity *)pPlayer)->m_vTranslation + vDir;
            }
            if (m_pUnk24.IsEmpty() == 0)
                return ((ANTWorldEntity *)pPlayer)->GetTranslation() + vDir * Unk7F1B9C44();
            return ((ANTWorldEntity *)pPlayer)->GetTranslation() + vDir * Unk7F1B9C50();
        }
    }
    if (a_ppPlayer != TNULL)
        *a_ppPlayer = TNULL;
    m_iUnkD4 = -1;
    return ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation;
}

TBOOL AAIBehaviour::Unk7F1B7DA0(TVector4 *a_pOut)
{
    TVector4 vOffset;
    if (m_pUnk24.IsEmpty() != 0)
        return TFALSE;
    ANTWorldEntity *pTarget = (ANTWorldEntity *)Unk7F1B9338();
    if (pTarget == TNULL)
        return TFALSE;
    TFLOAT fMin, fMax;
    Unk7F1B7F64(&fMin, &fMax);
    TFLOAT fDistance = (fMax - fMin) * 0.15f + fMin;
    vOffset = pTarget->Unk7F084050();
    pTarget->Unk7F0840F0(*a_pOut);
    vOffset.NormaliseXZ();
    vOffset.Multiply(fDistance);
    vOffset.RotateY(ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(-lbl_801984C8, lbl_801984C8));
    *a_pOut -= vOffset;
    return TTRUE;
}

TBOOL AAIBehaviour::Unk7F1B7F64(TFLOAT *a_pfMin, TFLOAT *a_pfMax)
{
    *a_pfMin = 0.7f;
    *a_pfMax = 1.0f;
    return TTRUE;
}

TBOOL AAIBehaviour::Unk7F1B7F84(TVector4 *a_pOut)
{
    if (!m_pUnk24.IsEmpty() && Unk7F1B9338() != TNULL) {
        *a_pOut = ((ANTWorldEntity *)Unk7F1B9338())->m_vTranslation;
        return TTRUE;
    }
    return TFALSE;
}

// Gives the search callback its owner (the original passes the callback's
// address around: a constructor or a setter; the name is a guess).
static inline void SetOwner(TUnk7F1B8028Callback &a_rCallback, void *a_pOwner)
{
    a_rCallback.m_pUnk04 = a_pOwner;
}

void AAIBehaviour::Unk7F1B8028()
{
    ANTWorldEntity *pNear = Unk7F1C6644(TUnk80195D14::ms_pSingleton, ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation, 1);
    if (pNear != TNULL) {
        TFLOAT fDistSq = TVector4::DistanceSq(pNear->m_vTranslation, ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation);
        if (!(fDistSq > m_fUnkCC * m_fUnkCC))
            m_oFlags1C.m_Values[0] |= 1;
        else
            m_oFlags1C.m_Values[0] &= ~1;
        if (!(fDistSq <= m_fUnkD0 * m_fUnkD0))
            m_oFlags1C.SetBit(1, TTRUE);
        else
            m_oFlags1C.SetBit(1, TFALSE);
    } else {
        m_oFlags1C.SetBit(0, TFALSE);
        m_oFlags1C.SetBit(1, TFALSE);
    }
    TUnk7F1B8028Callback oCallback;
    SetOwner(oCallback, m_pUnk0C);
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(&((ANTWorldEntity *)m_pUnk0C)->m_vTranslation,
            &uiCount, Unk7F1B9C14(), &oCallback, 0, 0x1F4, 0);
    TFLOAT fRangeSq = Unk7F1B9C14();
    fRangeSq *= fRangeSq;
    for (TUINT32 i = 0; i < uiCount; i++) {
        TFLOAT fDx = pResults[i].m_pEntity->m_vTranslation.x - ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation.x;
        TFLOAT fDz = pResults[i].m_pEntity->m_vTranslation.z - ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation.z;
        if (fDz * fDz + fDx * fDx > fRangeSq)
            continue;
        if (pResults[i].m_pEntity->IsA(&AEnemyBoss::ms_oClass) &&
            pResults[i].m_pEntity->Unk7F084688() == 0) {
            m_oFlags1C.Set(4, TTRUE);
            m_fUnkDC = 5.0f;
        }
        if (pResults[i].m_pEntity->Unk7F084614() != 0) {
            if (Unk7F1B9C30(pResults[i].m_pEntity) != 0)
                break;
            if (Unk7F1B91EC((ANTCharEntity *)pResults[i].m_pEntity) == 0 &&
                Unk7F1B833C((ANTCharEntity *)pResults[i].m_pEntity) != 0 &&
                Unk7F1B8344(pResults[i].m_pEntity) == 0)
                Unk7F1B83D4(pResults[i].m_pEntity);
        }
    }
    Unk7F1B8A80(m_fUnkC0);
    m_fUnkC0 = 0.0f;
}

void AAIBehaviour::Unk7F1B8318()
{
    m_oFlags1C.Set(4, TTRUE);
    this->m_fUnkDC = 10.0f;
}

TINT AAIBehaviour::Unk7F1B833C(ANTCharEntity *a_pEntity) { return 0; }

TBOOL AAIBehaviour::Unk7F1B8344(ANTWorldEntity *a_pEntity)
{
    T2DList<TUnk7F0AEBDCNode>::Iterator it = m_pUnk24.Begin();
    T2DList<TUnk7F0AEBDCNode>::Iterator itEnd = m_pUnk24.End();
    for (; it != itEnd; ++it) {
        if (((AAIBehaviourEnemy *)(TUnk7F0AEBDCNode *)it)->m_pEnemy == a_pEntity)
            return TTRUE;
    }
    return TFALSE;
}

void AAIBehaviour::Unk7F1B83D4(ANTWorldEntity *a_pEntity)
{
    AAIBehaviourEnemy *pEnemy = TNULL;
    if (m_pUnk24.Size() == 5) {
        pEnemy = (AAIBehaviourEnemy *)m_pUnk24.Back();
        pEnemy->Remove();
    } else {
        pEnemy = m_oEnemyPool.NewObject();
    }
    pEnemy->m_pEnemy = a_pEntity;
    pEnemy->m_fLostTime = 0.0f;
    pEnemy->m_fDistanceSq = TVector4::DistanceSq(((ANTWorldEntity *)m_pUnk0C)->m_vTranslation, a_pEntity->m_vTranslation);
    pEnemy->m_fThreatRating = 0.0f;

    PushEnemy(m_pUnk24, pEnemy);
}

TBOOL AAIBehaviour::Unk7F1B854C(const TVector4 &a_rDirection, TFLOAT a_fRadius)
{
    if (m_iUnk10 == 0 || m_oFlags20.IsSet(1))
        return TFALSE;
    AAISchedule *pSchedule = ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AAISchedule>();
    if (pSchedule->m_iUnk1C != 0 && !pSchedule->Unk7F1C168C(3))
        return TFALSE;
    m_oFlags20.Set(1, TTRUE);
    AAINavigator *pNavigator = ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AAINavigator>();
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
    AAIMoveProbe *pProbe = pOwner->m_oComponents.m_pMoveProbe;
    TVector4 vTarget;
    TVector4 vGoal = pOwner->m_vTranslation + a_rDirection;
    bool bFound = false;
    switch (pProbe->CheckGroundMove(pOwner->m_vTranslation, vGoal, 1)) {
    case 0:
    case 1:
    case 2:
        if (TVector4::DistanceSq(pOwner->m_vTranslation, vGoal) < a_fRadius * a_fRadius)
            break;
    case 5:
        vTarget = vGoal;
        bFound = true;
        break;
    case 3:
    case 4:
        break;
    }
    if (bFound && pNavigator->Unk7F1BD1FC(vTarget, TNULL, 0.01f, 0) == 0) {
        bool bStarted = pSchedule->Unk7F1C1548(3);
        bFound = bStarted & 1;
    } else
        bFound = false;
    m_oFlags20.SetBit(1, TFALSE);
    return bFound;
}

TBOOL AAIBehaviour::Unk7F1B889C() { return TTRUE; }

TBOOL AAIBehaviour::Unk7F1B88A4(TINT a_iMoveResult) { return TFALSE; }

void AAIBehaviour::Unk7F1B88AC(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk)
{
    if (Unk7F07768C(a_iId) && a_iId != 4 && a_iId != 5) {
        if (((ANTWorldEntity *)m_pUnk0C)->FindComponent<AAISchedule>()->Unk7F1C168C(4))
            ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AAISchedule>()->Unk7F1C1548(4);
    }
}

void AAIBehaviour::Unk7F1B8A80(TFLOAT a_fDeltaTime)
{
    T2DList<TUnk7F0AEBDCNode>::Iterator it = m_pUnk24.Begin();
    TUnk801958E8 *pWorld = TUnk801958E8::ms_pSingleton;
    TVector4 vEye = ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation;
    vEye.y -= ((ANTWorldEntity *)m_pUnk0C)->Unk7F084640()->y;
    TUnk7F068444 *pIgnore = ((ANTWorldEntity *)m_pUnk0C)->m_pUnk20;
    TVector4 vDir;
    TVector4 vTarget;
    TUnk7F0AEBDCNodeList oSorted;

    while (it != m_pUnk24.End()) {
        AAIBehaviourEnemy *pEnemy = (AAIBehaviourEnemy *)(TUnk7F0AEBDCNode *)it;
        ++it;
        if (pEnemy->m_pEnemy->Unk7F084688() != 0 || pEnemy->m_pEnemy->Unk7F084614() == 0 ||
            Unk7F1B91EC((ANTCharEntity *)pEnemy->m_pEnemy) != 0) {
            pEnemy->Remove();
            m_oEnemyPool.DeleteObject(pEnemy);
            if (m_pUnkC4 == (TUnk7F0AEBDCNode *)pEnemy)
                Unk7F1B9C64(TNULL);
            continue;
        }
        vTarget = pEnemy->m_pEnemy->m_vTranslation;
        vTarget.y -= pEnemy->m_pEnemy->Unk7F084640()->y;
        vDir = vTarget - vEye;
        TFLOAT fRange = vDir.Magnitude();
        vDir.Divide(fRange);
        TUnk7F068444 *pHit = pWorld->Unk7F063D0C(vEye, vDir, fRange, pIgnore, Unk7F1B9C5C(), 0, -0xB1, 0x27);
        if (fRange > Unk7F1B9C14() || (pHit != TNULL && pHit->m_pUnk34 != pEnemy->m_pEnemy)) {
            pEnemy->m_fLostTime += a_fDeltaTime;
            if (!(pEnemy->m_fLostTime <= 10.0f)) {
                pEnemy->Remove();
                m_oEnemyPool.DeleteObject(pEnemy);
                if (m_pUnkC4 == (TUnk7F0AEBDCNode *)pEnemy)
                    Unk7F1B9C64(TNULL);
                continue;
            }
        } else {
            pEnemy->m_fLostTime = 0.0f;
        }
        pEnemy->Remove();
        PushEnemy(oSorted, pEnemy);
    }

    T2DList<TUnk7F0AEBDCNode>::Iterator itEnemy = oSorted.Begin();
    T2DList<TUnk7F0AEBDCNode>::Iterator itEnd = oSorted.End();
    TFLOAT fMax = 0.0f;
    for (; itEnemy != itEnd; ++itEnemy) {
        AAIBehaviourEnemy *pEnemy = (AAIBehaviourEnemy *)(TUnk7F0AEBDCNode *)itEnemy;
        pEnemy->m_fDistanceSq = TVector4::DistanceSq(((ANTWorldEntity *)m_pUnk0C)->m_vTranslation,
                                                     pEnemy->m_pEnemy->m_vTranslation);
        if (!(((AAIBehaviourEnemy *)(TUnk7F0AEBDCNode *)itEnemy)->m_fDistanceSq <= fMax))
            fMax = ((AAIBehaviourEnemy *)(TUnk7F0AEBDCNode *)itEnemy)->m_fDistanceSq;
    }
    itEnemy = oSorted.Begin();
    itEnd = oSorted.End();
    TFLOAT fScale = 1.0f / fMax;
    for (; itEnemy != itEnd; ++itEnemy) {
        ((AAIBehaviourEnemy *)(TUnk7F0AEBDCNode *)itEnemy)->m_fThreatRating =
            TMath::Max(0.0f, 1.0f - ((AAIBehaviourEnemy *)(TUnk7F0AEBDCNode *)itEnemy)->m_fDistanceSq * fScale);
        TFLOAT fWeight = Unk7F1B9C38(((AAIBehaviourEnemy *)(TUnk7F0AEBDCNode *)itEnemy)->m_pEnemy);
        ((AAIBehaviourEnemy *)(TUnk7F0AEBDCNode *)itEnemy)->m_fThreatRating *= fWeight;
    }

    while (!oSorted.IsEmpty())
        PushEnemy(m_pUnk24, (AAIBehaviourEnemy *)oSorted.PopBack());

    m_oFlags20.SetBit(0, TFALSE);
    for (it = m_pUnk24.Begin(); it != m_pUnk24.End(); ++it) {
        if (!(((AAIBehaviourEnemy *)(TUnk7F0AEBDCNode *)it)->m_fLostTime > 20.0f))
            m_oFlags20.Set(0, TTRUE);
    }
    m_oFlags1C.SetBit(5, !m_pUnk24.IsEmpty());
    if (Unk7F1B9CA0())
        Unk7F1B9C64(Unk7F1B9C6C());
}

TINT AAIBehaviour::Unk7F1B91EC(ANTCharEntity *a_pEntity)
{
    ANTCharEntity *pOwner = (ANTCharEntity *)m_pUnk0C;
    if (a_pEntity->Unk7F0803B8() == (void *)1 && pOwner->Unk7F0803B8() == 0) {
        if (!m_oFlags1C.IsSet(4))
            return 1;
    }
    return 0;
}

T2GenericDList::Node *AAIBehaviour::Unk7F1B9280()
{
    TFLOAT fMin = lbl_801984EC;
    TUnk7F0AEBDCNode *pBest = TNULL;
    T2DList<TUnk7F0AEBDCNode>::Iterator it = m_pUnk24.Begin();
    T2DList<TUnk7F0AEBDCNode>::Iterator itEnd = m_pUnk24.End();
    for (; it != itEnd; ++it) {
        TFLOAT fDist = TVector4::DistanceSq(((ANTWorldEntity *)m_pUnk0C)->m_vTranslation,
                                            ((AAIBehaviourEnemy *)(TUnk7F0AEBDCNode *)it)->m_pEnemy->m_vTranslation);
        if (!(fDist >= fMin)) {
            pBest = it;
            fMin = fDist;
        }
    }
    return pBest;
}

void *AAIBehaviour::Unk7F1B9338()
{
    if (m_pUnkC4 != TNULL)
        return m_pUnkC4->m_pUnk08;
    return TNULL;
}

// TTRUE when the squared distance a_fDistSq lies within slot 25's range
// (with a 0.5 margin). The int argument is not read here.
TBOOL AAIBehaviour::Unk7F1B9350(TINT a_iUnk, TFLOAT a_fDistSq)
{
    TFLOAT fMin, fMax;
    Unk7F1B7F64(&fMin, &fMax);
    TBOOL bInRange = TFALSE;
    if (!(a_fDistSq - 0.5f > fMax * fMax))
        bInRange = a_fDistSq + 0.5f >= fMin * fMin;
    return bInRange;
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
        m_oEnemyPool.DeleteObject(pEnemy);
    }
    m_oFlags20.Clear();
    m_oFlags1C.Clear();
    Unk7F1B9C64(TNULL);
    m_fUnk18 = 0.3f;
}

void AAIBehaviour::Unk7F1B9520(const TVector4 &a_rvTarget, TVector4 &a_rOut, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    TFLOAT fMin, fMax;
    Unk7F1B7F64(&fMin, &fMax);
    fMin += a_fUnk2;
    fMax += a_fUnk2;
    TVector4 vDir;
    Unk7F1B6F5C(vDir, a_fUnk1);
    TVector4 vStart;
    if (!(fMin <= 0.0f))
        vStart = a_rvTarget + vDir * fMin;
    else
        vStart = a_rvTarget;
    TFLOAT fAlong = TMath::DistanceAlongSegment(((ANTWorldEntity *)m_pUnk0C)->m_vTranslation, vStart,
                                                a_rvTarget + vDir * fMax);
    a_rOut = vStart + vDir * fAlong;
}

TBOOL AAIBehaviour::Unk7F1B97F0(TVector4 *a_pOut)
{
    if (m_pUnk24.IsEmpty() == TFALSE) {
        ANTWorldEntity *pTarget = (ANTWorldEntity *)Unk7F1B9338();
        if (pTarget != TNULL) {
            TVector4 *pSize = pTarget->Unk7F084640();
            TFLOAT fDistance = TMath::Max(pSize->x, pSize->z) * 1.05f;
            TVector4 vDir = ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation - pTarget->m_vTranslation;
            vDir.NormaliseXZ();
            Unk7F1B9520(pTarget->m_vTranslation, *a_pOut, Unk7F1B6EEC(vDir), fDistance);
            a_pOut->y -= ((ANTWorldEntity *)m_pUnk0C)->Unk7F082CE0();
            if (Unk7F1B6FD8((ANTWorldEntity *)m_pUnk0C, *a_pOut, pTarget, 0.1f))
                return TTRUE;

            vDir.NormaliseXZ();
            TFLOAT fAngle = Unk7F1B6EEC(vDir);
            fAngle += ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(-60.0f, 60.0f);
            if (!(fAngle >= 0.0f))
                fAngle += 360.0f;
            if (!(fAngle <= 360.0f))
                fAngle -= 360.0f;
            Unk7F1B9520(pTarget->m_vTranslation, *a_pOut, fAngle, fDistance);
            a_pOut->y -= ((ANTWorldEntity *)m_pUnk0C)->Unk7F082CE0();
            if (Unk7F1B6FD8((ANTWorldEntity *)m_pUnk0C, *a_pOut, pTarget, 0.1f))
                return TTRUE;
        }
    }
    return TFALSE;
}

// Inline functions (after the static initialiser in the original).
inline void AAIBehaviour::Unk7F1B9C00(TINT a_iUnk) {}

inline void AAIBehaviour::Unk7F1B9C04(ANTWorldEntity *a_pEntity) { m_pUnkC8 = a_pEntity; }

inline ANTWorldEntity *AAIBehaviour::Unk7F1B9C0C() { return m_pUnkC8; }

inline TFLOAT AAIBehaviour::Unk7F1B9C14() { return 5.0f; }

inline TBOOL AAIBehaviour::Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2) { return TFALSE; }

inline TBOOL AAIBehaviour::Unk7F1B9C28(TINT a_iSchedule, TINT a_iTask, TBOOL a_bFailed) { return TFALSE; }

inline TINT AAIBehaviour::Unk7F1B9C30(ANTWorldEntity *a_pEntity) { return 0; }

inline TFLOAT AAIBehaviour::Unk7F1B9C38(ANTWorldEntity *a_pEnemy) { return 1.0f; }

inline TFLOAT AAIBehaviour::Unk7F1B9C44() { return 2.5f; }

inline TFLOAT AAIBehaviour::Unk7F1B9C50() { return 1.3f; }

inline void *AAIBehaviour::Unk7F1B9C5C() { return TNULL; }

inline void AAIBehaviour::Unk7F1B9C64(TUnk7F0AEBDCNode *a_pTarget) { m_pUnkC4 = a_pTarget; }

inline TUnk7F0AEBDCNode *AAIBehaviour::Unk7F1B9C6C() { return (TUnk7F0AEBDCNode *)Unk7F1B9280(); }

inline TBOOL AAIBehaviour::Unk7F1B9CA0()
{
    TBOOL bResult = TFALSE;
    if ((m_pUnkC4 == TNULL || Unk7F1B833C(m_pUnkC4->m_pUnk08) == 0) && !m_pUnk24.IsEmpty())
        bResult = TTRUE;
    return bResult;
}

inline TBOOL TUnk7F1B8028Callback::Unk1(ANTWorldEntity *a_pEntity)
{
    if (m_pUnk04 == (void *)a_pEntity || !a_pEntity->Unk7F084680())
        return TFALSE;
    return TTRUE;
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT AAIBehaviour_StrippedConstant()
{
    return -1.0f;
}

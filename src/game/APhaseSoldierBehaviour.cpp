// Unit 0x7F0ED2B0-0x7F0EDE60 (was game/APhaseSoldierBehaviour.cpp):
// APhaseSoldierBehaviour (include/game/APhaseSoldierBehaviour.h).

#include <new>
// The original's .rodata has this header's string between "bad_alloc" and
// the first float, so the file includes it (as AJackFentonBehaviour does).
#include "toshi/TRenderName.h"
#include "game/APhaseSoldierBehaviour.h"
#include "game/APhaseSoldier.h"
#include "game/APhaseSoldierSchedule.h"
#include "game/AMotorComponent.h"
#include "game/AAIEnemyNode.h"
#include "game/AGhostData.h"
#include "game/ARandom.h"
#include "toshi/TVector4.h"

// IsEnemyClose's squared distance and its "set" flag. In the original they
// are a function-local static and its guard: `static TFLOAT s_fDistanceSq =
// m_fUnk8 * m_fUnk8;` compiles to the same code, but when the unit is linked
// its two .sbss words move small data by 8 bytes (open; see tmp/todo.md).
extern TFLOAT APhaseSoldierBehaviour_ms_fDistanceSq __asm__("APhaseSoldierBehaviour_ms_fDistanceSq");
extern TINT APhaseSoldierBehaviour_ms_iDistanceSqReady __asm__("APhaseSoldierBehaviour_ms_iDistanceSqReady");

TClass *APhaseSoldierBehaviour::GetClass() const { return &ms_oClass; }
TObject *APhaseSoldierBehaviour::CreateTObject() { return new APhaseSoldierBehaviour(); }
TObject *APhaseSoldierBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APhaseSoldierBehaviour(); }
void APhaseSoldierBehaviour::InitialiseClass() {}
void APhaseSoldierBehaviour::DeinitialiseClass() {}

APhaseSoldierBehaviour::APhaseSoldierBehaviour()
{
    m_iNumSoldiers = 0;
}

APhaseSoldierBehaviour::~APhaseSoldierBehaviour() {}

APhaseSoldier *APhaseSoldierBehaviour::GetSoldier()
{
    // ANTEntityComponent's owner pointer is the AEnemy subobject, 0x10 before it.
    AEnemy *pOwner = (AEnemy *)((TUINT8 *)m_pOwner - 0x10);
    return static_cast<APhaseSoldier *>(pOwner);
}

void APhaseSoldierBehaviour::Tick(TFLOAT a_fDeltaTime)
{
    APhaseSoldier **pp = m_apSoldiers;
    TINT i = 3;
    while (i != 0) {
        if (*pp && (*pp)->IsSpawned() == 0)
            RemoveClone(*pp);
        pp++;
        i--;
    }

    // As the asm has it: fcmpu, cror un,eq,lt, then bso and bgt both skip
    // the store, so it only runs when the float is a NaN.
    if (m_fAttackCountTime > 0.0f && m_fAttackCountTime <= 0.0f)
        m_iAttackCount = i;
    AEnemyBehaviour::Tick(a_fDeltaTime);
}

void APhaseSoldierBehaviour::SelectSchedule()
{
    if (m_fThinkDelay > 0.0f)
        return;

    if (GetSoldier()->m_oComponents.m_pMotor->IsOnGround() == 0) {
        m_fThinkDelay = 0.2f;
        return;
    }
    if (GetSoldier()->GetState() == 0x83)
        return;

    UpdateEnvironment();
    TINT iMode;
    if (GetSelectedEnemy() != 0) {
        TINT bC4 = 0;
        if (m_pSelectedEnemy)
            bC4 = m_pSelectedEnemy->m_fTimeSinceSeen == 0.0f;
        if (bC4) {
            TBOOL bBusy = GetSoldier()->m_oSummon.m_iPhase != 0;
            if (bBusy == 0) {
                if (m_iNumSoldiers <= 2) {
                    iMode = 0x45;
                    GetSoldier()->SetWeapon(0x13);
                } else {
                    iMode = 0x0E;
                    if (IsEnemyClose() == 0)
                        iMode = 0x46;
                }
            } else {
                iMode = 0x0F;
                if (ARandom::GetSingleton()->m_oRandom.GetInt(10) <= 6)
                    iMode = 1;
            }
        } else {
            iMode = 0x0F;
            if (ARandom::GetSingleton()->m_oRandom.GetInt(10) <= 6)
                iMode = 1;
        }
    } else {
        iMode = 0x0F;
        if (ARandom::GetSingleton()->m_oRandom.GetInt(10) <= 6)
            iMode = 1;
    }
    ((ANTWorldEntity *)m_pOwner)->FindComponent<APhaseSoldierSchedule>()->StartSchedule(iMode);
}

void APhaseSoldierBehaviour::OnScheduleFinished(TINT a_iUnk, void *a_pUnk)
{
    switch (a_iUnk) {
    case 0x45:
        if ((TINT)a_pUnk == 1) {
            m_iAttackCount++;
            if (m_iAttackCount >= g_pPhaseSoldierData->m_pBehaviour->m_iMaxAttacks)
                m_fAttackCountTime = g_pPhaseSoldierData->m_pBehaviour->m_fUnk4;
        } else {
            m_iAttackCount = 0;
        }
        GetSoldier()->CancelSummon();
        break;
    case 0x46:
        if ((TINT)a_pUnk == 0) {
            m_iAttackCount++;
            if (m_iAttackCount >= g_pPhaseSoldierData->m_pBehaviour->m_iMaxAttacks)
                m_fAttackCountTime = g_pPhaseSoldierData->m_pBehaviour->m_fUnk4;
        }
        break;
    case 5:
    case 6:
    case 9:
    case 10:
    case 11:
        if (GetSoldier()->IsDead() == 0)
            GetSoldier()->SetIdleMode(0);
        m_iAttackCount = 0;
        break;
    default:
        m_iAttackCount = 0;
        break;
    }
    AEnemyBehaviour::OnScheduleFinished(a_iUnk, a_pUnk);
}

TBOOL APhaseSoldierBehaviour::HandleTaskStart(TINT a_iArg1, TINT a_iArg2)
{
    TBOOL bResult = 1;
    switch (a_iArg2) {
    case 0x4:
    case 0x5:
    case 0x1A:
    case 0x1B:
    case 0x1D: {
        // ANTEntityComponent's owner pointer is the AEnemy subobject, 0x10 before it.
        AEnemy *pOwner = (AEnemy *)((TUINT8 *)m_pOwner - 0x10);
        if (static_cast<APhaseSoldier *>(pOwner)->m_iIdleMode == 3) {
            ((ANTWorldEntity *)m_pOwner)->SetState(1, -1.0f);
            break;
        }
        ((ANTWorldEntity *)m_pOwner)->SetState(0, -1.0f);
        break;
    }
    case 0x66:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x41, -1.0f);
        break;
    case 0x67:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x42, -1.0f);
        break;
    case 0x69:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x43, -1.0f);
        break;
    case 0x6A:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x44, -1.0f);
        break;
    case 0x6B:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x45, -1.0f);
        break;
    case 0x10:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x83, -1.0f);
        break;
    default:
        return AEnemyBehaviour::HandleTaskStart(a_iArg1, a_iArg2);
    }
    return bResult;
}

TBOOL APhaseSoldierBehaviour::GetPreferredRange(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iUnk)
{
    if (a_iUnk == -1)
        a_iUnk = ((ANTCharEntity *)m_pOwner)->m_iWeapon;
    APhaseSoldierAttackTuning *pData = g_pPhaseSoldierData->m_pAttack;
    switch (a_iUnk) {
    case 0x13:
        *a_pf1 = pData->m_fPreferredRange;
        *a_pf2 = pData->m_fPreferredRange;
        *a_pf3 = 0.5f;
        return 1;
    case 0x11:
        *a_pf1 = 0.1f;
        *a_pf2 = pData->m_fMeleeRange;
        *a_pf3 = 0.5f;
        return 1;
    default:
        return AEnemyBehaviour::GetPreferredRange(a_pf1, a_pf2, a_pf3, -1);
    }
}

TINT APhaseSoldierBehaviour::GetNumPointsAroundTarget()
{
    switch (((ANTCharEntity *)m_pOwner)->m_iWeapon) {
    case 0x13:
        return g_pPhaseSoldierData->m_pAttack->m_iNumPointsAroundTarget1;
    case 0x11:
        return g_pPhaseSoldierData->m_pAttack->m_iNumPointsAroundTarget2;
    default:
        return 6;
    }
}

// Also called by APhaseSoldierSchedule::StartTask. It takes the result's
// address in r3 and the behaviour in r4, and returns the address.
TVector4 *APhaseSoldierBehaviour::GetTeleportPosition(TVector4 *a_pOut, APhaseSoldierBehaviour *a_pBehaviour)
{
    if (a_pBehaviour->GetSelectedEnemy() == 0) {
        *a_pOut = TVector4::VEC_ZERO;
    } else {
        a_pBehaviour->GetSoldier()->SetWeapon(0x13);

        TVector4 vec;
        vec = TVector4::VEC_ZERO;
        TINT iRandom = ARandom::GetSingleton()->m_oRandom.GetInt(a_pBehaviour->GetNumPointsAroundTarget());
        if (a_pBehaviour->FindPointAroundTarget(&vec, -1.0f, iRandom, 0, 0, 1, 1) == 0)
            *a_pOut = TVector4::VEC_ZERO;
        else
            *a_pOut = vec;
    }
    return a_pOut;
}

TBOOL APhaseSoldierBehaviour::IsEnemyClose()
{
    AAIEnemyNode *pNode = (AAIEnemyNode *)FindBestEnemy();
    if (APhaseSoldierBehaviour_ms_iDistanceSqReady == 0) {
        TFLOAT f = g_pPhaseSoldierData->m_pBehaviour->m_fCloseDistance;
        APhaseSoldierBehaviour_ms_iDistanceSqReady = 1;
        APhaseSoldierBehaviour_ms_fDistanceSq = f * f;
    }
    TVector4 &rPlayer = pNode->m_pEnemy->m_vTranslation;
    TVector4 &rOwner = GetSoldier()->m_vTranslation;
    return TVector4::DistanceSq(rPlayer, rOwner) >= APhaseSoldierBehaviour_ms_fDistanceSq;
}

TBOOL APhaseSoldierBehaviour::IsWithinAttackRange(TFLOAT a_fUnk, ANTWorldEntity *a_pEntity)
{
    TFLOAT fUnk = a_fUnk;
    APhaseSoldier *pOwner = GetSoldier();
    if (pOwner->m_iWeapon == 0x13)
        return 0;
    return AEnemyBehaviour::IsWithinAttackRange(fUnk, a_pEntity);
}

void APhaseSoldierBehaviour::ClearClones()
{
    m_iNumSoldiers = 0;
    APhaseSoldier **pp = &m_apSoldiers[2];
    TINT i = 3;
    do {
        *pp = TNULL;
        pp--;
        i--;
    } while (i != 0);
}

void APhaseSoldierBehaviour::AddClone(APhaseSoldier *a_pTarget)
{
    if (!a_pTarget)
        return;
    APhaseSoldier **pp = m_apSoldiers;
    for (TINT i = 0; i < 3; i++) {
        if (!m_apSoldiers[i]) {
            pp[i] = a_pTarget;
            m_iNumSoldiers++;
            return;
        }
    }
}

void APhaseSoldierBehaviour::RemoveClone(APhaseSoldier *a_pTarget)
{
    if (!a_pTarget)
        return;
    APhaseSoldier **pp = m_apSoldiers;
    for (TINT i = 0; i < 3; i++) {
        if (a_pTarget == m_apSoldiers[i]) {
            pp[i] = TNULL;
            m_iNumSoldiers--;
            return;
        }
    }
}

TFLOAT APhaseSoldierBehaviour::UnkStripped() { return -1.0f; }



TClass APhaseSoldierBehaviour::ms_oClass("APhaseSoldierBehaviour", &AEnemyBehaviour::ms_oClass,
                                         APhaseSoldierBehaviour::CreateTObject,
                                         APhaseSoldierBehaviour::CreateTObjectInPlace,
                                         APhaseSoldierBehaviour::InitialiseClass,
                                         APhaseSoldierBehaviour::DeinitialiseClass,
                                         0x10000, sizeof(APhaseSoldierBehaviour), 16);

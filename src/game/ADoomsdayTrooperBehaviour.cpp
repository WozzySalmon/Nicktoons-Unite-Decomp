// Unit 0x7F0D1874-0x7F0D2468 (to become game/ADoomsdayTrooperBehaviour.cpp).
// ADoomsdayTrooperBehaviour (include/game/ADoomsdayTrooperBehaviour.h).

#include <new>
#include "game/ADoomsdayTrooperBehaviour.h"
#include "game/AAIBehaviourTarget.h"
#include "game/ADoomsdayTrooperSchedule.h"
#include "game/ADoomsdayTrooperData.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "toshi/Defines.h"
#include "toshi/TTextureFactory.h"

TClass *ADoomsdayTrooperBehaviour::GetClass() const { return &ms_oClass; }
TObject *ADoomsdayTrooperBehaviour::CreateTObject() { return new ADoomsdayTrooperBehaviour(); }
TObject *ADoomsdayTrooperBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ADoomsdayTrooperBehaviour(); }

void ADoomsdayTrooperBehaviour::InitialiseClass() { g_oDoomsdayTrooperTargets.CreatePool(); }
void ADoomsdayTrooperBehaviour::DeinitialiseClass() { g_oDoomsdayTrooperTargets.DestroyPool(); }

ADoomsdayTrooperBehaviour::ADoomsdayTrooperBehaviour() : m_iLastAttack(0) {}
ADoomsdayTrooperBehaviour::~ADoomsdayTrooperBehaviour() {}

void ADoomsdayTrooperBehaviour::SelectSchedule()
{
    if (m_fThinkDelay > 0.0f)
        return;
    if (((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pMotor->IsOnGround() == TFALSE) {
        m_fThinkDelay = 0.2f;
        return;
    }
    if (((ANTWorldEntity *)m_pOwner)->GetState() == 0x83)
        return;
    UpdateEnvironment();
    TINT iSchedule;
    if (GetSelectedEnemy() != TNULL && CanSeeSelectedEnemy()) {
        iSchedule = 0x1C;
        switch (ChooseAttack(GetSelectedEnemyDistanceSq())) {
        case 8:
            iSchedule = 0x19;
            break;
        case 9:
            iSchedule = 0x1A;
            break;
        case -1:
            iSchedule = 1;
            if (ARandom::GetSingleton()->m_oRandom.GetInt(3) == 0)
                iSchedule = 0xD;
            break;
        }
    } else {
        iSchedule = 1;
    }
    ((ANTWorldEntity *)m_pOwner)->FindComponent<ADoomsdayTrooperSchedule>()->StartSchedule(iSchedule);
}

TINT ADoomsdayTrooperBehaviour::OnHitByAttack(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition)
{
    ((ADoomsdayTrooper *)((TUINT8 *)m_pOwner - 0x10))->m_oStunTimer.Restart();
    GetEnemy()->Stun(a_pSender, a_iAttack, a_pPosition, 0);
    return 0;
}

TINT ADoomsdayTrooperBehaviour::OnAttackedByPlayer(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition)
{
    void *pFound = FindPlayerNode(a_iAttack);
    if (pFound) {
        SetSelectedEnemy((AAIEnemyNode *)pFound);
        return 1;
    }
    return 0;
}

TBOOL ADoomsdayTrooperBehaviour::OnHitFromPosition(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition) { return TTRUE; }

void ADoomsdayTrooperBehaviour::SetSelectedEnemy(AAIEnemyNode *a_pTarget)
{
    if (a_pTarget == TNULL || IsTargetValid(a_pTarget->m_pEnemy) != 0) {
        if (m_pSelectedEnemy != a_pTarget) {
            if (m_pSelectedEnemy != TNULL)
                g_oDoomsdayTrooperTargets.RemoveRef(m_pSelectedEnemy->m_pEnemy);
            if (a_pTarget != TNULL)
                g_oDoomsdayTrooperTargets.AddRef(a_pTarget->m_pEnemy);
        }
        m_pSelectedEnemy = a_pTarget;
    }
}

AAIEnemyNode *ADoomsdayTrooperBehaviour::ChooseEnemy()
{
    TFLOAT fBest = g_fMaxFloat;
    AAIEnemyNode *pBest = TNULL;
    for (AAIEnemyList::Iterator it = m_oEnemies.Begin(); it != m_oEnemies.End(); it++) {
        TFLOAT fDist = TVector4::DistanceSq(((ANTWorldEntity *)m_pOwner)->m_vTranslation, it->m_pEnemy->m_vTranslation);
        if (fDist < fBest && !g_oDoomsdayTrooperTargets.IsTaken(it->m_pEnemy)) {
            pBest = it;
            fBest = fDist;
        }
    }
    if (pBest)
        return pBest;
    return AEnemyBehaviour::ChooseEnemy();
}

TBOOL ADoomsdayTrooperBehaviour::NeedsNewEnemy()
{
    // AEnemy's ANTCharEntity base is at +0x10: the component owner is
    // that base, so adjust back to AEnemy before the downcast.
    AEnemy *pEnemyBase = (AEnemy *)((TUINT8 *)m_pOwner - 0x10);
    ADoomsdayTrooper *pEnemy = static_cast<ADoomsdayTrooper *>(pEnemyBase);
    if (pEnemy->HasShield() != 0) {
        AAIEnemyNode *pTarget = (AAIEnemyNode *)FindBestEnemy();
        if (pTarget == TNULL)
            return m_oEnemies.IsEmpty() ^ 1;
        void *pId = GetSelectedEnemy();
        return pTarget->m_pEnemy != pId;
    } else {
        return AEnemyBehaviour::NeedsNewEnemy();
    }
}

TBOOL ADoomsdayTrooperBehaviour::HandleTaskStart(TINT a_iArg1, TINT a_iArg2)
{
    switch (a_iArg2) {
    case 0x2D:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x23, -1.0f);
        break;
    case 0x34:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x24, -1.0f);
        break;
    case 0x35:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x25, -1.0f);
        break;
    case 0x36:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x26, -1.0f);
        break;
    case 0x2E:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x27, -1.0f);
        break;
    case 0x2F:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x28, -1.0f);
        break;
    case 0x30:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x29, -1.0f);
        break;
    case 0x31:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x2A, -1.0f);
        break;
    case 0x2C:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x2C, -1.0f);
        break;
    case 0x32:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x7C, -1.0f);
        break;
    case 0x26:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x1F, -1.0f);
        break;
    case 0x28:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x1E, -1.0f);
        break;
    case 0x29:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x20, -1.0f);
        break;
    case 0x10:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x83, -1.0f);
        break;
    case 0x22:
    case 0x33:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x7A, -1.0f);
        break;
    default:
        return AEnemyBehaviour::HandleTaskStart(a_iArg1, a_iArg2);
    }
    return TTRUE;
}

ADoomsdayTrooperBehaviour::TUnkAttackId ADoomsdayTrooperBehaviour::ChooseAttack(TFLOAT a_fUnk)
{
    TINT iRoll = ARandom::GetSingleton()->m_oRandom.GetInt(100);
    // AEnemy's ANTCharEntity base is at +0x10: the component owner is
    // that base, so adjust back to AEnemy before the downcast.
    AEnemy *pEnemyBase = (AEnemy *)((TUINT8 *)m_pOwner - 0x10);
    ADoomsdayTrooper *pEnemy = static_cast<ADoomsdayTrooper *>(pEnemyBase);
    TINT iFlag = pEnemy->TakeKnockbackFlag();
    ADoomsdayTrooperRanges *pTuning = g_pDoomsdayTrooperData->m_pRanges;
    TFLOAT fSmall = pTuning->m_fNearDistance;
    TFLOAT fLarge = pTuning->m_fChargeMaxDistance + 5.0f;
    TINT iResult = iRoll;
    if (a_fUnk <= fSmall * fSmall) {
        iResult = 8;
        if (iFlag != 0)
            iResult = 9;
    } else if (a_fUnk <= fLarge * fLarge) {
        if (a_fUnk >= pTuning->m_fChargeMinDistance * pTuning->m_fChargeMinDistance && pEnemy->IsShieldedType() != 1) {
            iResult = 8;
            if (iRoll <= 0x40)
                iResult = 10;
        } else {
            iResult = 8;
        }
    } else {
        iResult = 10;
        if (pEnemy->IsShieldedType() == 1)
            iResult = 8;
    }
    if ((TUINT)(iResult - 9) <= 1U)
        m_iLastAttack = 0;
    pEnemy->SetWeapon(iResult);
    return (TUnkAttackId)iResult;
}

TBOOL ADoomsdayTrooperBehaviour::GetPreferredRange(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iUnk)
{
    TINT iState = a_iUnk;
    if (iState == -1)
        iState = ((ANTCharEntity *)m_pOwner)->m_iWeapon;
    switch (iState) {
    case 10:
        *a_pf1 = g_pDoomsdayTrooperData->m_pRanges->m_fPreferredMin2;
        *a_pf2 = g_pDoomsdayTrooperData->m_pRanges->m_fPreferredMax2;
        *a_pf3 = g_pDoomsdayTrooperData->m_pRanges->m_fPreferredTolerance2;
        return TTRUE;
    case 8:
        *a_pf1 = g_pDoomsdayTrooperData->m_pRanges->m_fPreferredMin3;
        *a_pf2 = g_pDoomsdayTrooperData->m_pRanges->m_fPreferredMax3;
        *a_pf3 = g_pDoomsdayTrooperData->m_pRanges->m_fPreferredTolerance3;
        return TTRUE;
    case 9:
        *a_pf1 = g_pDoomsdayTrooperData->m_pRanges->m_afPreferredRange1[0];
        *a_pf2 = g_pDoomsdayTrooperData->m_pRanges->m_afPreferredRange1[1];
        *a_pf3 = g_pDoomsdayTrooperData->m_pRanges->m_afPreferredRange1[2];
        return TTRUE;
    default:
        return AEnemyBehaviour::GetPreferredRange(a_pf1, a_pf2, a_pf3, -1);
    }
}

void ADoomsdayTrooperBehaviour::OnScheduleFinished(TINT a_iSchedule, void *a_pFailed)
{
    if (a_iSchedule == 0x19 && a_pFailed == (void *)1) {
        m_iLastAttack = (TINT)a_pFailed;
        m_fThinkDelay = 1.0f;
    }
}

TSTRIPPED TFLOAT ADoomsdayTrooperBehaviour::UnkStripped() { return -1.0f; }

AAITargetRegistry g_oDoomsdayTrooperTargets;

TClass ADoomsdayTrooperBehaviour::ms_oClass("ADoomsdayTrooperBehaviour", &AEnemyBehaviour::ms_oClass,
                                            ADoomsdayTrooperBehaviour::CreateTObject,
                                            ADoomsdayTrooperBehaviour::CreateTObjectInPlace,
                                            ADoomsdayTrooperBehaviour::InitialiseClass,
                                            ADoomsdayTrooperBehaviour::DeinitialiseClass,
                                            0x10000, sizeof(ADoomsdayTrooperBehaviour), 16);

// Unit 0x7F0DE2B8-0x7F0DEA30: AGhostPirateBehaviour.
// The ghost enemy's AI behaviour: it watches the entity's movement state,
// keeps the schedules in the entity's component list informed, and picks the
// closest player to visit.

#include <new>
// The original's .rodata has these two headers' strings after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "game/AGhostPirateBehaviour.h"
#include "game/AAIBehaviourTarget.h"
#include "game/AGhostSchedule.h"
#include "game/AMotorComponent.h"
#include "game/APlayerEntity.h"
#include "game/AGhost.h"
#include "game/AGhostPirateView.h"
#include "game/AGhostData.h"
#include "game/AGhostPirateData.h"
#include "game/AAIEnemyNode.h"
#include "toshi/T2DList.h"
#include "toshi/TVector4.h"

extern const TFLOAT g_fMaxFloat __asm__("g_fMaxFloat");

TDEFINE_CLASS(AGhostPirateBehaviour, AGhostBehaviour, 0x10000, 16);

AGhostPirateBehaviour::AGhostPirateBehaviour() {}

void AGhostPirateBehaviour::OnScheduleFinished(TINT a_iUnk, void *)
{
    if (a_iUnk != 0x3A)
        return;

    ((AGhostPirateView *)m_pOwner)->m_fMoveSpeed = AGhostData::ms_pSingleton->m_pTuning->m_fUnk8;
    AGhostPirateView *pEntity = (AGhostPirateView *)m_pOwner;
    pEntity->m_oComponents.m_pMotor->SetMaxSpeed(pEntity->m_fMoveSpeed * pEntity->m_fSpeedBoost + pEntity->m_fMoveSpeed);
}

void AGhostPirateBehaviour::SelectSchedule()
{
    TINT iSchedule;

    if (m_fThinkDelay > 0.0f)
        return;
    if (((ANTWorldEntity *)m_pOwner)->GetState() == 0x83)
        return;
    if (((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pMotor->IsOnGround() == 0) {
        m_fThinkDelay = 0.2f;
        return;
    }

    if (((AGhostPirateView *)m_pOwner)->m_iUnk420 == 1) {
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AGhostSchedule>()->StartSchedule(0x17);
        return;
    }

    UpdateEnvironment();
    iSchedule = 1;
    if (GetSelectedEnemy() != 0 && IsUnkC4AtZero()) {
        ((AGhostPirateView *)m_pOwner)->SetWeapon(0xF);
        iSchedule = 0x3A;
    }
    ((ANTWorldEntity *)m_pOwner)->FindComponent<AGhostSchedule>()->StartSchedule(iSchedule);
}

TBOOL AGhostPirateBehaviour::HandleTaskStart(TINT a_iArg1, TINT a_iArg2)
{
    switch (a_iArg2) {
    case 0x56:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x38, -1.0f);
        break;
    case 0x57:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x39, -1.0f);
        break;
    case 0x58:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x3A, -1.0f);
        break;
    case 0x59:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x3B, -1.0f);
        break;
    case 0x5A:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x20, -1.0f);
        break;
    case 0x2A:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x1, -1.0f);
        break;
    case 0x10:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x1E, -1.0f);
        break;
    default:
        return AGhostBehaviour::HandleTaskStart(a_iArg1, a_iArg2);
    }
    return 1;
}

// A -1.0f follows the slot-33 switch's constant in the original's .rodata;
// it belongs to a function the linker removed (TSTRIPPED).
TFLOAT AGhostPirateBehaviour::UnkStripped() { return -1.0f; }

TBOOL AGhostPirateBehaviour::GetPreferredRange(TFLOAT *a_pfUnk1, TFLOAT *a_pfUnk2, TFLOAT *a_pfUnk3, TINT a_iUnk)
{
    if (a_iUnk == -1)
        a_iUnk = ((AGhostPirateView *)m_pOwner)->m_iWeapon;
    if (a_iUnk == 0xF) {
        *a_pfUnk1 = AGhostPirateData::ms_pSingleton->m_fMinRange;
        *a_pfUnk2 = AGhostPirateData::ms_pSingleton->m_fMaxRange;
        *a_pfUnk3 = AGhostPirateData::ms_pSingleton->m_fRangeTolerance;
        return 1;
    }
    return AGhostBehaviour::GetPreferredRange(a_pfUnk1, a_pfUnk2, a_pfUnk3, -1);
}

void AGhostPirateBehaviour::SwitchEnemy()
{
    // The players list at 0x24, as ADannyBehaviour's slot 22 reads it.
    T2DList<AAIEnemyNode> *pList = (T2DList<AAIEnemyNode> *)&m_oEnemies;
    AAIEnemyNode *pBest = TNULL;
    T2DList<AAIEnemyNode>::Iterator it;
    TFLOAT fBest = g_fMaxFloat;
    T2DList<AAIEnemyNode>::Iterator end = pList->End();
    for (it = pList->Begin(); it != end; ++it) {
        if ((void *)it->m_pEnemy != GetSelectedEnemy()) {
            TFLOAT fDistance = TVector4::DistanceSq(((ANTWorldEntity *)m_pOwner)->m_vTranslation, it->m_pEnemy->m_vTranslation);
            if (fDistance < fBest) {
                pBest = it;
                fBest = fDistance;
            }
        }
    }

    // Target the nearest player other than the current target.
    if (pBest)
        SetSelectedEnemy(pBest);
}

// Inline: emitted after the static initialiser.
inline TFLOAT AGhostPirateBehaviour::GetSightRange()
{
    return AGhostData::ms_pSingleton->m_pTuning->m_fUnkC;
}

// Unit 0x7F0B48CC-0x7F0B56B0 (was game/ASandyBehaviourEscort.cpp):
// ASandyBehaviourEscort (include/game/ASandyBehaviourEscort.h).

#include <new>
#include "game/ASandyBehaviourEscort.h"
#include "game/AAINavigator.h"
#include "game/AAISchedule.h"
#include "game/ANavigatingComponent.h"
#include "game/ANTCharEntity.h"
#include "game/ARandom.h"
#include "game/ASandy.h"
#include "game/AEscortWaypointView.h"
#include "game/AGameplayData.h"
#include "game/APlayerManager.h"
#include "game/AGlowManagerView.h"
#include "game/AAnimationBreakpointParticles.h"
#include "toshi/TMath.h"

// Stand-ins defined here so that only this unit emits their strings.
inline const TCHAR *ASandyBehaviourEscort::UnkStripped3() { return "[ERROR] %s is to long, needs to be less then %d characters\n"; }
inline const TCHAR *ASandyBehaviourEscort::UnkStripped4() { return "TTextureFactoryHAL"; }
inline const TCHAR *ASandyBehaviourEscort::UnkStripped5() { return "TTextureResourceHAL"; }
inline TINT ASandyBehaviourEscort::UnkStripped6() { return 0; }

// Free helpers in other units.
TBOOL IsEnemyAttack(TINT a_iType) __asm__("IsEnemyAttack__Fi");
TINT GetAttackDamage(TINT a_iType) __asm__("GetAttackDamage__Fi");
void TMath_DistancePointToLineSq(const TVector4 &a_rcA, const TVector4 &a_rcB, const TVector4 &a_rcC, TFLOAT *a_pfOut) __asm__("DistancePointToLineSq__5TMathRC8TVector3N21Rf");
extern const TFLOAT g_fPi;
extern TFLOAT g_fEscortReachDistance __asm__("g_fEscortReachDistance");
extern TPString8 g_strFlashSparks __asm__("g_strFlashSparks");

TDEFINE_CLASS(ASandyBehaviourEscort, AAIBehaviour, 0x10000, 16);

ASandyBehaviourEscort::ASandyBehaviourEscort()
{
    m_pPreviousTarget = TNULL;
    m_fPathDistance = -1.0f;
    m_fCountdown = -1.0f;
    m_iEscorting = 1;
    m_iIgnoresAttacks = 0;
    m_iUnkF4 = 1;
}

ASandyBehaviourEscort::~ASandyBehaviourEscort() {}

void ASandyBehaviourEscort::Tick(TFLOAT a_fDeltaTime)
{
    if (m_fCountdown > 0.0f)
        m_fCountdown -= a_fDeltaTime;
}

void ASandyBehaviourEscort::SelectSchedule()
{
    if (((ANTCharEntity *)m_pOwner)->IsDead() != 0)
        return;
    if (m_fCountdown > 0.0f)
        return;
    if (m_pOwner == TNULL)
        return;
    TClass *pSandyClass = &ASandy::ms_oClass;
    if (((ANTCharEntity *)m_pOwner)->GetClass()->IsA(pSandyClass) != TFALSE &&
        ((ASandy *)m_pOwner)->IsPlayingFollowMe() != 0)
        return;
    if (m_pNextEscortTarget == TNULL)
        return;

    TFLOAT fDX = ((ANTCharEntity *)m_pNextEscortTarget)->m_vTranslation.x -
                 ((ANTCharEntity *)m_pOwner)->m_vTranslation.x;
    TFLOAT fDZ = ((ANTCharEntity *)m_pNextEscortTarget)->m_vTranslation.z -
                 ((ANTCharEntity *)m_pOwner)->m_vTranslation.z;
    if (fDX * fDX + fDZ * fDZ <= g_fEscortReachDistance * g_fEscortReachDistance) {
        if (m_iEscorting != TNULL)
            return;
        if (static_cast<AEscortWaypointView *>(m_pNextEscortTarget)->m_pTriggerTarget != TNULL) {
            TINT iZero = 0;
            TINT aiUnk[2];
            aiUnk[0] = iZero;
            aiUnk[1] = iZero;
            static_cast<AEscortWaypointView *>(m_pNextEscortTarget)->m_pTriggerTarget->OnTriggered(m_pNextEscortTarget, aiUnk);
        }
        m_pPreviousTarget = m_pNextEscortTarget;
        m_pNextEscortTarget = static_cast<AEscortWaypointView *>(m_pNextEscortTarget)->m_pNextWaypoint;
        if (m_pNextEscortTarget == TNULL) {
            ((ANTCharEntity *)m_pOwner)->FindComponent<AAISchedule>()->StartSchedule(1);
            return;
        }
    }
    if (m_iEscorting == TNULL && Unk7F0B558C() == 0) {
        AAINavigator *pNav = (AAINavigator *)((ANTCharEntity *)m_pOwner)->m_oComponents.m_pNavigator;
        if (pNav->BuildPath(((ANTCharEntity *)m_pNextEscortTarget)->m_vTranslation, TNULL, 0.01f, 0) == 0) {
            ((ANTCharEntity *)m_pOwner)->FindComponent<AAISchedule>()->StartSchedule(0x77);
            return;
        }
        ((ANTCharEntity *)m_pOwner)->FindComponent<AAISchedule>()->StartSchedule(0x78);
        m_fCountdown = 1.0f;
    }

}

TBOOL ASandyBehaviourEscort::HandleTaskStart(TINT a_iArg1, TINT a_iArg2)
{
    switch (a_iArg1) {
    case 0x77:
        ((ANTCharEntity *)m_pOwner)->SetState(1, -1.0f);
        return TTRUE;
    case 0x78:
        ((ANTCharEntity *)m_pOwner)->SetState(0x6C, -1.0f);
        return TTRUE;
    case 0x79:
        ((ANTCharEntity *)m_pOwner)->SetState(0xE, -1.0f);
        return TTRUE;
    }
    return TFALSE;
}

void ASandyBehaviourEscort::HandleMessage(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk)
{
    if (IsEnemyAttack(a_iId) && m_iIgnoresAttacks == 0) {
        if (((ANTCharEntity *)m_pOwner)->m_ucEntityBits & 0x10)
            ((ANTCharEntity *)m_pOwner)->FindComponent<AAISchedule>()->StartSchedule(0x79);
        ANTCharEntity *pOwner = (ANTCharEntity *)m_pOwner;
        if (pOwner->m_fHitCooldown <= 0.0f) {
            TVector4 vec = a_rcUnk - pOwner->m_vTranslation;
            vec.NormaliseXZ();
            AParticleManager::ms_pSingleton->StartEffect(g_strFlashSparks, pOwner->GetCentre(), vec, TTRUE);
            AGlowManagerView::ms_pSingleton->StartStunRing(pOwner);
            pOwner->AddLife(-GetAttackDamage(a_iId));
        }
        if (((ANTCharEntity *)m_pOwner)->IsDead() && ((ANTCharEntity *)m_pOwner)->GetState() != 0x83) {
            ((ANTCharEntity *)m_pOwner)->FindComponent<AAISchedule>()->StartSchedule(7);
            ((ANTCharEntity *)m_pOwner)->OnDeath();
        }
    }
}

void ASandyBehaviourEscort::OnScheduleFinished(TINT a_iUnk, void *a_pUnk) {}

TBOOL ASandyBehaviourEscort::GetEscortGoal(TVector4 &a_rOut)
{
    if (m_pNextEscortTarget == TNULL)
        return TFALSE;

    if (m_fPathDistance < 0.0f) {
        if (m_pPreviousTarget != TNULL) {
            TMath_DistancePointToLineSq(((ANTCharEntity *)m_pOwner)->m_vTranslation,
                        ((ANTCharEntity *)m_pPreviousTarget)->m_vTranslation,
                        ((ANTCharEntity *)m_pNextEscortTarget)->m_vTranslation, &m_fPathDistance);
            m_fPathDistance = TMath::Max(m_fPathDistance, 0.0f);
        } else {
            m_fPathDistance = 0.0f;
        }
    }

    TVector4 vec;
    GetPointOnPath(vec);
    TFLOAT fMax = g_fPi;
    TFLOAT fMin = -fMax;
    TVector4 dir = TVector4::VEC_POSX;
    dir.RotateY(fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat());
    dir *= AGameplayData::ms_pSingleton->m_pGeneral->m_fEscortSpread;
    a_rOut = vec + dir;
    return TTRUE;
}

TBOOL ASandyBehaviourEscort::GetPointOnPath(TVector4 &a_rOut)
{
    if (m_pNextEscortTarget == TNULL)
        return TFALSE;
    if (m_pPreviousTarget != TNULL) {
        ANTWorldEntity *pTarget = m_pNextEscortTarget;
        ANTWorldEntity *pPrev = (ANTWorldEntity *)m_pPreviousTarget;
        TVector4 vDiff = pTarget->m_vTranslation - pPrev->m_vTranslation;
        a_rOut = pPrev->m_vTranslation + vDiff * m_fPathDistance;
    } else {
        a_rOut = ((ANTCharEntity *)m_pNextEscortTarget)->m_vTranslation;
    }
    return TTRUE;
}

void ASandyBehaviourEscort::ResetPathProgress()
{
    m_fPathDistance = -1.0f;
}

TBOOL ASandyBehaviourEscort::IsPlayerTooFar()
{
    TFLOAT f = APlayerManager::ms_pSingleton->GetClosestPlayerDistanceSq(
        ((ANTCharEntity *)m_pOwner)->m_vTranslation, 1);
    return f >= AGameplayData::ms_pSingleton->m_pGeneral->m_fEscortDistance * 1.1f;
}

TBOOL ASandyBehaviourEscort::Unk7F0B558C()
{
    return TFALSE;
}

void *ASandyBehaviourEscort::GetEscortFlag()
{
    return (void *)m_iEscorting;
}

void ASandyBehaviourEscort::ClearEscortFlag()
{
    m_iEscorting = TNULL;
}

void ASandyBehaviourEscort::SetEscortFlag()
{
    if (m_iEscorting == TNULL)
        m_iEscorting = 1;
}

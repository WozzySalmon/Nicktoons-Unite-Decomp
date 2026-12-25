// Unit 0x7F0AF4F0-0x7F0AF900 (was game/AJimmyBehaviour.cpp): AJimmyBehaviour
// (include/game/AJimmyBehaviour.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's string
// after "bad_alloc" and before the floats, as in ADoodleBobSchedule's unit.
#include "toshi/TRenderName.h"
#include "game/APlayerBehaviour.h"
#include "game/ANTWorldEntity.h"
#include "game/ANTCharEntity.h"
#include "game/ARandom.h"
#include "game/AJimmyBehaviour.h"
#include "game/AGameplayData.h"

TDEFINE_CLASS(AJimmyBehaviour, APlayerBehaviour, 0x10000, 16);

AJimmyBehaviour::AJimmyBehaviour() {}

AJimmyBehaviour::~AJimmyBehaviour() {}

void AJimmyBehaviour::OnScheduleFinished(TINT a_iSchedule, void *a_pFailed)
{
    if (a_pFailed != TNULL) {
        if (a_iSchedule == 2) {
            TFLOAT fMin = 0.1f;
            TFLOAT fMax = 0.25f;
            m_fThinkDelay = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
        } else {
            APlayerBehaviour::OnScheduleFinished(a_iSchedule, a_pFailed);
        }
    }
    APlayerBehaviour::OnScheduleFinished(a_iSchedule, a_pFailed);
}

TBOOL AJimmyBehaviour::HandleTaskStart(TINT a_iArg1, TINT a_iArg2)
{
    if (a_iArg2 == 6) {
        ((ANTWorldEntity *)m_pOwner)->SetState(1, -1.0f);
        return TTRUE;
    }
    return APlayerBehaviour::HandleTaskStart(a_iArg1, a_iArg2);
}

TBOOL AJimmyBehaviour::HandleTaskEnd(TINT a_iSchedule, TINT a_iTask, TBOOL a_bFailed)
{
    return TFALSE;
}

TBOOL AJimmyBehaviour::GetAttackRange(TFLOAT *a_pf1, TFLOAT *a_pf2)
{
    switch (((ANTCharEntity *)m_pOwner)->m_iWeapon) {
    case 0:
        *a_pf1 = 0.0f;
        *a_pf2 = AGameplayData::ms_pSingleton->m_pPlayerRanges->m_fJimmyWeapon0;
        return TTRUE;
    case 3:
        *a_pf1 = 0.0f;
        *a_pf2 = AGameplayData::ms_pSingleton->m_pPlayerRanges->m_fJimmyWeapon3;
        return TTRUE;
    case 2:
        *a_pf1 = 0.0f;
        *a_pf2 = AGameplayData::ms_pSingleton->m_pPlayerRanges->m_fJimmyWeapon2;
        return TTRUE;
    case 1:
        *a_pf1 = 0.0f;
        *a_pf2 = AGameplayData::ms_pSingleton->m_pWeapons->m_fShrinkRange;
        return TTRUE;
    default:
        return AAIBehaviour::GetAttackRange(a_pf1, a_pf2);
    }
}

// Unit 0x7F0AE578-0x7F0AE928 (was game/ABobBehaviour.cpp): ABobBehaviour
// (include/game/ABobBehaviour.h).

#include <new>
#include "game/APlayerBehaviour.h"
// Nothing here uses it, but the original's .rodata has an empty string after
// "bad_alloc" and before the floats, as in ATimmyBehaviour's unit:
// AActorCarl.h's inline UnkStripped writes that string.
#include "game/AActorCarl.h"
#include "game/ABobBehaviour.h"
#include "game/ARandom.h"
#include "game/AGameplayData.h"

TDEFINE_CLASS(ABobBehaviour, APlayerBehaviour, 0x10000, 16);

ABobBehaviour::ABobBehaviour() {}

ABobBehaviour::~ABobBehaviour() {}

void ABobBehaviour::OnScheduleFinished(TINT a_iSchedule, TBOOL a_bFailed)
{
    if (a_bFailed != TFALSE) {
        if (a_iSchedule == 2) {
            TFLOAT fMin = 0.1f;
            TFLOAT fMax = 0.25f;
            m_fThinkDelay = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
        } else {
            APlayerBehaviour::OnScheduleFinished(a_iSchedule, a_bFailed);
        }
    }
    APlayerBehaviour::OnScheduleFinished(a_iSchedule, a_bFailed);
}

TBOOL ABobBehaviour::GetAttackRange(TFLOAT *a_pf1, TFLOAT *a_pf2)
{
    switch (((ANTCharEntity *)m_pOwner)->m_iWeapon) {
    case 0:
        *a_pf1 = 0.0f;
        *a_pf2 = AGameplayData::ms_pSingleton->m_pPlayerRanges->m_fBobWeapon0;
        return TTRUE;
    case 3:
        *a_pf1 = 0.0f;
        *a_pf2 = AGameplayData::ms_pSingleton->m_pPlayerRanges->m_fBobWeapon3;
        return TTRUE;
    case 1:
        *a_pf1 = 0.0f;
        *a_pf2 = AGameplayData::ms_pSingleton->m_pPlayerRanges->m_fBobWeapon1;
        return TTRUE;
    case 2:
        *a_pf1 = 0.0f;
        *a_pf2 = AGameplayData::ms_pSingleton->m_pPlayerRanges->m_fBobWeapon2;
        return TTRUE;
    default:
        return AAIBehaviour::GetAttackRange(a_pf1, a_pf2);
    }
}

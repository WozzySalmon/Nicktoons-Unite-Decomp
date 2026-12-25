// Unit 0x7F0B5D84-0x7F0B6108 (was game/ATimmyBehaviour.cpp): ATimmyBehaviour
// (include/game/ATimmyBehaviour.h).

#include <new>
#include "game/APlayerBehaviour.h"
// Nothing here uses it, but the original's .rodata has an empty string after
// "bad_alloc" and before the floats: the string of an inline member function
// whose class is unknown. AActorCarl.h's inline UnkStripped writes that string
// and nothing else in this unit.
#include "game/AActorCarl.h"
#include "game/ARandom.h"
#include "game/ATimmyBehaviour.h"
#include "game/AGameplayData.h"

TDEFINE_CLASS(ATimmyBehaviour, APlayerBehaviour, 0x10000, 16);

ATimmyBehaviour::ATimmyBehaviour() {}

ATimmyBehaviour::~ATimmyBehaviour() {}

void ATimmyBehaviour::OnScheduleFinished(TINT a_iSchedule, TBOOL a_bFailed)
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

TBOOL ATimmyBehaviour::GetAttackRange(TFLOAT *a_pf1, TFLOAT *a_pf2)
{
    switch (((ANTCharEntity *)m_pOwner)->m_iWeapon) {
    case 0:
        *a_pf1 = 0.0f;
        *a_pf2 = AGameplayData::ms_pSingleton->m_pPlayerRanges->m_fTimmyWeapon0;
        return TTRUE;
    case 2:
        *a_pf1 = 0.0f;
        *a_pf2 = AGameplayData::ms_pSingleton->m_pPlayerRanges->m_fTimmyWeapon2;
        return TTRUE;
    case 3:
        *a_pf1 = 0.0f;
        *a_pf2 = AGameplayData::ms_pSingleton->m_pPlayerRanges->m_fTimmyWeapon3;
        return TTRUE;
    default:
        return AAIBehaviour::GetAttackRange(a_pf1, a_pf2);
    }
}

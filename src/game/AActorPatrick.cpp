// Unit 0x7F1A09D8-0x7F1A0E30 (was game/AActorPatrick.cpp): AActorPatrick
// (include/game/AActorPatrick.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// "[ERROR]" string after "bad_alloc" (at 0x80090858), so the file includes
// it or a header that does.
#include "toshi/TRenderName.h"
#include "toshi/TPString8Static.h"
#include "game/AActorPatrick.h"
#include "game/AAnimatableObject.h"
#include "game/ARandom.h"

// The pooled names are this unit's own TPString8Statics at 0x8012C288,
// 0x8012C294 and 0x8012C2A0.
static TPString8Static s_strPatrick = "patrick";
static TPString8Static s_strIdle = "idle_lp";
static TPString8Static s_strFollow = "follow_me";

TDEFINE_CLASS(AActorPatrick, AActorTokenMiniGame, 0x10000, 16);

AActorPatrick::AActorPatrick()
    : AActorTokenMiniGame(s_strPatrick.m_oString)
{
    m_fIdleTime = 0.0f;
}

void AActorPatrick::PlayIdleAnimation()
{
    if (!m_pAnimatable->IsPlayingAnimation(s_strFollow.m_oString) &&
        ARandom::GetSingleton()->m_oRandom.GetInt(2) == 1 &&
        m_fIdleTime < 0.0f)
    {
        m_pAnimatable->PlayAnimation(s_strFollow.m_oString);
    }
    else if (!m_pAnimatable->IsPlayingAnimation(s_strIdle.m_oString) &&
             !m_pAnimatable->IsPlayingAnimation(s_strFollow.m_oString))
    {
        m_pAnimatable->PlayAnimation(s_strIdle.m_oString);
        TFLOAT fMin = 0.5f;
        TFLOAT fMax = 2.0f;
        m_fIdleTime = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
    }
}

void AActorPatrick::Tick(TFLOAT a_fDeltaTime)
{
    if ((m_ucEntityBits & 0x10) && m_fIdleTime > 0.0f) {
        m_fIdleTime -= a_fDeltaTime;
    }
    AActorTokenMiniGame::Tick(a_fDeltaTime);
}

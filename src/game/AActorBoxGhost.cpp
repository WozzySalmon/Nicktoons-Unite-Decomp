// Unit 0x7F19DE10-0x7F19E3C4 (was game/AActorBoxGhost.cpp): AActorBoxGhost
// (include/game/AActorBoxGhost.h).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TSkeleton.h"
#include "game/AActorBoxGhost.h"
#include "game/ATimmyWeapon.h"
#include "game/ADPL1RatCatchingState.h"
#include "game/AShadowManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/AHudData.h"
#include "toshi/T2Locale.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8Static.h"
#include "toshi/TRef.h"
#include "game/ALocaleString.h"

TDEFINE_CLASS(AActorBoxGhost, AWorldPropAnimated, 0x10000, 16);

// The animation set is counted while its animation is stopped.
static inline void StopAnimation(AActorBoxGhost *a_pThis)
{
    TRef<ANamedAnimationSet> oSet;
    oSet = a_pThis->m_pAnimatable->m_oAnimations.m_pNamedAnimationSet;
    oSet->RemoveAnimation(a_pThis->m_pTalkAnimation);
}

// Declared before use and defined at the end of the file, as in
// game/AAIDefaultSchedules.cpp, so the static initialiser keeps its order.
extern TPString8Static s_strCS03BoxGhost;
extern TPString8Static s_strTalkBL6BoxGhost;
extern TPString8Static s_strIdleBoxGhost;

AActorBoxGhost::AActorBoxGhost()
    : AWorldPropAnimated(TPString8::Create(TStringPools::GetTPString8Pool(), "BoxGhost"))
{
    m_iGameWon = 0;
    m_iHasTalked = 0;
    m_pTalkAnimation = TNULL;

    SetVisible(1);

    m_strActorName = "boxGhost";
    AShadowManager::ms_pSingleton->AddShadow(this, 0.85f);

    m_pTalkAnimation = CreateNamedAnimation(s_strTalkBL6BoxGhost.m_oString, 1.0f, 0);
}

AActorBoxGhost::~AActorBoxGhost()
{
    if (m_pAnimatable && m_pTalkAnimation) {
        StopAnimation(this);

        delete m_pTalkAnimation;
    }
}

void AActorBoxGhost::HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition)
{
    if (m_iGameWon == 0) {
        if (m_iHasTalked == 0) {
            ANickToonsWorldState::ms_pSingleton->AddChildState(new ADPL1RatCatchingState());
            m_iHasTalked = 1;
        } else {
            ANickToonsWorldState::ms_pSingleton->ShowMessage(
                T2Locale::ms_pSingleton->GetString(ALocaleString::INGAME_RATCATCHING_INCOMPLETE),
                AHudData::ms_pSingleton->m_pMessageBox->m_fBoxGhostTime, 0x190);
        }
    } else {
        m_pAnimatable->PlayAnimation(s_strTalkBL6BoxGhost.m_oString);
        ANickToonsWorldState::ms_pSingleton->ShowMessage(
            T2Locale::ms_pSingleton->GetString(ALocaleString::INGAME_RATCATCHING_WIN),
            AHudData::ms_pSingleton->m_pMessageBox->m_fBoxGhostTime, 0x190);
    }
}

void AActorBoxGhost::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    if (m_pAnimatable->IsAnimationDone(s_strTalkBL6BoxGhost.m_oString) &&
        !m_pAnimatable->IsPlayingAnimation(s_strIdleBoxGhost.m_oString))
        m_pAnimatable->PlayAnimation(s_strIdleBoxGhost.m_oString);
}

void AActorBoxGhost::OnGameWon()
{
    m_iGameWon = 1;
}

inline TBOOL AActorBoxGhost::CanInteract()
{
    return TTRUE;
}

TPString8Static s_strCS03BoxGhost = "CS03";
TPString8Static s_strTalkBL6BoxGhost = "Talk_BL6";
TPString8Static s_strIdleBoxGhost = "Idle";

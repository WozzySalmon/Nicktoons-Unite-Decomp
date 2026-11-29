// Unit 0x7F19DE10-0x7F19E3C4 (was game/Unk7F19DE10.cpp): AActorBoxGhost
// (include/game/AActorBoxGhost.h).

#include <new>
#include "toshi/TSkeleton.h"
#include "toshi/TRenderName.h"
#include "game/AActorBoxGhost.h"
#include "game/ATimmyWeapon.h"
#include "game/ADPL1RatCatchingState.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk80195958.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk80196100.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8Static.h"
#include "toshi/TRef.h"

TDEFINE_CLASS(AActorBoxGhost, AWorldPropAnimated, 0x10000, 16);

// The animation set is counted while its animation is stopped.
static inline void StopAnimation(ANamedAnimationSet *a_pSet, TUnk7F022F6C *a_pAnimation)
{
    TRef<ANamedAnimationSet> oSet(a_pSet);
    oSet->Unk7F023B6C(a_pAnimation);
}

// Declared before use and defined at the end of the file, as in
// game/AAIDefaultSchedules.cpp, so the static initialiser keeps its order.
extern TPString8Static s_strCS03BoxGhost;
extern TPString8Static s_strTalkBL6BoxGhost;
extern TPString8Static s_strIdleBoxGhost;

AActorBoxGhost::AActorBoxGhost()
    : AWorldPropAnimated(TPString8::Create(TUnk80196050::GetTPString8Pool(), "BoxGhost"))
{
    m_iUnk170 = 0;
    m_iUnk174 = 0;
    m_pUnk178 = TNULL;

    Unk7F08461C(1);

    m_strUnk8 = "boxGhost";
    TUnk80195D40::ms_pSingleton->Unk7F1D947C(this, 0.85f);

    m_pUnk178 = Unk7F13E2C0(s_strTalkBL6BoxGhost.m_oString, 0, 1.0f);
}

AActorBoxGhost::~AActorBoxGhost()
{
    if (m_pAnimD0 && m_pUnk178) {
        StopAnimation(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet, m_pUnk178);

        delete m_pUnk178;
    }
}

void AActorBoxGhost::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_iUnk170 == 0) {
        if (m_iUnk174 == 0) {
            TUnk80195958::ms_pSingleton->AddChildState(new ADPL1RatCatchingState());
            m_iUnk174 = 1;
        } else {
            TUnk80195958::ms_pSingleton->ShowMessage(
                TUnk80196100::ms_pSingleton->GetString(0xAE),
                TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk58, 0x190);
        }
    } else {
        m_pAnimD0->PlayAnimation(s_strTalkBL6BoxGhost.m_oString);
        TUnk80195958::ms_pSingleton->ShowMessage(
            TUnk80196100::ms_pSingleton->GetString(0xB0),
            TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk58, 0x190);
    }
}

void AActorBoxGhost::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);

    if (m_pAnimD0->Unk7F020ECC(s_strTalkBL6BoxGhost.m_oString) &&
        !m_pAnimD0->Unk7F020E64(s_strIdleBoxGhost.m_oString))
        m_pAnimD0->PlayAnimation(s_strIdleBoxGhost.m_oString);
}

void AActorBoxGhost::Unk7F19E254()
{
    m_iUnk170 = 1;
}

inline TBOOL AActorBoxGhost::Unk7F08469C()
{
    return TTRUE;
}

TPString8Static s_strCS03BoxGhost = "CS03";
TPString8Static s_strTalkBL6BoxGhost = "Talk_BL6";
TPString8Static s_strIdleBoxGhost = "Idle";

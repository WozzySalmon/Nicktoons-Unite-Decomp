// Unit 0x7F1A2A30-0x7F1A2F4C (was game/Unk7F1A2A30.cpp): ABoxGhost
// (include/game/ABoxGhost.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// "[ERROR]" string after "bad_alloc" (at 0x800922E8), so the file includes
// it or a header that does.
#include "toshi/TRenderName.h"
#include "toshi/TPString8Static.h"
#include "game/ABoxGhost.h"
#include "game/AAnimatableObject.h"
#include "game/AFollowerEffectManager.h"

// The pooled name is this unit's own TPString8Static at 0x8012C444.
static TPString8Static s_strActorBoxGhost = "actor_boxghost";

TDEFINE_CLASS(ABoxGhost, AActorTokenMiniGame, 0x10000, 16);

ABoxGhost::ABoxGhost()
    : AActorTokenMiniGame(s_strActorBoxGhost.m_oString)
{
    m_iHasFollowerEffect = 0;

    m_iSpineBone = m_pAnimatable->GetModelRef()->FindBone(TString8("c__spine"));
}

void ABoxGhost::Tick(TFLOAT a_fDeltaTime)
{
    AActorTokenMiniGame::Tick(a_fDeltaTime);

    if ((m_ucEntityBits >> 4) & 1) {
        if (m_iHasFollowerEffect == 0) {
            AFollowerEffectManager::ms_pSingleton->AddFollower(this, GetHalfSize()->y * 1.75f);
            m_iHasFollowerEffect = 1;
        }
    } else if (m_iHasFollowerEffect == 1) {
        AFollowerEffectManager::ms_pSingleton->RemoveFollower(this);
        m_iHasFollowerEffect = 0;
    }
}

// Takes the vector by value: the call's result lands in the argument slot,
// and the copy to a_rOut reads it with direct stack loads (a plain
// assignment from the call reads it through a base register).
static inline void CopyVector(TVector4 &a_rOut, TVector4 a_vValue)
{
    a_rOut = a_vValue;
}

void ABoxGhost::GetTargetPosition(TVector4 &a_rOut)
{
    if (m_iSpineBone == -1) {
        CopyVector(a_rOut, GetCentre());
    } else {
        TMatrix44 oMatrix;
        m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iSpineBone, oMatrix);
        a_rOut = oMatrix.GetTranslation();
    }
}

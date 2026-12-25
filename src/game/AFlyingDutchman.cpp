// Unit 0x7F1A3D20-0x7F1A43FC (was game/AFlyingDutchman.cpp): AFlyingDutchman
// (include/game/AFlyingDutchman.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// "[ERROR]" string after "bad_alloc" (at 0x80092A88), so the file includes
// it or a header that does.
#include "toshi/TRenderName.h"
#include "game/AFlyingDutchman.h"
#include "toshi/TPString8Static.h"
#include "toshi/TRef.h"
#include "game/AModelInstance.h"
#include "game/AAnimatableObject.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AFollowerEffectManager.h"
#include "game/AApplication.h"
#include "game/ASSeqState.h"
#include "game/AGameStateController.h"

// The pooled name is this unit's own TPString8Static at 0x8012C4BC.
static TPString8Static s_strActorDutchman = "actor_dutchman";

TDEFINE_CLASS(AFlyingDutchman, AActorTokenMiniGame, 0x10000, 16);

AFlyingDutchman::AFlyingDutchman()
    : AActorTokenMiniGame(s_strActorDutchman.m_oString)
{
    m_iEffectState = 0;
    m_iSpineBone = m_pAnimatable->GetModelRef()->FindBone(TString8("c_spine"));
    m_pAnimatable->GetModelRef()->EnableMultiTexture();
}

void AFlyingDutchman::PostCreate()
{
    AActorTokenMiniGame::PostCreate();

    SetHalfSize(TVector4(1.0f, 1.7f, 1.0f, 1.0f));
    ACollisionObject *pFilter = m_pCollision;
    pFilter->m_vHalfSize = *GetHalfSize();
    UpdateRadius();
}

void AFlyingDutchman::Tick(TFLOAT a_fDeltaTime)
{
    AActorTokenMiniGame::Tick(a_fDeltaTime);
    TBOOL bLit = (m_ucEntityBits & 0x10) >> 4;
    if (bLit) {
        if (m_iEffectState == 0) {
            AFollowerEffectManager::ms_pSingleton->AddFollower(this, GetHalfSize()->y * 3.0f);
            m_iEffectState = 1;
        }
    } else if (m_iEffectState == 1) {
        AFollowerEffectManager::ms_pSingleton->RemoveFollower(this);
        m_iEffectState = bLit;
    }
}

// Takes the vector by value: the call's result lands in the argument slot,
// and the copy to a_rOut reads it with direct stack loads (a plain
// assignment from the call reads it through a base register).
static inline void CopyVector(TVector4 &a_rOut, TVector4 a_vValue)
{
    a_rOut = a_vValue;
}

void AFlyingDutchman::GetTargetPosition(TVector4 &a_rOut)
{
    if (m_iSpineBone == -1) {
        CopyVector(a_rOut, GetCentre());
    } else {
        TMatrix44 oMatrix;
        m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iSpineBone, oMatrix);
        a_rOut = oMatrix.GetTranslation();
    }
}

void AFlyingDutchman::OnTalkFinished(void *a_pSender, TINT a_iMessage, TVector4 *a_pOut)
{
    TString8 oName("L6_CS2", 0);
    AGameStateController::ms_pSingleton->PushState(new ASSeqState(oName, 1));
}

TFLOAT AFlyingDutchman::UnkStripped() { return -1.0f; }

// Unit 0x7F1A3D20-0x7F1A43FC (was game/Unk7F1A3D20.cpp): AFlyingDutchman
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
#include "game/TUnk80195D88.h"
#include "game/AApplication.h"
#include "game/ASSeqState.h"

// The pooled name is this unit's own TPString8Static at 0x8012C4BC.
static TPString8Static s_strActorDutchman = "actor_dutchman";

TDEFINE_CLASS(AFlyingDutchman, AActorTokenMiniGame, 0x10000, 16);

AFlyingDutchman::AFlyingDutchman()
    : AActorTokenMiniGame(s_strActorDutchman.m_oString)
{
    m_iUnk4C0 = 0;
    m_iUnk4C4 = m_pAnimD0->GetModelRef()->Unk7F05C16C(TString8("c_spine"));
    m_pAnimD0->GetModelRef()->Unk7F05D180();
}

void AFlyingDutchman::Unk7F084654()
{
    AActorTokenMiniGame::Unk7F084654();

    Unk7F082B04(TVector4(1.0f, 1.7f, 1.0f, 1.0f));
    ACollisionObject *pFilter = m_pUnk20;
    pFilter->m_vUnk20 = *Unk7F084640();
    Unk7F0827A0();
}

void AFlyingDutchman::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AActorTokenMiniGame::Unk7F082B5C(a_fDeltaTime);
    TBOOL bLit = (m_ucUnkB8 & 0x10) >> 4;
    if (bLit) {
        if (m_iUnk4C0 == 0) {
            TUnk80195D88::ms_pSingleton->Unk7F1F85B4(this, Unk7F084640()->y * 3.0f);
            m_iUnk4C0 = 1;
        }
    } else if (m_iUnk4C0 == 1) {
        TUnk80195D88::ms_pSingleton->Unk7F1F8718(this);
        m_iUnk4C0 = bLit;
    }
}

// Takes the vector by value: the call's result lands in the argument slot,
// and the copy to a_rOut reads it with direct stack loads (a plain
// assignment from the call reads it through a base register).
static inline void CopyVector(TVector4 &a_rOut, TVector4 a_vValue)
{
    a_rOut = a_vValue;
}

void AFlyingDutchman::Unk7F084724(TVector4 &a_rOut)
{
    if (m_iUnk4C4 == -1) {
        CopyVector(a_rOut, Unk7F0847A8());
    } else {
        TMatrix44 oMatrix;
        m_pAnimD0->GetModelRef()->Unk7F05C25C(m_iUnk4C4, oMatrix);
        a_rOut = oMatrix.GetTranslation();
    }
}

void AFlyingDutchman::Unk7F1A1CAC(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    TString8 oName("L6_CS2", 0);
    AGameStateController::ms_pSingleton->Unk7F011918(new ASSeqState(oName, 1));
}

TFLOAT AFlyingDutchman::UnkStripped() { return -1.0f; }

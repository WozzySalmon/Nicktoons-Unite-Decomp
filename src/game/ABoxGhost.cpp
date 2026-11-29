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
#include "game/TUnk80195D88.h"

// The pooled name is this unit's own TPString8Static at 0x8012C444.
static TPString8Static s_strActorBoxGhost = "actor_boxghost";

TDEFINE_CLASS(ABoxGhost, AActorTokenMiniGame, 0x10000, 16);

ABoxGhost::ABoxGhost()
    : AActorTokenMiniGame(s_strActorBoxGhost.m_oString)
{
    m_iUnk4C0 = 0;

    TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
    AModelInstance *pModel = oModel.Get();
    TString8 sBone("c__spine");
    m_iUnk4C4 = pModel->Unk7F05C16C(sBone);
}

void ABoxGhost::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AActorTokenMiniGame::Unk7F082B5C(a_fDeltaTime);

    if ((m_ucUnkB8 >> 4) & 1) {
        if (m_iUnk4C0 == 0) {
            TUnk80195D88::ms_pSingleton->Unk7F1F85B4(this, Unk7F084640()->y * 1.75f);
            m_iUnk4C0 = 1;
        }
    } else if (m_iUnk4C0 == 1) {
        TUnk80195D88::ms_pSingleton->Unk7F1F8718(this);
        m_iUnk4C0 = 0;
    }
}

void ABoxGhost::Unk7F084724(TVector4 &a_rOut)
{
    if (m_iUnk4C4 == -1) {
        a_rOut = Unk7F0847A8();
    } else {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        TMatrix44 oMatrix;
        oModel->Unk7F05C25C(m_iUnk4C4, oMatrix);
        a_rOut = oMatrix.GetTranslation();
    }
}

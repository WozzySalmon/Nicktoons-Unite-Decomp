// Unit 0x7F14C018-0x7F14C7E8: APropBubblePlatform.
#include <new>
// The original's .rodata has TRenderName.h's empty string and message right
// after "bad_alloc", so this header is read before the game headers.
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TVector4.h"
#include "toshi/TRef.h"
#include "game/AAnimatableObject.h"
#include "game/TUnk7F14BA28.h"
#include "game/APropBubblePlatform.h"
#include "game/APropTramp.h"
#include "game/AModelInstance.h"

// Pooled strings (a TPString8Initialiser table fills them in).
extern TPString8 g_strBubble __asm__("lbl_80196E90");

extern TPString8 g_strAnimIdle __asm__("lbl_80196E58");

extern TPString8 g_strAnimMove __asm__("lbl_80196E68");

extern TPString8 g_strUnk80196E4C __asm__("lbl_80196E4C");

extern TPString8 g_strUnk80197128 __asm__("lbl_80197128");

extern TVector4 s_vAPropBubblePlatformUnk;

TDEFINE_CLASS(APropBubblePlatform, APropPlatform, 0x10000, 16);

// The colour passed to slot 66, built after the TClass in the initialiser.
TVector4 s_vAPropBubblePlatformUnk(2.5f, 1.5f, 2.5f, 1.0f);

APropBubblePlatform::APropBubblePlatform()
    : APropPlatform(g_strBubble, 1)
{
    m_pUnk260 = TNULL;
    m_iUnk174 = 0;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05CD80(1);
    }
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05D0AC();
    }
}

APropBubblePlatform::~APropBubblePlatform()
{
    delete m_pUnk260;
}

void APropBubblePlatform::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TPString8 *pName = static_cast<TPString8 *>(a_pUnk3);
    if (g_strUnk80197128 != *pName)
        return;
    if (m_iUnk170 != 1)
        return;
    m_pUnk260->Unk7F0836B8(a_rObject, a_pUnk, a_pUnk2, a_pUnk3);
    Unk7F150928();
}

void APropBubblePlatform::Unk7F150928()
{
    if (m_pAnimD0->Unk7F020E64(g_strAnimIdle) || m_pAnimD0->Unk7F020ECC(g_strAnimMove)) {
        m_pAnimD0->KillAllAnimations();
        m_pAnimD0->PlayAnimation(g_strUnk80196E4C);
    }
}

void APropBubblePlatform::Unk7F0828CC(AEntityParams *a_pProperties)
{
    APropPlatform::Unk7F0828CC(a_pProperties);

    m_pUnk260 = new APropTramp(TPString8::Create(TUnk80196050::GetTPString8Pool(), *m_pAnimD0->GetModelRef()->Unk7F05BBD0(), TNULL), this);
    m_pUnk260->m_fUnk190 = 1.0f;
    m_pUnk260->Unk7F08461C(0);
    Unk7F082B04(s_vAPropBubblePlatformUnk);
}

void APropBubblePlatform::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnk170 == 0) {
        m_iUnk170 = 1;
        m_pAnimD0->PlayAnimation(g_strAnimMove);
    }
}

void APropBubblePlatform::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    APropPlatform::Unk7F082B5C(a_fDeltaTime);
    m_pUnk260->Unk7F082B5C(a_fDeltaTime);
    TBOOL bPlaying = (m_pAnimD0->m_oUnk18.Unk7F024BC8() != 0);
    if (bPlaying == 0) {
        m_pAnimD0->KillAllAnimations();
        m_pAnimD0->PlayAnimation(g_strAnimIdle);
    }
}

void APropBubblePlatform::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    APropPlatform::Unk7F083FF4(a_rcTransform);
    m_pUnk260->Unk7F083FF4(a_rcTransform);
}

void APropBubblePlatform::Unk7F084118(const TVector4 &a_rcPosition)
{
    APropPlatform::Unk7F084118(a_rcPosition);
    m_pUnk260->Unk7F084118(a_rcPosition);
}

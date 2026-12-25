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
#include "game/APowerupData.h"
#include "game/APropBubblePlatform.h"
#include "game/APropTramp.h"
#include "game/AModelInstance.h"

// Pooled strings (a TPString8Initialiser table fills them in).
extern TPString8 g_strBubble __asm__("g_strBubble");

extern TPString8 g_strAnimIdle __asm__("g_strAnimIdle");

extern TPString8 g_strAnimMove __asm__("g_strAnimMove");

extern TPString8 g_strAnimBounce __asm__("g_strAnimBounce");

extern TPString8 g_strMat __asm__("g_strMat");

extern TVector4 s_vAPropBubblePlatformUnk;

TDEFINE_CLASS(APropBubblePlatform, APropPlatform, 0x10000, 16);

// The colour passed to slot 66, built after the TClass in the initialiser.
TVector4 s_vAPropBubblePlatformUnk(2.5f, 1.5f, 2.5f, 1.0f);

APropBubblePlatform::APropBubblePlatform()
    : APropPlatform(g_strBubble, 1)
{
    m_pTramp = TNULL;
    m_iLoop = 0;
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->SetFXMaterialFlag(1);
    }
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->Unk7F05D0AC();
    }
}

APropBubblePlatform::~APropBubblePlatform()
{
    delete m_pTramp;
}

void APropBubblePlatform::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TPString8 *pName = static_cast<TPString8 *>(a_pUnk3);
    if (g_strMat != *pName)
        return;
    if (m_iTriggered != 1)
        return;
    m_pTramp->OnTouched(a_rObject, a_pUnk, a_pUnk2, a_pUnk3);
    Bounce();
}

void APropBubblePlatform::Bounce()
{
    if (m_pAnimatable->IsPlayingAnimation(g_strAnimIdle) || m_pAnimatable->IsAnimationDone(g_strAnimMove)) {
        m_pAnimatable->KillAllAnimations();
        m_pAnimatable->PlayAnimation(g_strAnimBounce);
    }
}

void APropBubblePlatform::ProcessParams(AEntityParams *a_pProperties)
{
    APropPlatform::ProcessParams(a_pProperties);

    m_pTramp = new APropTramp(TPString8::Create(TStringPools::GetTPString8Pool(), *m_pAnimatable->GetModelRef()->GetModelName(), TNULL), this);
    m_pTramp->m_fBounceSpeed = 1.0f;
    m_pTramp->SetVisible(0);
    SetHalfSize(s_vAPropBubblePlatformUnk);
}

void APropBubblePlatform::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iTriggered == 0) {
        m_iTriggered = 1;
        m_pAnimatable->PlayAnimation(g_strAnimMove);
    }
}

void APropBubblePlatform::Tick(TFLOAT a_fDeltaTime)
{
    APropPlatform::Tick(a_fDeltaTime);
    m_pTramp->Tick(a_fDeltaTime);
    TBOOL bPlaying = (m_pAnimatable->m_oAnimations.GetMainAnimation() != 0);
    if (bPlaying == 0) {
        m_pAnimatable->KillAllAnimations();
        m_pAnimatable->PlayAnimation(g_strAnimIdle);
    }
}

void APropBubblePlatform::SetMatrix(const TMatrix44 &a_rcTransform)
{
    APropPlatform::SetMatrix(a_rcTransform);
    m_pTramp->SetMatrix(a_rcTransform);
}

void APropBubblePlatform::SetPosition(const TVector4 &a_rcPosition)
{
    APropPlatform::SetPosition(a_rcPosition);
    m_pTramp->SetPosition(a_rcPosition);
}

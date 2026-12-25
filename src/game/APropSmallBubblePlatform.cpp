// Unit 0x7F1509F8-0x7F150F1C (was game/APropSmallBubblePlatform.cpp): the small bubble
// platform (include/game/APropSmallBubblePlatform.h).

#include <new>
// The original's .rodata has TRenderName.h's empty string and message
// right after "bad_alloc": write them first, before AAnimatableObject.h
// includes the same header again.
#include "toshi/TRenderName.h"
#include "game/APropSmallBubblePlatform.h"
#include "game/AAnimatableObject.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/TRef.h"

// Pooled strings (a TPString8Initialiser table fills them in).
extern TPString8 g_strBubble __asm__("g_strBubble");
extern TPString8 g_strAnimIdle __asm__("g_strAnimIdle");
extern TPString8 g_strAnimMove __asm__("g_strAnimMove");

TDEFINE_CLASS(APropSmallBubblePlatform, APropPlatform, 0x10000, 16);

APropSmallBubblePlatform::APropSmallBubblePlatform()
    : APropPlatform(g_strBubble, 0), m_fScale(0.67f)
{
    SetVisible(1);
    m_pAnimatable->GetModelRef()->SetScale(TVector4(m_fScale, m_fScale, m_fScale, 1.0f));
}

APropSmallBubblePlatform::~APropSmallBubblePlatform() {}

void APropSmallBubblePlatform::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (m_iTriggered == 1) {
        if (m_pAnimatable->IsPlayingAnimation(g_strAnimIdle))
            m_pAnimatable->StopAnimation(g_strAnimIdle);
        APropPlatform::OnTouched(a_rObject, a_pUnk, a_pUnk2, a_pUnk3);
    }
}

void APropSmallBubblePlatform::ProcessParams(AEntityParams *a_pProperties)
{
    if (m_pCollision == 0) {
        m_pCollision = new ACollisionObject((TObject *)this, -1);
    }
    APropPlatform::ProcessParams(a_pProperties);
    SetHalfSize(*GetHalfSize() * TVector4(m_fScale, m_fScale, m_fScale, 1.0f));
}

void APropSmallBubblePlatform::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iTriggered == 0) {
        m_iTriggered = 1;
        m_pAnimatable->PlayAnimation(g_strAnimMove);
    }
}

void APropSmallBubblePlatform::Tick(TFLOAT a_fDeltaTime)
{
    APropPlatform::Tick(a_fDeltaTime);
    if (m_pAnimatable->m_oAnimations.GetMainAnimation() == 0) {
        m_pAnimatable->KillAllAnimations();
        m_pAnimatable->PlayAnimation(g_strAnimIdle);
    }
}

void APropSmallBubblePlatform::ClearTrigger() {}

// The original's .rodata has a -1.0f after the functions' constants that no
// function here uses: a function the linker removed left it behind.
static TSTRIPPED TFLOAT APropSmallBubblePlatform_StrippedConstant() { return -1.0f; }

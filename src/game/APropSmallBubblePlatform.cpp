// Unit 0x7F1509F8-0x7F150F1C (was game/Unk7F1509F8.cpp): the small bubble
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
extern TPString8 g_strBubble __asm__("lbl_80196E90");
extern TPString8 g_strAnimIdle __asm__("lbl_80196E58");
extern TPString8 g_strAnimMove __asm__("lbl_80196E68");

TDEFINE_CLASS(APropSmallBubblePlatform, APropPlatform, 0x10000, 16);

APropSmallBubblePlatform::APropSmallBubblePlatform()
    : APropPlatform(g_strBubble, 0), m_fUnk260(0.67f)
{
    Unk7F08461C(1);
    m_pAnimD0->GetModelRef()->SetUnk20(TVector4(m_fUnk260, m_fUnk260, m_fUnk260, 1.0f));
}

APropSmallBubblePlatform::~APropSmallBubblePlatform() {}

void APropSmallBubblePlatform::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (m_iUnk170 == 1) {
        if (m_pAnimD0->Unk7F020E64(g_strAnimIdle))
            m_pAnimD0->Unk7F020DF4(g_strAnimIdle);
        APropPlatform::Unk7F0836B8(a_rObject, a_pUnk, a_pUnk2, a_pUnk3);
    }
}

void APropSmallBubblePlatform::Unk7F0828CC(AEntityParams *a_pProperties)
{
    if (m_pUnk20 == 0) {
        m_pUnk20 = new ACollisionObject((TObject *)this, -1);
    }
    APropPlatform::Unk7F0828CC(a_pProperties);
    Unk7F082B04(*Unk7F084640() * TVector4(m_fUnk260, m_fUnk260, m_fUnk260, 1.0f));
}

void APropSmallBubblePlatform::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnk170 == 0) {
        m_iUnk170 = 1;
        m_pAnimD0->PlayAnimation(g_strAnimMove);
    }
}

void APropSmallBubblePlatform::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    APropPlatform::Unk7F082B5C(a_fDeltaTime);
    if (m_pAnimD0->m_oUnk18.Unk7F024BC8() == 0) {
        m_pAnimD0->KillAllAnimations();
        m_pAnimD0->PlayAnimation(g_strAnimIdle);
    }
}

void APropSmallBubblePlatform::Unk7F1505B0() {}

// The original's .rodata has a -1.0f after the functions' constants that no
// function here uses: a function the linker removed left it behind.
static TSTRIPPED TFLOAT APropSmallBubblePlatform_StrippedConstant() { return -1.0f; }

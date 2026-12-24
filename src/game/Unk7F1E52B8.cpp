// Unit 0x7F1E52B8-0x7F1E5474: two particle effects run together,
// TUnk7F1E52B8 (include/game/TUnk7F1E52B8.h).

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F1E52B8.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AParticleSystemGeneric.h"

// The ghost fist's pooled effect names (game/Unk7F045B60.cpp).
extern TPString8 lbl_80197048;
extern TPString8 lbl_8019704C;

TUnk7F1E52B8::TUnk7F1E52B8()
    : m_pEffect1(TNULL)
    , m_pEffect2(TNULL)
    , m_pName1(&lbl_8019704C)
    , m_pName2(&lbl_80197048)
{
}

TUnk7F1E52B8::TUnk7F1E52B8(const TPString8 *a_pName1, const TPString8 *a_pName2)
    : m_pEffect1(TNULL)
    , m_pEffect2(TNULL)
    , m_pName1(a_pName1)
    , m_pName2(a_pName2)
{
}

TUnk7F1E52B8::~TUnk7F1E52B8()
{
}

void TUnk7F1E52B8::Unk7F1E5320(const TVector4 &a_rPosition)
{
    if (m_pEffect1 || m_pEffect2)
        Unk7F1E53A8();
    m_pEffect1 = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(*m_pName1, a_rPosition, TVector4::VEC_NEGY, TTRUE);
    m_pEffect2 = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(*m_pName2, a_rPosition, TVector4::VEC_NEGY, TTRUE);
}

void TUnk7F1E52B8::Unk7F1E53A8()
{
    if (m_pEffect1) {
        m_pEffect1->StopEmitting(0, 1);
        m_pEffect1 = TNULL;
    }
    if (m_pEffect2) {
        m_pEffect2->StopEmitting(0, 1);
        m_pEffect2 = TNULL;
    }
}

void TUnk7F1E52B8::Unk7F1E5410(const TVector4 &a_rPosition)
{
    if (m_pEffect1)
        m_pEffect1->m_vPosition = a_rPosition;
    if (m_pEffect2)
        m_pEffect2->m_vPosition = a_rPosition;
}

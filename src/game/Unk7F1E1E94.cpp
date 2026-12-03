// Unit 0x7F1E1E94-0x7F1E37D8: the shrink ray's effect (not written yet) and
// the small particle helpers around it: TUnk7F1E1E94 (include/game/
// TUnk7F1E1E94.h), TUnk7F1E20F8 and TUnk7F1E2298. The .rodata of this range
// holds four "bad_alloc" strings, so the original is four source files; the
// functions are compared one by one, and none is linked yet.
#include "game/TUnk7F1E1E94.h"
#include "game/TUnk7F1E20F8.h"
#include "game/TUnk7F1E2298.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "game/ARandom.h"
#include "toshi/TMemory.h"

extern TPString8 lbl_80196E1C __asm__("lbl_80196E1C");

TUnk7F1E1E94::TUnk7F1E1E94()
    : m_pUnk04(TNULL)
    , m_pUnk00(TNULL)
    , m_vUnk10(TVector4::VEC_ZERO)
{
    m_iUnk20 = -0x38;
    m_fUnk24 = 1.0f;
}

void TUnk7F1E1E94::Unk7F1E1EE8(TINT a_iMode)
{
    Unk7F1E201C();
    if (a_iMode & 1)
        TFree(this);
}

void TUnk7F1E1E94::Unk7F1E1F28(TFLOAT a_fUnk)
{
    m_fUnk24 = a_fUnk;
    Unk7F1E2060();
}

void TUnk7F1E1E94::Unk7F1E1F4C(TINT a_iUnk)
{
    m_iUnk20 = a_iUnk;
    Unk7F1E2060();
}

void TUnk7F1E1E94::Unk7F1E1F70(TVector4 &a_rVec)
{
    m_vUnk10 = a_rVec;
    Unk7F1E2060();
}

void TUnk7F1E1E94::Unk7F1E1FB8()
{
    AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196E1C, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (pSystem)
        m_pUnk00 = pSystem->Unk7F22CE88(lbl_80196E1C);
    Unk7F1E2060();
}

void TUnk7F1E1E94::Unk7F1E201C()
{
    if (m_pUnk04)
        m_pUnk04->Reset();
    m_pUnk04 = TNULL;
    m_pUnk00 = TNULL;
}

void TUnk7F1E1E94::Unk7F1E2060()
{
    if (m_pUnk00) {
        if (m_pUnk04)
            m_pUnk04->Reset();
        m_pUnk04 = m_pUnk00->Unk7F233D80();
        if (m_pUnk04) {
            m_pUnk04->m_fUnk5C = m_fUnk24;
            m_pUnk04->m_vUnk10 = m_vUnk10;
            m_pUnk04->m_uiColour = m_iUnk20;
        }
    }
}

TUnk7F1E20F8::TUnk7F1E20F8(TFLOAT a_fLimit, TFLOAT a_fMaxSpeed, TFLOAT a_fStep, TFLOAT a_fRate)
{
    Unk7F1E2128(a_fLimit, a_fMaxSpeed, a_fStep, a_fRate);
}

void TUnk7F1E20F8::Unk7F1E2128(TFLOAT a_fLimit, TFLOAT a_fMaxSpeed, TFLOAT a_fStep, TFLOAT a_fRate)
{
    m_fUnk00 = a_fLimit;
    m_fUnk04 = a_fMaxSpeed;
    m_fUnk08 = a_fStep;
    m_fUnk0C = 1.0f / a_fRate;
    Unk7F1E2168();
}

void TUnk7F1E20F8::Unk7F1E2168()
{
    m_fUnk14 = 0.0f;
    m_fUnk18 = 0.0f;
    m_fUnk10 = 0.0f;
}

void TUnk7F1E20F8::Unk7F1E2180(TFLOAT a_fDeltaTime)
{
    m_fUnk18 += a_fDeltaTime;
    if (!(m_fUnk0C >= m_fUnk18)) {
        do {
            m_fUnk18 -= m_fUnk0C;
            TINT iSign;
            if (-m_fUnk00 >= m_fUnk10)
                iSign = 1;
            else if (!(m_fUnk00 <= m_fUnk10))
                iSign = ARandom::GetSingleton()->m_oRandom.GetInt(2) != 0 ? 1 : -1;
            else
                iSign = -1;
            m_fUnk14 = (TFLOAT)iSign * m_fUnk08 + m_fUnk14;
        } while (m_fUnk0C < m_fUnk18);
    }
    if (!(m_fUnk04 >= m_fUnk14))
        m_fUnk14 = m_fUnk04;
    m_fUnk10 = m_fUnk14 * a_fDeltaTime + m_fUnk10;
}

TUnk7F1E2298::TUnk7F1E2298(TFLOAT a_f0, TFLOAT a_f4, TFLOAT a_f8, TFLOAT a_fC)
{
    Unk7F1E22C8(a_f0, a_f4, a_f8, a_fC);
}

void TUnk7F1E2298::Unk7F1E22C8(TFLOAT a_f0, TFLOAT a_f4, TFLOAT a_fC, TFLOAT a_fD)
{
    m_fUnk00 = a_f0;
    m_fUnk08 = a_f4 * a_f4;
    m_fUnk0C = a_fC;
    m_fUnk04 = a_f4;
    m_fUnk10 = 1.0f / a_fD;
    Unk7F1E2310();
}

void TUnk7F1E2298::Unk7F1E2310()
{
    m_fUnk40 = 0.0f;
    m_vUnk20 = TVector4::VEC_ZERO;
    m_vUnk30 = TVector4::VEC_ZERO;
}

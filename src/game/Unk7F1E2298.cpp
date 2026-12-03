// Unit 0x7F1E2298-0x7F1E28BC: TUnk7F1E2298 (include/game/TUnk7F1E2298.h) and
// the function at 0x7F1E2370.
#include <new>
#include "game/TUnk7F1E2298.h"
#include "game/ARandom.h"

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

// One axis of the push: towards +1 below -a_fLimit, towards -1 above
// +a_fLimit, either way in between.
static inline TFLOAT Unk7F1E2370_Push(TRandom *a_pRandom, TFLOAT a_fLimit, TFLOAT a_fPos)
{
    if (!(-a_fLimit < a_fPos))
        return a_pRandom->GetFloat();
    if (!(a_fLimit > a_fPos))
        return a_pRandom->GetFloatMinMax(-1.0f, 0.0f);
    return a_pRandom->GetFloatMinMax(-1.0f, 1.0f);
}

void TUnk7F1E2298::Unk7F1E2370(TFLOAT a_fDelta)
{
    m_fUnk40 += a_fDelta;
    if (!(m_fUnk10 >= m_fUnk40)) {
        do {
            m_fUnk40 -= m_fUnk10;
            TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
            TVector4 vPush;
            vPush.x = Unk7F1E2370_Push(pRandom, m_fUnk00, m_vUnk20.x);
            vPush.y = Unk7F1E2370_Push(pRandom, m_fUnk00, m_vUnk20.y);
            vPush.z = Unk7F1E2370_Push(pRandom, m_fUnk00, m_vUnk20.z);
            vPush.Normalise();
            m_vUnk30.Add(vPush * m_fUnk0C);
        } while (m_fUnk10 < m_fUnk40);
    }
    if (!(m_fUnk08 >= m_vUnk30.MagnitudeSq()))
        m_vUnk30.ClampLength(m_fUnk04);
    m_vUnk20.Add(m_vUnk30 * a_fDelta);
}

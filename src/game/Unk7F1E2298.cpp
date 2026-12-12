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

void TUnk7F1E2298::Unk7F1E2370(TFLOAT a_fDelta)
{
    m_fUnk40 += a_fDelta;
    while (m_fUnk10 < m_fUnk40) {
        m_fUnk40 -= m_fUnk10;
        TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
        // Each axis is pushed towards +1 below -m_fUnk00, towards -1 above
        // +m_fUnk00, and either way in between. Written out three times: an
        // inline helper stores the results later.
        TVector4 vPush;
        if (-m_fUnk00 >= m_vUnk20.x)
            vPush.x = pRandom->GetFloat();
        else if (m_fUnk00 <= m_vUnk20.x)
            vPush.x = pRandom->GetFloatMinMax(-1.0f, 0.0f);
        else
            vPush.x = pRandom->GetFloatMinMax(-1.0f, 1.0f);
        if (-m_fUnk00 >= m_vUnk20.y)
            vPush.y = pRandom->GetFloat();
        else if (m_fUnk00 <= m_vUnk20.y)
            vPush.y = pRandom->GetFloatMinMax(-1.0f, 0.0f);
        else
            vPush.y = pRandom->GetFloatMinMax(-1.0f, 1.0f);
        if (-m_fUnk00 >= m_vUnk20.z)
            vPush.z = pRandom->GetFloat();
        else if (m_fUnk00 <= m_vUnk20.z)
            vPush.z = pRandom->GetFloatMinMax(-1.0f, 0.0f);
        else
            vPush.z = pRandom->GetFloatMinMax(-1.0f, 1.0f);
        vPush.Normalise();
        m_vUnk30.Add(vPush * m_fUnk0C);
    }
    if (m_fUnk08 < m_vUnk30.MagnitudeSq())
        m_vUnk30.ClampLength(m_fUnk04);
    m_vUnk20.Add(m_vUnk30 * a_fDelta);
}

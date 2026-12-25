// Unit 0x7F1E2298-0x7F1E28BC: AWanderingOffset (include/game/AWanderingOffset.h) and
// the function at 0x7F1E2370.
#include <new>
#include "game/AWanderingOffset.h"
#include "game/ARandom.h"

AWanderingOffset::AWanderingOffset(TFLOAT a_f0, TFLOAT a_f4, TFLOAT a_f8, TFLOAT a_fC)
{
    Init(a_f0, a_f4, a_f8, a_fC);
}

void AWanderingOffset::Init(TFLOAT a_f0, TFLOAT a_f4, TFLOAT a_fC, TFLOAT a_fD)
{
    m_fRange = a_f0;
    m_fMaxSpeedSq = a_f4 * a_f4;
    m_fPushStrength = a_fC;
    m_fMaxSpeed = a_f4;
    m_fStepTime = 1.0f / a_fD;
    Reset();
}

void AWanderingOffset::Reset()
{
    m_fTimeSinceStep = 0.0f;
    m_vOffset = TVector4::VEC_ZERO;
    m_vVelocity = TVector4::VEC_ZERO;
}

void AWanderingOffset::Update(TFLOAT a_fDelta)
{
    m_fTimeSinceStep += a_fDelta;
    while (m_fStepTime < m_fTimeSinceStep) {
        m_fTimeSinceStep -= m_fStepTime;
        TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
        // Each axis is pushed towards +1 below -m_fUnk00, towards -1 above
        // +m_fUnk00, and either way in between. Written out three times: an
        // inline helper stores the results later.
        TVector4 vPush;
        if (-m_fRange >= m_vOffset.x)
            vPush.x = pRandom->GetFloat();
        else if (m_fRange <= m_vOffset.x)
            vPush.x = pRandom->GetFloatMinMax(-1.0f, 0.0f);
        else
            vPush.x = pRandom->GetFloatMinMax(-1.0f, 1.0f);
        if (-m_fRange >= m_vOffset.y)
            vPush.y = pRandom->GetFloat();
        else if (m_fRange <= m_vOffset.y)
            vPush.y = pRandom->GetFloatMinMax(-1.0f, 0.0f);
        else
            vPush.y = pRandom->GetFloatMinMax(-1.0f, 1.0f);
        if (-m_fRange >= m_vOffset.z)
            vPush.z = pRandom->GetFloat();
        else if (m_fRange <= m_vOffset.z)
            vPush.z = pRandom->GetFloatMinMax(-1.0f, 0.0f);
        else
            vPush.z = pRandom->GetFloatMinMax(-1.0f, 1.0f);
        vPush.Normalise();
        m_vVelocity.Add(vPush * m_fPushStrength);
    }
    if (m_fMaxSpeedSq < m_vVelocity.MagnitudeSq())
        m_vVelocity.ClampLength(m_fMaxSpeed);
    m_vOffset.Add(m_vVelocity * a_fDelta);
}

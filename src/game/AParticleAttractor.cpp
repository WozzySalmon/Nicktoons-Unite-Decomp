// Unit 0x7F22D7C4-0x7F22DEA4 (was game/AParticleAttractor.cpp): AParticleAttractor
// (include/game/AParticleAttractor.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AParticleAttractor.h"
#include "game/AParticleTest.h"
#include "game/AParticle.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TMath.h"
#include "game/AParticleEmitterType.h"

// Pooled strings (TPString8Initialiser tables fill them in).
extern TPString8 g_strMagnitude __asm__("g_strMagnitude");
extern TPString8 g_strPosition __asm__("g_strPosition");
extern TPString8 g_strRadius __asm__("g_strRadius");


// The object the particle keeps at 0x50, with the emitter it points to at
// 0xC. No Toshi decomp has them, so the members keep their offsets.
class AEmitterHolderView {
public:
    TUINT8 m_aUnk00[0x20];
    TVector4 m_vPosition;
};

class AAttractorEmitterView {
public:
    AEmitterHolderView *m_pHolder; // 0x0
    TUINT8 m_aUnk04[0x8C];
    TVector4 m_vDirection; // 0x90
};

class AParticleEmitterRefView {
public:
    TUINT8 m_aUnk00[0xC];
    AAttractorEmitterView *m_pEmitter; // 0xC
};

// The emitter the particle came from.
static inline AAttractorEmitterView *GetEmitter(AParticle *a_pParticle)
{
    return ((AParticleEmitterRefView *)a_pParticle->m_pEmitter)->m_pEmitter;
}

TDEFINE_CLASS(AParticleAttractor, AParticleAffector, 0x10000, 16);

AParticleAttractor::AParticleAttractor()
    : m_vPosition(0.0f, 0.0f, 0.0f)
{
}

void AParticleAttractor::Create(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
{
    AParticleAffector::Create(a_pProperties, a_pEmitterType);

    a_pProperties->GetRequiredPropertyValue(m_vPosition, g_strPosition);
    a_pProperties->GetRequiredPropertyValue(m_fMagnitude, g_strMagnitude);
    a_pProperties->GetRequiredPropertyValue(m_fRadius, g_strRadius);
}

void AParticleAttractor::Apply(AParticle *a_pParticle, TFLOAT a_fDeltaTime)
{
    if (m_pTest && m_pTest->Test(a_pParticle) != TTRUE)
        return;

    const TVector4 &rVelocity = GetEmitter(a_pParticle)->m_vDirection;
    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    if (TMath::Abs(TVector4::DotProduct3(rVelocity, TVector4::VEC_NEGY)) > 0.9f)
        oMatrix.LookAtDirection(rVelocity, TVector4::VEC_POSZ);
    else
        oMatrix.LookAtDirection(rVelocity, TVector4::VEC_NEGY);
    oMatrix.GetTranslation() = GetEmitter(a_pParticle)->m_pHolder->m_vPosition;

    TVector4 vTarget = m_vPosition;
    oMatrix.TransformVector(vTarget);

    TVector4 vPosition = a_pParticle->m_vPosition;
    if (m_pEmitterType->m_uiFlags & 0x10)
        vPosition += GetEmitter(a_pParticle)->m_pHolder->m_vPosition;

    TVector4 vDelta = vTarget - vPosition;
    TFLOAT fDistance = vDelta.Magnitude();
    if (fDistance < 0.001f) {
        a_pParticle->SetVelocity(TVector4::VEC_ZERO);
        return;
    }

    TFLOAT fScale = 0.0f;
    if (m_fRadius < 0.0f) {
        TFLOAT fRadius = -m_fRadius;
        if (fDistance <= fRadius)
            fScale = TMath::Lerp(0.0f, m_fMagnitude, fDistance / fRadius);
    } else {
        if (fDistance <= m_fRadius)
            fScale = TMath::Lerp(m_fMagnitude, 0.0f, fDistance / m_fRadius);
    }

    vDelta.Multiply(fScale * a_fDeltaTime / fDistance);
    TVector4 vVelocity = a_pParticle->m_vVelocity + vDelta;
    TVector4 vStep = vVelocity;
    vStep.Multiply(a_fDeltaTime);

    if (vStep.MagnitudeSq() >= fDistance * fDistance) {
        a_pParticle->SetVelocity(TVector4::VEC_ZERO);
        if (m_pEmitterType->m_uiFlags & 0x10)
            a_pParticle->SetPosition(vTarget - GetEmitter(a_pParticle)->m_pHolder->m_vPosition);
        else
            a_pParticle->SetPositionRef(vTarget);
    } else {
        a_pParticle->SetVelocity(vVelocity);
    }
}

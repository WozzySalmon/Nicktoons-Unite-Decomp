// Unit 0x7F22D7C4-0x7F22DEA4 (was game/Unk7F22D7C4.cpp): AParticleAttractor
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
extern TPString8 g_strMagnitude __asm__("lbl_80196CC8");
extern TPString8 g_strPosition __asm__("lbl_80196D40");
extern TPString8 g_strRadius __asm__("lbl_80196D4C");

// The matrix the emitter keeps, copied into a local before its rotation is
// set from the emitter's direction (only what the attractor reads).
extern const TMatrix44 g_oMatrix __asm__("lbl_8012EE10");

// The object the particle keeps at 0x50, with the emitter it points to at
// 0xC. No Toshi decomp has them, so the members keep their offsets.
class TUnkAttractorHolder {
public:
    TUINT8 m_aUnk00[0x20];
    TVector4 m_vUnk20;
};

class TUnkAttractorEmitter {
public:
    TUnkAttractorHolder *m_pHolder; // 0x0
    TUINT8 m_aUnk04[0x8C];
    TVector4 m_vUnk90; // 0x90
};

class TUnkAttractorParticleData {
public:
    TUINT8 m_aUnk00[0xC];
    TUnkAttractorEmitter *m_pEmitter; // 0xC
};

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

    TUnkAttractorEmitter *pEmitter = ((TUnkAttractorParticleData *)a_pParticle->m_pUnk50)->m_pEmitter;
    TMatrix44 oMatrix = g_oMatrix;

    if (!(__builtin_fabsf(pEmitter->m_vUnk90.Unk7F299154(TVector4::VEC_NEGY)) <= 0.9f))
        oMatrix.Unk7F2933F8(pEmitter->m_vUnk90, TVector4::VEC_POSZ);
    else
        oMatrix.Unk7F2933F8(pEmitter->m_vUnk90, TVector4::VEC_NEGY);

    // The matrix's translation column is the emitter's position.
    *(TVector4 *)&oMatrix.m_f41 = pEmitter->m_pHolder->m_vUnk20;

    TVector4 vTarget;
    TMatrix44::Unk7F293550(vTarget, oMatrix, m_vPosition);

    TVector4 vPosition = a_pParticle->m_vUnk10;

    if (m_pEmitterType->m_uiUnkDC & 0x10) {
        vPosition.x += pEmitter->m_pHolder->m_vUnk20.x;
        vPosition.y += pEmitter->m_pHolder->m_vUnk20.y;
        vPosition.z += pEmitter->m_pHolder->m_vUnk20.z;
    }

    TVector4 vDelta = vTarget - vPosition;
    TFLOAT fDistance = vDelta.Magnitude();

    if (!(fDistance >= 0.001f)) {
        a_pParticle->m_vUnk20 = TVector4::VEC_ZERO;
        return;
    }

    TFLOAT fScale = 0.0f;

    if (!(m_fRadius >= 0.0f)) {
        TFLOAT fRadius = -m_fRadius;
        if (!(fDistance > fRadius))
            fScale = TMath::Lerp(0.0f, m_fMagnitude, fDistance / fRadius);
    } else {
        if (!(fDistance > m_fRadius))
            fScale = TMath::Lerp(m_fMagnitude, 0.0f, fDistance / m_fRadius);
    }

    vDelta.Multiply(fScale * a_fDeltaTime / fDistance);
    TVector4 vVelocity = a_pParticle->m_vUnk20 + vDelta;
    TVector4 vStep = vVelocity;
    vStep.Multiply(a_fDeltaTime);

    if (vStep.MagnitudeSq() < fDistance * fDistance) {
        a_pParticle->m_vUnk20 = vVelocity;
        return;
    }

    a_pParticle->m_vUnk20 = TVector4::VEC_ZERO;
    if (m_pEmitterType->m_uiUnkDC & 0x10)
        a_pParticle->m_vUnk10 = vTarget - pEmitter->m_pHolder->m_vUnk20;
    else
        a_pParticle->m_vUnk10 = vTarget;
}

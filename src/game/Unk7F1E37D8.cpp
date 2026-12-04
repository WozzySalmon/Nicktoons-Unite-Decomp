// Unit 0x7F1E37D8-0x7F1E3E68: TUnk7F1E37D8 (include/game/TUnk7F1E37D8.h),
// the particle trail AWalker keeps. Its .rodata starts with "bad_alloc",
// the "[ERROR]" text and the two TTexture strings, as in Unk7F1E34B0. The two T2Vector functions at the end are the
// instantiations for the particle type's list of affectors that it uses.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/TUnk7F1E37D8.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleScale.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"

typedef AParticleEmitterType::AffectorVector AffectorVector;

template <>
AffectorVector::Iterator AffectorVector::Begin();
template <>
AffectorVector::Iterator AffectorVector::End();

TUnk7F1E37D8::TUnk7F1E37D8(const TPString8 &a_rName, TFLOAT a_fStep)
    : m_pEmitter(TNULL)
    , m_strName(a_rName)
{
    m_iUnk34 = 0;
    m_fUnk38 = a_fStep;
    m_fUnk3C = -1.0f;
}

void TUnk7F1E37D8::Unk7F1E382C(const TVector4 &a_rVec)
{
    m_iUnk34 = 1;
    AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(m_strName, TVector4::VEC_ZERO, a_rVec, TTRUE);
    if (pSystem) {
        m_pEmitter = pSystem->Unk7F22CE88(m_strName);
        m_pEmitter->m_pUnkC->m_vUnk90 = a_rVec;

        AffectorVector &rAffectors = m_pEmitter->m_pUnkC->m_pUnk4->m_oAffectors;
        for (AffectorVector::Iterator it = rAffectors.Begin(); it != rAffectors.End(); ++it) {
            const TClass *pScaleClass = &AParticleScale::ms_oClass;
            AParticleAffector *pAffector = it.Value();
            if (pAffector->GetClass()->IsA(pScaleClass)) {
                m_fUnk3C = static_cast<AParticleScale *>(pAffector)->m_fTargetSize;
                m_fUnk40 = static_cast<AParticleScale *>(pAffector)->m_fRate;
                return;
            }
        }
    }
}

void TUnk7F1E37D8::Unk7F1E3988()
{
    m_iUnk34 = 0;
    if (m_pEmitter) {
        m_pEmitter->m_pUnkC->m_pUnk0->Unk7F22CF48(0, 1);
        m_pEmitter = TNULL;
    }
}

void TUnk7F1E37D8::Unk7F1E39DC(const TVector4 &a_rVec, TFLOAT a_fDeltaTime)
{
    if (m_iUnk34 == 0)
        return;

    if (m_iUnk34 == 1) {
        m_iUnk34 = 2;
        m_fUnk30 = 0.0f;
        m_vUnk10 = a_rVec;
        m_vUnk20 = TVector4::VEC_ZERO;
        Unk7F1E3D3C(a_rVec, 0.0f);
        return;
    }

    m_fUnk30 += a_fDeltaTime;
    TINT iSteps = TMath::FloorToInt(m_fUnk30 / m_fUnk38);
    for (TINT i = 1; i <= iSteps; i++) {
        TFLOAT fTime = (TFLOAT)i * m_fUnk38;
        TFLOAT fFraction = fTime / m_fUnk30;
        if (!(fFraction <= 1.0f))
            fFraction = 1.0f;

        TVector4 vLerp;
        vLerp.Lerp4(m_vUnk10, a_rVec, fFraction);
        TVector4 vPrevious;
        vPrevious = m_vUnk10 + m_vUnk20 * fTime;
        TVector4 vPosition;
        vPosition.Lerp4(vPrevious, vLerp, fFraction * 0.6f + 0.4f);
        Unk7F1E3D3C(vPosition, m_fUnk30 - fTime);

        if (iSteps == i) {
            m_vUnk20 = (vPosition - m_vUnk10) / fTime;
            m_vUnk10 = vPosition;
        }
    }
    m_fUnk30 -= (TFLOAT)iSteps * m_fUnk38;
}

// Adds the frame time to the age of a particle with a lifetime (not -1)
// that is still alive, and calls Unk7F22C33C once it runs out. An inline
// function: written out in Unk7F1E3D3C, the loads of the lifetime and of the
// -1.0f constant swap places. It can't be an AParticle member in AParticle.h:
// AParticle.cpp would then emit its -1.0f constant.
static inline void UpdateAge(AParticle *a_pParticle, TFLOAT a_fDeltaTime)
{
    if (a_pParticle->m_fLifeTime != -1.0f && !(a_pParticle->m_fAge >= a_pParticle->m_fLifeTime)) {
        a_pParticle->m_fAge += a_fDeltaTime;
        if (!(a_pParticle->m_fAge < a_pParticle->m_fLifeTime))
            a_pParticle->Unk7F22C33C();
    }
}

void TUnk7F1E37D8::Unk7F1E3D3C(const TVector4 &a_rPosition, TFLOAT a_fDeltaTime)
{
    if (m_pEmitter) {
        AParticle *pParticle = m_pEmitter->Unk7F233D80();
        if (pParticle) {
            pParticle->m_vUnk10 = a_rPosition;
            UpdateAge(pParticle, a_fDeltaTime);
            if (m_fUnk3C != -1.0f)
                pParticle->m_fUnk5C = TMath::Lerp(pParticle->m_fUnk5C, m_fUnk3C, TMath::Min(a_fDeltaTime * m_fUnk40, 1.0f));
        }
    }
}

template <>
AffectorVector::Iterator AffectorVector::Begin()
{
    return Iterator(0, this);
}

template <>
AffectorVector::Iterator AffectorVector::End()
{
    return Iterator(m_iNumElements, this);
}

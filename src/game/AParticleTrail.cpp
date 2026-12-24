// Unit 0x7F1E37D8-0x7F1E3E68: AParticleTrail (include/game/AParticleTrail.h),
// the particle trail AWalker keeps. Its .rodata starts with "bad_alloc",
// the "[ERROR]" text and the two TTexture strings, as in Unk7F1E34B0. The two T2Vector functions at the end are the
// instantiations for the particle type's list of affectors that it uses.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AParticleTrail.h"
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

AParticleTrail::AParticleTrail(const TPString8 &a_rName, TFLOAT a_fStep)
    : m_pEmitter(TNULL)
    , m_strName(a_rName)
{
    m_iState = 0;
    m_fTimeStep = a_fStep;
    m_fTargetScale = -1.0f;
}

void AParticleTrail::Start(const TVector4 &a_rVec)
{
    m_iState = 1;
    AParticleSystemGeneric *pSystem = AParticleManager::ms_pSingleton->StartEffect(m_strName, TVector4::VEC_ZERO, a_rVec, TTRUE);
    if (pSystem) {
        m_pEmitter = pSystem->GetEmitter(m_strName);
        m_pEmitter->m_pData->m_vVelocity = a_rVec;

        AffectorVector &rAffectors = m_pEmitter->m_pData->m_pType->m_oAffectors;
        for (AffectorVector::Iterator it = rAffectors.Begin(); it != rAffectors.End(); ++it) {
            const TClass *pScaleClass = &AParticleScale::ms_oClass;
            AParticleAffector *pAffector = it.Value();
            if (pAffector->GetClass()->IsA(pScaleClass)) {
                m_fTargetScale = static_cast<AParticleScale *>(pAffector)->m_fTargetSize;
                m_fScaleRate = static_cast<AParticleScale *>(pAffector)->m_fRate;
                return;
            }
        }
    }
}

void AParticleTrail::Stop()
{
    m_iState = 0;
    if (m_pEmitter) {
        m_pEmitter->m_pData->m_pSystem->StopEmitting(0, 1);
        m_pEmitter = TNULL;
    }
}

void AParticleTrail::Update(const TVector4 &a_rVec, TFLOAT a_fDeltaTime)
{
    if (m_iState == 0)
        return;

    if (m_iState == 1) {
        m_iState = 2;
        m_fUnusedTime = 0.0f;
        m_vLastPosition = a_rVec;
        m_vLastVelocity = TVector4::VEC_ZERO;
        EmitAt(a_rVec, 0.0f);
        return;
    }

    m_fUnusedTime += a_fDeltaTime;
    TINT iSteps = TMath::FloorToInt(m_fUnusedTime / m_fTimeStep);
    for (TINT i = 1; i <= iSteps; i++) {
        TFLOAT fTime = (TFLOAT)i * m_fTimeStep;
        TFLOAT fFraction = fTime / m_fUnusedTime;
        if (fFraction > 1.0f)
            fFraction = 1.0f;

        TVector4 vLerp;
        vLerp.Lerp4(m_vLastPosition, a_rVec, fFraction);
        TVector4 vPrevious;
        vPrevious = m_vLastPosition + m_vLastVelocity * fTime;
        TVector4 vPosition;
        vPosition.Lerp4(vPrevious, vLerp, fFraction * 0.6f + 0.4f);
        EmitAt(vPosition, m_fUnusedTime - fTime);

        if (iSteps == i) {
            m_vLastVelocity = (vPosition - m_vLastPosition) / fTime;
            m_vLastPosition = vPosition;
        }
    }
    m_fUnusedTime -= (TFLOAT)iSteps * m_fTimeStep;
}

// Adds the frame time to the age of a particle with a lifetime (not -1)
// that is still alive, and calls OnExpired once it runs out. An inline
// function: written out in EmitAt, the loads of the lifetime and of the
// -1.0f constant swap places. It can't be an AParticle member in AParticle.h:
// AParticle.cpp would then emit its -1.0f constant.
static inline void UpdateAge(AParticle *a_pParticle, TFLOAT a_fDeltaTime)
{
    if (a_pParticle->m_fLifeTime != -1.0f && a_pParticle->m_fAge < a_pParticle->m_fLifeTime) {
        a_pParticle->m_fAge += a_fDeltaTime;
        if (a_pParticle->m_fAge >= a_pParticle->m_fLifeTime)
            a_pParticle->OnExpired();
    }
}

void AParticleTrail::EmitAt(const TVector4 &a_rPosition, TFLOAT a_fDeltaTime)
{
    if (m_pEmitter) {
        AParticle *pParticle = m_pEmitter->EmitOne();
        if (pParticle) {
            pParticle->m_vPosition = a_rPosition;
            UpdateAge(pParticle, a_fDeltaTime);
            if (m_fTargetScale != -1.0f)
                pParticle->m_fSize = TMath::Lerp(pParticle->m_fSize, m_fTargetScale, TMath::Min(a_fDeltaTime * m_fScaleRate, 1.0f));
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

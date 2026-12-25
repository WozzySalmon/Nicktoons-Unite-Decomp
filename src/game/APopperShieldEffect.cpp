// Unit 0x7F1F4810-0x7F1F4EA0: APopperShieldEffect, the "fx_dpshieldimpact" effect of
// AShieldPopper (include/game/APopperShieldEffect.h): a burst of star particles.
#include <new>
// The original has TRenderName's "" and "[ERROR] ..." and the two HAL names
// from TTextureFactory.h after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ARandom.h"
#include "game/APopperShieldEffect.h"

extern void GetModelPosition(AModelInstance *a_pModel, TVector4 &a_rOut) __asm__("GetModelPosition__FP14AModelInstanceR8TVector4");

extern AParticleManager *g_pParticleManager __asm__("g_pParticleManager");

extern const TFLOAT g_fShieldForwardOffset __asm__("g_fShieldForwardOffset");

static TPString8Static s_strStarsShieldImpact = "stars_shield_impact";

APopperShieldEffect::APopperShieldEffect()
    : AShieldEffect(TString8("fx_dpshieldimpact", TNULL), 1.4f)
{
    m_fTimeLeft = 0.0f;
    m_pStarEmitter = TNULL;
}

APopperShieldEffect::~APopperShieldEffect()
{
    StopStars();
}

void APopperShieldEffect::Start(const TVector4 &a_rcPosition, TVector4 *a_pUnk, void *a_pUnk2)
{
    AShieldEffect::Start(a_rcPosition, a_pUnk, a_pUnk2);
    m_fTimeLeft = 3.0f;
    m_vBurstDirection = *a_pUnk - a_rcPosition;
    m_vBurstDirection.Normalise();
    m_vBurstDirection.w = 1.0f;
    m_fStarTime = 0.0f;
    void *pEffect = g_pParticleManager->StartEffect(s_strStarsShieldImpact.m_oString, TVector4::VEC_ZERO,
                                              TVector4::VEC_NEGY, TTRUE);
    if (pEffect)
        m_pStarEmitter = ((AParticleSystemGeneric *)pEffect)->GetEmitter(s_strStarsShieldImpact.m_oString);
}

void APopperShieldEffect::Stop()
{
    AShieldEffect::Stop();
    StopStars();
}

void APopperShieldEffect::StopStars()
{
    if (m_pStarEmitter) {
        m_pStarEmitter->m_pData->m_pSystem->StopEmitting(0, 1);
        m_pStarEmitter = TNULL;
    }
}

void APopperShieldEffect::Update(TFLOAT a_fDeltaTime)
{
    if (m_iRunning == 0)
        return;
    AShieldEffect::Update(a_fDeltaTime);
    m_fTimeLeft -= a_fDeltaTime;
    m_iRunning = m_fTimeLeft > 0.0f;
    if (m_iRunning == 0) {
        m_fTimeLeft = 0.0f;
        StopStars();
        return;
    }
    TFLOAT fInterval = 1.0f / (m_fTimeLeft * 3.3333335f);
    m_fStarTime += a_fDeltaTime;
    if (fInterval > m_fStarTime)
        return;
    do {
        m_fStarTime -= fInterval;
        if (m_pStarEmitter) {
            AParticle *pParticle = m_pStarEmitter->EmitOne();
            if (pParticle) {
                TVector4 vBase;
                GetModelPosition(m_refModel0, vBase);
                TRandom &rRandom = ARandom::GetSingleton()->m_oRandom;
                TFLOAT fX = rRandom.GetFloatMinMax(-0.5f, 0.5f);
                TFLOAT fY = rRandom.GetFloatMinMax(-0.5f, 0.5f);
                TFLOAT fZ = rRandom.GetFloatMinMax(-0.5f, 0.5f);
                TVector4 vDirection(fX, fY, fZ, 1.0f);
                vDirection.Add(m_vBurstDirection);
                vDirection.Normalise();
                TVector4 vOffset = vDirection * g_fShieldForwardOffset;
                pParticle->SetPosition(vBase + vOffset);
            }
        }
    } while (fInterval <= m_fStarTime);
}

void APopperShieldEffect::SetPosition(const TVector4 &a_rcPosition)
{
    AShieldEffect::SetPosition(a_rcPosition);
    TVector4 vBase;
    GetModelPosition(m_refModel0, vBase);
}

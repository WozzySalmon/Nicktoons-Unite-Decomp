// Unit 0x7F1F4810-0x7F1F4EA0: TUnk7F1F4810, the "fx_dpshieldimpact" effect of
// AShieldPopper (include/game/TUnk7F1F4810.h): a burst of star particles.
#include <new>
// The original has TRenderName's "" and "[ERROR] ..." and the two HAL names
// from TTextureFactory.h after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ARandom.h"
#include "game/TUnk7F1F4810.h"

extern void GetModelPosition(AModelInstance *a_pModel, TVector4 &a_rOut) __asm__("GetModelPosition__FP14AModelInstanceR8TVector4");

extern AParticleManager *lbl_80195DF0 __asm__("lbl_80195DF0");

extern const TFLOAT lbl_80198388 __asm__("lbl_80198388");

static TPString8Static s_strStarsShieldImpact = "stars_shield_impact";

TUnk7F1F4810::TUnk7F1F4810()
    : AShieldEffect(TString8("fx_dpshieldimpact", TNULL), 1.4f)
{
    m_fUnk40 = 0.0f;
    m_pUnk44 = TNULL;
}

TUnk7F1F4810::~TUnk7F1F4810()
{
    StopStars();
}

void TUnk7F1F4810::Start(const TVector4 &a_rcPosition, TVector4 *a_pUnk, void *a_pUnk2)
{
    AShieldEffect::Start(a_rcPosition, a_pUnk, a_pUnk2);
    m_fUnk40 = 3.0f;
    m_vUnk50 = *a_pUnk - a_rcPosition;
    m_vUnk50.Normalise();
    m_vUnk50.w = 1.0f;
    m_fUnk60 = 0.0f;
    void *pEffect = lbl_80195DF0->StartEffect(s_strStarsShieldImpact.m_oString, TVector4::VEC_ZERO,
                                              TVector4::VEC_NEGY, TTRUE);
    if (pEffect)
        m_pUnk44 = ((AParticleSystemGeneric *)pEffect)->GetEmitter(s_strStarsShieldImpact.m_oString);
}

void TUnk7F1F4810::Stop()
{
    AShieldEffect::Stop();
    StopStars();
}

void TUnk7F1F4810::StopStars()
{
    if (m_pUnk44) {
        m_pUnk44->m_pUnkC->m_pUnk0->StopEmitting(0, 1);
        m_pUnk44 = TNULL;
    }
}

void TUnk7F1F4810::Update(TFLOAT a_fDeltaTime)
{
    if (m_iUnk8 == 0)
        return;
    AShieldEffect::Update(a_fDeltaTime);
    m_fUnk40 -= a_fDeltaTime;
    m_iUnk8 = m_fUnk40 > 0.0f;
    if (m_iUnk8 == 0) {
        m_fUnk40 = 0.0f;
        StopStars();
        return;
    }
    TFLOAT fInterval = 1.0f / (m_fUnk40 * 3.3333335f);
    m_fUnk60 += a_fDeltaTime;
    if (fInterval > m_fUnk60)
        return;
    do {
        m_fUnk60 -= fInterval;
        if (m_pUnk44) {
            AParticle *pParticle = m_pUnk44->EmitOne();
            if (pParticle) {
                TVector4 vBase;
                GetModelPosition(m_refModel0, vBase);
                TRandom &rRandom = ARandom::GetSingleton()->m_oRandom;
                TFLOAT fX = rRandom.GetFloatMinMax(-0.5f, 0.5f);
                TFLOAT fY = rRandom.GetFloatMinMax(-0.5f, 0.5f);
                TFLOAT fZ = rRandom.GetFloatMinMax(-0.5f, 0.5f);
                TVector4 vDirection(fX, fY, fZ, 1.0f);
                vDirection.Add(m_vUnk50);
                vDirection.Normalise();
                TVector4 vOffset = vDirection * lbl_80198388;
                pParticle->SetPosition(vBase + vOffset);
            }
        }
    } while (fInterval <= m_fUnk60);
}

void TUnk7F1F4810::SetPosition(const TVector4 &a_rcPosition)
{
    AShieldEffect::SetPosition(a_rcPosition);
    TVector4 vBase;
    GetModelPosition(m_refModel0, vBase);
}

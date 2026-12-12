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

extern void Unk7F05BF24(AModelInstance *a_pModel, TVector4 &a_rOut) __asm__("fn_7F05BF24");

extern TUnk7F21D4E8 *lbl_80195DF0 __asm__("lbl_80195DF0");

extern const TFLOAT lbl_80198388 __asm__("lbl_80198388");

static TPString8Static s_strStarsShieldImpact = "stars_shield_impact";

TUnk7F1F4810::TUnk7F1F4810()
    : TUnk7F1ED53C(TString8("fx_dpshieldimpact", TNULL), 1.4f)
{
    m_fUnk40 = 0.0f;
    m_pUnk44 = TNULL;
}

TUnk7F1F4810::~TUnk7F1F4810()
{
    Unk7F1F4A20();
}

void TUnk7F1F4810::Unk7F1ED9E0(const TVector4 &a_rcPosition, TVector4 *a_pUnk, void *a_pUnk2)
{
    TUnk7F1ED53C::Unk7F1ED9E0(a_rcPosition, a_pUnk, a_pUnk2);
    m_fUnk40 = 3.0f;
    m_vUnk50 = *a_pUnk - a_rcPosition;
    m_vUnk50.Normalise();
    m_vUnk50.w = 1.0f;
    m_fUnk60 = 0.0f;
    void *pEffect = lbl_80195DF0->Unk7F21D4E8(s_strStarsShieldImpact.m_oString, TVector4::VEC_ZERO,
                                              TVector4::VEC_NEGY, TTRUE);
    if (pEffect)
        m_pUnk44 = ((AParticleSystemGeneric *)pEffect)->GetEmitter(s_strStarsShieldImpact.m_oString);
}

void TUnk7F1F4810::Unk7F1EDC80()
{
    TUnk7F1ED53C::Unk7F1EDC80();
    Unk7F1F4A20();
}

void TUnk7F1F4810::Unk7F1F4A20()
{
    if (m_pUnk44) {
        m_pUnk44->m_pUnkC->m_pUnk0->Unk7F22CF48(0, 1);
        m_pUnk44 = TNULL;
    }
}

void TUnk7F1F4810::Unk7F1EDCD8(TFLOAT a_fDeltaTime)
{
    if (m_iUnk8 == 0)
        return;
    TUnk7F1ED53C::Unk7F1EDCD8(a_fDeltaTime);
    m_fUnk40 -= a_fDeltaTime;
    m_iUnk8 = m_fUnk40 > 0.0f;
    if (m_iUnk8 == 0) {
        m_fUnk40 = 0.0f;
        Unk7F1F4A20();
        return;
    }
    TFLOAT fInterval = 1.0f / (m_fUnk40 * 3.3333335f);
    m_fUnk60 += a_fDeltaTime;
    if (fInterval > m_fUnk60)
        return;
    do {
        m_fUnk60 -= fInterval;
        if (m_pUnk44) {
            AParticle *pParticle = m_pUnk44->Unk7F233D80();
            if (pParticle) {
                TVector4 vBase;
                Unk7F05BF24(m_refModel0, vBase);
                TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
                TFLOAT fMinusX = -0.5f;
                TFLOAT fX = fMinusX + pRandom->GetFloat();
                TFLOAT fMinusY = -0.5f;
                TFLOAT fY = fMinusY + pRandom->GetFloat();
                const TFLOAT fMinusZ = -0.5f;
                TFLOAT fZ = fMinusZ + pRandom->GetFloat();
                TVector4 vDirection(fX, fY, fZ, 1.0f);
                vDirection.Add(m_vUnk50);
                vDirection.Normalise();
                TVector4 vOffset = vDirection * lbl_80198388;
                pParticle->m_vUnk10 = vBase + vOffset;
            }
        }
    } while (!(fInterval > m_fUnk60));
}

void TUnk7F1F4810::Unk7F1ED944(const TVector4 &a_rcPosition)
{
    TUnk7F1ED53C::Unk7F1ED944(a_rcPosition);
    TVector4 vBase;
    Unk7F05BF24(m_refModel0, vBase);
}

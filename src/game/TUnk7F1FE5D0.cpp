// Unit 0x7F1FE5D0-0x7F1FF8A8: TUnk7F1FE5D0.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/TUnk7F1FE5D0.h"
#include "game/TUnk7F1FFB9C.h"
#include "game/TUnk80195670.h"
#include "game/TUnk800B82B4.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AProjectileDebris.h"
#include "game/Unk7F1AA84C.h"

// Functions and data defined in other files (some still the original's
// code, so named by address).

void Unk7F0124B0(void *a_pOut, TINT a_i1, TINT a_i2, PPropertyValue *a_pValue) __asm__("fn_7F0124B0");

// The rats' shared particle emitter and how many rats use it.
extern AParticleEmitter *lbl_80195DB0 __asm__("lbl_80195DB0");

extern TINT lbl_80195DB4 __asm__("lbl_80195DB4");

// 2 pi, a constant in .sdata2 that several units read.
extern const TFLOAT lbl_801984D0;

// The name of the bubbles effect.
extern TPString8 lbl_80196E44;

// The name of the rats' shadow emitter.
extern TPString8 lbl_80196F40 __asm__("lbl_80196F40");

// The debris model names of each rat type (Unk7F1FF6C8 picks a row); the
// strings are in this file's .rodata.
TUnk800B82B4 lbl_800B82B4[2] = {
    { { "mechdebris_01", "mechdebris_02", "mechdebris_03", "mechdebris_04" } },
    { { "fx_iceshred", TNULL, TNULL, TNULL } },
};

TUnk7F1FE5D0::TUnk7F1FE5D0()
    : m_vec00(TVector4::VEC_ZERO)
{
    m_fUnkA0 = 0.0f;
    m_fUnkA8 = 10.0f;
    m_fUnkAC = 1.0f;
    m_pUnkA4 = TNULL;
    m_pUnkB0 = TNULL;
    m_aModels[0] = TNULL;
    m_aModels[1] = TNULL;
    m_aModels[2] = TNULL;
    m_oUnk30.Unk7F1E9388(1.0f);
}

TUnk7F1FE5D0::~TUnk7F1FE5D0()
{
    lbl_80195DB0 = TNULL;
    lbl_80195DB4 = 0;
    Unk7F1FEFFC();
}

void TUnk7F1FE5D0::Unk7F1FE8A4(const TVector4 &a_rPosition, const TPString8 &a_rName1, const TPString8 &a_rName2,
                                const TString8 &a_rModel1, const TString8 &a_rModel2, TINT a_iUnk,
                                const TVector4 &a_rColour, TFLOAT a_fUnk)
{
    m_pName1C = &a_rName1;
    m_pName20 = &a_rName2;
    m_iUnk24 = a_iUnk;

    if (!m_aModels[0] && a_rModel1.Length()) {
        m_aModels[0] = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(a_rModel1);
        m_aModels[0]->Unk7F05C808();
        m_aModels[0]->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_aModels[0]->m_uiUnk14 |= 0x10;
        m_aModels[0]->m_vUnk20 = TVector4(0.5f, 0.5f, 1.0f, 1.0f);
        m_aModels[0]->Unk7F05BEC0(a_rPosition);
        m_aModels[0]->Unk7F05C5A0(0.0f);
        m_aModels[0]->Unk7F05C010(1);
    }
    if (!m_aModels[1] && a_rModel2.Length()) {
        m_aModels[1] = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(a_rModel2);
        m_aModels[1]->Unk7F05C808();
        m_aModels[1]->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_aModels[1]->m_uiUnk14 |= 0x10;
        m_aModels[1]->Unk7F05BEC0(a_rPosition);
        m_aModels[1]->m_vUnk20 = TVector4(0.8f, 0.8f, 1.0f, 1.0f);
        m_aModels[1]->Unk7F05BEC0(a_rPosition);
        m_aModels[1]->Unk7F05C5A0(0.0f);
        m_aModels[1]->Unk7F05C010(1);
    }
    if (!m_aModels[2] && a_rModel2.Length()) {
        m_aModels[2] = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(a_rModel2);
        m_aModels[2]->Unk7F05C808();
        m_aModels[2]->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_aModels[2]->m_uiUnk14 |= 0x10;
        m_aModels[2]->Unk7F05BEC0(a_rPosition);
        m_aModels[2]->m_vUnk20 = TVector4(0.8f, 0.8f, 1.0f, 1.0f);
        m_aModels[2]->Unk7F05BEC0(a_rPosition);
        m_aModels[2]->Unk7F05C5A0(0.0f);
        m_aModels[2]->Unk7F05C010(1);
        m_aModels[2]->m_fUnk30 = lbl_801984D0;
    }

    // The rats share one emitter for their shadows.
    if (!lbl_80195DB0) {
        AParticleSystemGeneric *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
            lbl_80196F40, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (pEffect)
            lbl_80195DB0 = pEffect->GetEmitter(lbl_80196F40);
    }
    if (lbl_80195DB0) {
        lbl_80195DB4++;
        m_pUnkA4 = lbl_80195DB0->Unk7F233D80();
        if (m_pUnkA4) {
            m_pUnkA4->m_fUnk5C = a_fUnk * 0.5f;
            m_oUnk30.Unk7F1E8F50(m_pUnkA4);
        }
    }
    m_oUnk30.Unk7F1E8F20(25.0f, 0.0f, a_rColour);
    m_fUnkAC = a_fUnk;
    m_vec00 = a_rPosition;
    m_fUnkA0 = 0.0f;
    m_fUnkA8 = a_fUnk * 10.0f;
    m_oUnk30.Unk7F1E9388(1.0f);
    m_pUnkB0 = TNULL;
    Unk7F1FF6C8();
}

void TUnk7F1FE5D0::Unk7F1FEDB0(TFLOAT a_fDeltaTime)
{
    if (Unk7F1FEFCC() == TTRUE)
        return;

    if (m_pUnkB0) {
        m_vec00 = m_pUnkB0->Unk7F0847A8();
        if (m_aModels[0])
            m_aModels[0]->Unk7F05BEC0(m_vec00);
        if (m_aModels[1])
            m_aModels[1]->Unk7F05BEC0(m_vec00);
        if (m_aModels[2])
            m_aModels[2]->Unk7F05BEC0(m_vec00);
    }

    // The two effects start when the time passes 0.165 and 0.66 seconds.
    m_fUnkA0 += a_fDeltaTime;
    if (!(m_fUnkA0 - a_fDeltaTime >= 0.165f) && !(m_fUnkA0 < 0.165f) && m_pName1C)
        TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(*m_pName1C, m_vec00, TVector4::VEC_NEGY, TTRUE);
    if (!(m_fUnkA0 - a_fDeltaTime >= 0.66f) && !(m_fUnkA0 < 0.66f) && m_pName20)
        TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(*m_pName20, m_vec00, TVector4::VEC_NEGY, TTRUE);

    TUnk7F1E8F14 *pShadow = &m_oUnk30;
    TBOOL bActive = TTRUE;
    if (pShadow->m_pParticle == TNULL)
        bActive = TFALSE;
    if (bActive)
        pShadow->Unk7F1E907C(m_vec00, a_fDeltaTime);

    if (m_aModels[0])
        Unk7F1FF118();
    if (m_aModels[1])
        Unk7F1FF2BC();
    if (m_aModels[2])
        Unk7F1FF488();
    Unk7F1FF628(a_fDeltaTime);
}

void TUnk7F1FE5D0::Unk7F1FEF84()
{
    for (TINT i = 0; i < 3; i++) {
        if (m_aModels[i])
            m_aModels[i]->Unk7F05D8B4();
    }
}

TBOOL TUnk7F1FE5D0::Unk7F1FEFCC() const
{
    return m_aModels[0] == TNULL && m_aModels[1] == TNULL && m_aModels[2] == TNULL;
}

void TUnk7F1FE5D0::Unk7F1FEFFC()
{
    for (TINT i = 0; i < 3; i++) {
        if (m_aModels[i]) {
            AModelInstance *pModel = m_aModels[i];
            m_aModels[i] = TNULL;
            TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel);
        }
    }
    TUnk7F1E8F14 *pShadow = &m_oUnk30;
    TBOOL bActive = TTRUE;
    if (pShadow->m_pParticle == TNULL)
        bActive = TFALSE;
    if (bActive)
        pShadow->Unk7F1E8FDC();
    if (--lbl_80195DB4 == 0 && lbl_80195DB0) {
        lbl_80195DB0->m_pUnkC->m_pUnk0->Unk7F22CF78();
        lbl_80195DB0 = TNULL;
    }
    m_pUnkA4 = TNULL;
    m_pUnkB0 = TNULL;
}

void TUnk7F1FE5D0::Unk7F1FF110(void *a_pUnk)
{
    m_pUnkB0 = static_cast<ANTWorldEntity *>(a_pUnk);
}

// The first model's squash and stretch: it widens over 0.132 seconds, then
// over the next 0.33 seconds stretches and fades out.
void TUnk7F1FE5D0::Unk7F1FF118()
{
    TVector4 vScale(1.0f, 1.0f, 1.0f, 1.0f);
    TFLOAT fAlpha = 0.0f;
    if (!(m_fUnkA0 < 0.0f)) {
        if (!(m_fUnkA0 > 0.132f)) {
            TFLOAT fT = m_fUnkA0 * (1.0f / 0.132f);
            vScale.x = fT * (1.0f - 0.5f) + 0.5f;
            vScale.z = fT * (1.4f - 0.5f) + 0.5f;
        } else if (!(m_fUnkA0 > 0.462f)) {
            TFLOAT fT = (m_fUnkA0 - 0.132f) * (1.0f / 0.33f);
            vScale.x = fT * (2.5f - 1.0f) + 1.0f;
            vScale.z = fT * (1.8f - 1.4f) + 1.4f;
        } else {
            vScale.x = 2.5f;
            vScale.z = 1.8f;
        }
        if (!(m_fUnkA0 > 0.132f)) {
            fAlpha = 1.0f;
        } else if (m_fUnkA0 <= 0.462f) {
            fAlpha = 1.0f - (m_fUnkA0 - 0.132f) * (1.0f / 0.33f);
        } else {
            m_aModels[0]->Unk7F05C010(0);
            return;
        }

        vScale *= m_fUnkAC;
    }
    m_aModels[0]->Unk7F05C5A0(fAlpha);
    m_aModels[0]->m_vUnk20 = vScale;
}

// The second model: it appears at 0.165 seconds, grows until 0.33, then
// stretches and fades out until 0.825.
void TUnk7F1FE5D0::Unk7F1FF2BC()
{
    TVector4 vScale(1.0f, 1.0f, 1.0f, 1.0f);
    TFLOAT fAlpha = 0.0f;
    if (!(m_fUnkA0 < 0.165f)) {
        if (!(m_fUnkA0 > 0.33f)) {
            TFLOAT fT = (m_fUnkA0 - 0.165f) * (1.0f / (0.33f - 0.165f));
            vScale.x = fT * (1.05f - 0.8f) + 0.8f;
            vScale.z = fT * (0.975f - 0.8f) + 0.8f;
        } else if (!(m_fUnkA0 > 0.825f)) {
            TFLOAT fT = (m_fUnkA0 - 0.33f) * (1.0f / (0.825f - 0.33f));
            vScale.x = fT * (1.8f - 1.05f) + 1.05f;
            vScale.z = fT * (1.5f - 0.975f) + 0.975f;
        } else {
            vScale.x = 1.8f;
            vScale.z = 1.5f;
        }
        if (!(m_fUnkA0 > 0.33f)) {
            fAlpha = (m_fUnkA0 - 0.165f) * (1.0f / (0.33f - 0.165f));
        } else if (!(m_fUnkA0 <= 0.825f)) {
            m_aModels[1]->Unk7F05C010(0);
            return;
        } else {
            fAlpha = 1.0f - (m_fUnkA0 - 0.33f) * (1.0f / (0.825f - 0.33f));
        }
        vScale *= m_fUnkAC;
    }
    m_aModels[1]->Unk7F05C5A0(fAlpha);
    m_aModels[1]->m_vUnk20 = vScale;
}

// The third model: it appears at 0.33 seconds, grows until 0.495, keeps
// growing for a second while it fades out, then the rat is done.
void TUnk7F1FE5D0::Unk7F1FF488()
{
    TVector4 vScale(1.0f, 1.0f, 1.0f, 1.0f);
    TFLOAT fAlpha = 0.0f;
    if (!(m_fUnkA0 < 0.33f)) {
        if (!(m_fUnkA0 > 0.495f))
{
            TFLOAT fT = (m_fUnkA0 - 0.33f) / (0.495f - 0.33f);
            vScale.z = vScale.x = fT * (0.875f - 0.5f) + 0.5f;
        } else if (!(m_fUnkA0 > 1.495f))
            vScale.z = vScale.x = (m_fUnkA0 - 0.495f) * (2.0f - 0.875f) + 0.875f;
        else
            vScale.z = vScale.x = 2.0f;
        if (!(m_fUnkA0 > 0.495f)) {
            TFLOAT fT = (m_fUnkA0 - 0.33f) / (0.495f - 0.33f);
            fAlpha = fT * 0.8f;
        } else if (!(m_fUnkA0 <= 1.495f)) {
            m_aModels[2]->Unk7F05C010(0);
            Unk7F1FEFFC();
            return;
        } else {
            fAlpha = (m_fUnkA0 - 0.495f) * (0.0f - 0.8f) + 0.8f;
        }
        vScale *= m_fUnkAC;
    }
    m_aModels[2]->Unk7F05C5A0(fAlpha);
    m_aModels[2]->m_vUnk20 = vScale;
}

void TUnk7F1FE5D0::Unk7F1FF628(TFLOAT a_fDeltaTime)
{
    TFLOAT f = m_oUnk30.m_vColour.w;
    if (f == 0.0f)
        return;
    if (m_pUnkA4 != TNULL) {
        TFLOAT f2 = m_pUnkA4->m_fUnk5C;
        f2 += a_fDeltaTime * m_fUnkA8;
        if (!(f2 >= 0.0f))
            f2 = 0.0f;
        m_pUnkA4->m_fUnk5C = f2;
        TFLOAT fSpeed = m_fUnkAC * -10.0f;
    m_fUnkA8 += a_fDeltaTime * fSpeed;
    }
    f = f - a_fDeltaTime;
    if (!(f >= 0.0f))
        f = 0.0f;
    m_oUnk30.Unk7F1E9388( f);
}

// The debris's thrower set through an inline (its parameter keeps the 0 in
// a register across the loop). Not an AProjectileDebris member: that class
// has a vtable, so its unit would get an out-of-line copy the original
// doesn't have.
static inline void SetDebrisThrower(AProjectileDebris *a_pDebris, ANTWorldEntity *a_pThrower)
{
    a_pDebris->m_pUnk40 = a_pThrower;
}

// Throws ten pieces of debris of the prop's type from its position.
void TUnk7F1FE5D0::Unk7F1FF6C8()
{
    TINT iType = m_iUnk24;
    if (iType != -1) {
        TVector4 vPosition = m_vec00;
        TVector4 vVelocity = TVector4::VEC_ZERO;
        TVector4 vScale(1.5f, 1.5f, 1.5f, 1.0f);
        const TCHAR **ppNames = lbl_800B82B4[iType].m_apNames;
        TINT iName = 0;
        for (TINT i = 0; i < 10; i++) {
            // The returned vector's temporary is freed after this
            // statement, so oScale gets its stack slot.
            vVelocity = Unk7F1AAA8C(2, 3.0f, 6.0f, 4);
            TUnk7F16D7CC *pProjectile = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(7, vPosition, vVelocity);
            if (pProjectile) {
                TVector4 oScale = vScale;
                TVector4 oZero = TVector4::VEC_ZERO;
                AProjectileDebris *pDebris = (AProjectileDebris *)pProjectile;
                pDebris->Unk7F17AFBC(ppNames[iName], oScale, oZero);
                SetDebrisThrower(pDebris, TNULL);
                do {
                    iName++;
                    if (iName > 3)
                        iName = 0;
                } while (ppNames[iName] == TNULL);
            }
        }
    }
}

// A stand-in for a function the original linker removed: the -1.0f at the
// end of this file's .rodata is its constant.
static TFLOAT UnkStripped() TSTRIPPED;
static TFLOAT UnkStripped()
{
    return -1.0f;
}

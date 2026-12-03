// Unit 0x7F1E16F0-0x7F1E1E94: a projectile's shadow, TUnk7F1E16F0
// (include/game/TUnk7F1E16F0.h).

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "game/TUnk7F1E16F0.h"
#include "game/AProjectile.h"
#include "game/AParticle.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk7F063540.h"

extern const TFLOAT lbl_801984CC;
extern const TFLOAT lbl_801984C8;
TFLOAT Unk7F311380(TFLOAT a_fValue) __asm__("fn_7F311380");

// The pooled name of the shadows' particle system and emitter
// (game/Unk7F045B60.cpp).
extern TPString8 lbl_8019706C;

// The emitter all shadows share and the number of shadows using it.
AParticleEmitter *lbl_80195D68 = TNULL;
TINT lbl_80195D6C = 0;

// 50 degrees in radians: evaluated by the unit's static initialiser.
static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.0174532942f; }
static TFLOAT s_fShadowMaxTilt = DegreesToRadians(50.0f);

TUnk7F1E16F0::TUnk7F1E16F0(AProjectile *a_pOwner, TUINT32 a_uiColour, TFLOAT a_fScale)
{
    m_pUnk0 = a_pOwner;
    m_uiUnk4 = a_uiColour;
    m_pUnk8 = TNULL;
    m_fUnkC = a_fScale;
}

TUnk7F1E16F0::~TUnk7F1E16F0()
{
    lbl_80195D6C = 0;
    lbl_80195D68 = TNULL;
}

void TUnk7F1E16F0::Unk7F1E1740()
{
    lbl_80195D6C++;
    if (lbl_80195D68 == TNULL) {
        AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
            lbl_8019706C, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (pSystem)
            lbl_80195D68 = pSystem->Unk7F22CE88(lbl_8019706C);
    }

    if (lbl_80195D68) {
        m_pUnk8 = lbl_80195D68->Unk7F233D80();
        if (m_pUnk8) {
            TVector4 vPosition = m_pUnk0->m_vUnk10;
            vPosition.y += -0.02f;
            m_pUnk8->m_vUnk10 = vPosition;
            Unk7F1E1CBC(0.0f);
        } else {
            lbl_80195D6C--;
            Unk7F1E187C();
        }
    } else {
        lbl_80195D6C--;
        Unk7F1E187C();
    }
}

void TUnk7F1E16F0::Unk7F1E187C()
{
    if (m_pUnk8) {
        lbl_80195D6C--;
        m_pUnk8->Reset();
        m_pUnk8 = TNULL;
    }
    if (lbl_80195D6C == 0 && lbl_80195D68) {
        lbl_80195D68->m_pUnkC->m_pUnk0->Unk7F22CF78();
        lbl_80195D68 = TNULL;
    }
}

void TUnk7F1E16F0::Unk7F1E18F0()
{
    Unk7F1E194C(TVector4::VEC_ZERO, m_pUnk0->Unk08() * m_fUnkC);
}

void TUnk7F1E16F0::Unk7F1E194C(const TVector4 &a_rOffset, TFLOAT a_fDistance)
{
    TBOOL bHasParticle = m_pUnk8 != TNULL;
    if (!bHasParticle)
        return;

    TFLOAT fHeight = m_pUnk0->Unk08();
    TFLOAT fAlpha = 0.0f;
    if (!(fHeight <= fAlpha)) {
        TVector4 vPosition = m_pUnk0->m_vUnk10;
        vPosition.x += a_rOffset.x;
        vPosition.y += a_rOffset.y;
        vPosition.z += a_rOffset.z;

        TUnk7F063540Hits oHits;
        TFLOAT fDistance = a_fDistance;
        oHits.m_iCount = 0;
        for (TINT j = 0; j < 0x100; j++) {
            TUnk7F0649Hit *pHitData = &oHits.m_aHits[j];
            pHitData->m_iUnk0 = 0;
            pHitData->m_iUnk4 = -1;
            pHitData->m_iUnk8 = -1;
            pHitData->m_fUnkC = -1.0f;
            pHitData->m_iUnk10 = 0;
        }
        TUnk7F0649Iterator oCur;
        TUnk7F0649Iterator oEnd;
        TUnk7F068444 *pHit = TUnk801958E8::ms_pSingleton->Unk7F063540(
            vPosition, TVector4::VEC_POSY, fDistance, &oHits, TNULL, TNULL, 1, -0xB1, 0x27);
        if (pHit != TNULL) {
            Unk7F0649E0(&oCur, &oHits);
            Unk7F0649F4(&oEnd, &oHits);
            TBOOL bHit = oCur.m_iUnk0 != oEnd.m_iUnk0 || oCur.m_pUnk4 != oEnd.m_pUnk4;
            if (bHit) {
                TVector4 vGround = vPosition + TVector4::VEC_POSY * fDistance;
                vGround.y += -0.02f;
                m_pUnk8->m_vUnk10 = vGround;
                TUnk7F0649Hit *pHitData = &((TUnk7F063540Hits *)oCur.m_pUnk4)->m_aHits[oCur.m_iUnk0];
                TVector4 vNormal = Unk7F067D3C(pHitData);
                TFLOAT fAngleX = Unk7F311380(-vNormal.z);
                TFLOAT fMaxTilt = s_fShadowMaxTilt;
                TFLOAT fNegTilt = -fMaxTilt;
                TMath::Clip(fAngleX, fNegTilt, fMaxTilt);
                TFLOAT fAngleZ = Unk7F311380(-vNormal.x);
                TMath::Clip(fAngleZ, fNegTilt, fMaxTilt);
                TFLOAT fX = -fAngleX - lbl_801984CC;
                TFLOAT fZ = -fAngleZ - lbl_801984C8;
                if (m_pUnk8->m_uiUnk68 & 1) {
                    m_pUnk8->m_vUnk40.z = fZ;
                } else if (!(m_pUnk8->m_uiUnk68 & 4)) {
                    m_pUnk8->m_vUnk40.x = fX;
                    m_pUnk8->m_vUnk40.y = 0.0f;
                    m_pUnk8->m_vUnk40.z = fZ;
                }
                m_pUnk8->m_fUnk5C = fHeight;
                fAlpha = 1.0f - fDistance / a_fDistance;
            }
        }
    }
    Unk7F1E1CBC(fAlpha);
}

void TUnk7F1E16F0::Unk7F1E1CBC(TFLOAT a_fAlpha)
{
    TFLOAT fScale = m_pUnk0->Unk09();
    TUINT32 uiColour = m_uiUnk4;
    TFLOAT fR = (TFLOAT)(TINT)(uiColour >> 24) * (1.0f / 255.0f);
    TFLOAT fG = (TFLOAT)(TINT)((uiColour >> 16) & 0xFF) * (1.0f / 255.0f);
    TFLOAT fB = (TFLOAT)(TINT)((uiColour >> 8) & 0xFF) * (1.0f / 255.0f);
    TFLOAT fA = a_fAlpha * fScale * (1.0f / 255.0f) * (TFLOAT)(TINT)(uiColour & 0xFF);
    m_pUnk8->m_uiColour = ((TINT)(fR * 255.0f) << 24) | ((TINT)(fG * 255.0f) << 16) |
                          ((TINT)(fB * 255.0f) << 8) | (TINT)(fA * 255.0f);
}

// Left out by the original linker: only its constant is left.
TSTRIPPED TFLOAT TUnk7F1E16F0_UnkStripped()
{
    return -1.0f;
}

// Unit 0x7F1E16F0-0x7F1E1E94: a projectile's shadow, AProjectileShadow
// (include/game/AProjectileShadow.h).

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "game/AProjectileShadow.h"
#include "game/AProjectile.h"
#include "game/AParticle.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionHitView.h"

extern const TFLOAT lbl_801984CC;
extern const TFLOAT lbl_801984C8;
TFLOAT Unk7F311380(TFLOAT a_fValue) __asm__("fn_7F311380");

// The pooled name of the shadows' particle system and emitter
// (game/APooledStrings.cpp).
extern TPString8 lbl_8019706C;

// The emitter all shadows share and the number of shadows using it.
AParticleEmitter *lbl_80195D68 = TNULL;
TINT lbl_80195D6C = 0;

// 50 degrees in radians: evaluated by the unit's static initialiser.
static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.0174532942f; }
static const TFLOAT s_fShadowMaxTilt = DegreesToRadians(50.0f);

AProjectileShadow::AProjectileShadow(AProjectile *a_pOwner, TUINT32 a_uiColour, TFLOAT a_fScale)
{
    m_pUnk0 = a_pOwner;
    m_uiUnk4 = a_uiColour;
    m_pUnk8 = TNULL;
    m_fUnkC = a_fScale;
}

AProjectileShadow::~AProjectileShadow()
{
    lbl_80195D6C = 0;
    lbl_80195D68 = TNULL;
}

void AProjectileShadow::Start()
{
    lbl_80195D6C++;
    if (lbl_80195D68 == TNULL) {
        AParticleSystemGeneric *pSystem = AParticleManager::ms_pSingleton->StartEffect(
            lbl_8019706C, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (pSystem)
            lbl_80195D68 = pSystem->GetEmitter(lbl_8019706C);
    }

    if (lbl_80195D68) {
        m_pUnk8 = lbl_80195D68->EmitOne();
        if (m_pUnk8) {
            TVector4 vPosition = m_pUnk0->m_vUnk10;
            vPosition.y += -0.02f;
            m_pUnk8->m_vUnk10 = vPosition;
            SetShadowAlpha(0.0f);
        } else {
            lbl_80195D6C--;
            Stop();
        }
    } else {
        lbl_80195D6C--;
        Stop();
    }
}

void AProjectileShadow::Stop()
{
    if (m_pUnk8) {
        lbl_80195D6C--;
        m_pUnk8->Reset();
        m_pUnk8 = TNULL;
    }
    if (lbl_80195D6C == 0 && lbl_80195D68) {
        lbl_80195D68->m_pUnkC->m_pSystem->Kill();
        lbl_80195D68 = TNULL;
    }
}

void AProjectileShadow::UpdateBelowOwner()
{
    UpdateAt(TVector4::VEC_ZERO, m_pUnk0->GetShadowHeight() * m_fUnkC);
}

void AProjectileShadow::UpdateAt(const TVector4 &a_rOffset, TFLOAT a_fDistance)
{
    TBOOL bHasParticle = m_pUnk8 != TNULL;
    if (!bHasParticle)
        return;

    TFLOAT fHeight = m_pUnk0->GetShadowHeight();
    TFLOAT fAlpha = 0.0f;
    if (fHeight > fAlpha) {
        TVector4 vPosition = m_pUnk0->m_vUnk10;
        vPosition += a_rOffset;

        // Declared before oHits: its stack store comes before the hits
        // constructor's loop in the original.
        TFLOAT fDistance = a_fDistance;
        ACollisionHitList oHits;
        ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRay(
            vPosition, TVector4::VEC_POSY, fDistance, &oHits, TNULL, TNULL, 1, -0xB1, 0x27);
        if (pHit != TNULL) {
            ACollisionHitListIterator oCur = oHits.Begin();
            ACollisionHitListIterator oEnd = oHits.End();
            TBOOL bHit = oCur.m_iIndex != oEnd.m_iIndex || oCur.m_pHits != oEnd.m_pHits;
            if (bHit) {
                TVector4 vGround = vPosition + TVector4::VEC_POSY * fDistance;
                vGround.y += -0.02f;
                m_pUnk8->SetUnk10(vGround);
                ACollisionHitRecord *pHitData = &oCur.m_pHits->m_aHits[oCur.m_iIndex];
                TVector4 vNormal = GetHitNormal(pHitData);
                TFLOAT fAngleX = Unk7F311380(-vNormal.z);
                TMath::Clip(fAngleX, -s_fShadowMaxTilt, s_fShadowMaxTilt);
                TFLOAT fAngleZ = Unk7F311380(-vNormal.x);
                TMath::Clip(fAngleZ, -s_fShadowMaxTilt, s_fShadowMaxTilt);
                m_pUnk8->SetAngles(-fAngleX - lbl_801984CC, 0.0f, -fAngleZ - lbl_801984C8);
                m_pUnk8->m_fUnk5C = fHeight;
                fAlpha = 1.0f - fDistance / a_fDistance;
            }
        }
    }
    SetShadowAlpha(fAlpha);
}

void AProjectileShadow::SetShadowAlpha(TFLOAT a_fAlpha)
{
    TFLOAT fScale = m_pUnk0->GetShadowScale();
    TUINT32 uiColour = m_uiUnk4;
    TINT iR = uiColour >> 24;
    TINT iG = (uiColour >> 16) & 0xFF;
    TINT iB = (uiColour >> 8) & 0xFF;
    TINT iA = uiColour & 0xFF;
    TFLOAT fR = iR / 255.0f;
    TFLOAT fG = iG / 255.0f;
    TFLOAT fB = iB / 255.0f;
    TFLOAT fA = a_fAlpha * fScale * (iA / 255.0f);
    m_pUnk8->m_uiColour = ((TINT)(fR * 255.0f) << 24) | ((TINT)(fG * 255.0f) << 16) |
                          ((TINT)(fB * 255.0f) << 8) | (TINT)(fA * 255.0f);
}

// Left out by the original linker: only its constant is left.
TSTRIPPED TFLOAT AProjectileShadow_UnkStripped()
{
    return -1.0f;
}

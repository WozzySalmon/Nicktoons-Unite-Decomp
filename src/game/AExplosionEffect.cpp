// Unit 0x7F1FE5D0-0x7F1FF8A8: AExplosionEffect.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AExplosionEffect.h"
#include "game/AWeatherManager.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/ADebrisModelNames.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AProjectileDebris.h"
#include "game/ARandomHelpers.h"

// Functions and data defined in other files (some still the original's
// code, so named by address).

void FormatTagsValue(void *a_pOut, TINT a_i1, TINT a_i2, PPropertyValue *a_pValue) __asm__("FormatTags__FPUsiiRC14PPropertyValue");

// The rats' shared particle emitter and how many rats use it.
extern AParticleEmitter *g_pExplosionGlowEmitter __asm__("g_pExplosionGlowEmitter");

extern TINT g_iNumExplosionEffects __asm__("g_iNumExplosionEffects");

// 2 pi, a constant in .sdata2 that several units read.
extern const TFLOAT g_fTwoPi;

// The name of the bubbles effect.
extern TPString8 g_strAmbientBubbles;

// The name of the rats' shadow emitter.
extern TPString8 g_strDropglowMegahealth __asm__("g_strDropglowMegahealth");

// The debris model names of each rat type (ThrowDebris picks a row); the
// strings are in this file's .rodata.
ADebrisModelNames g_aDebrisModelNames[2] = {
    { { "mechdebris_01", "mechdebris_02", "mechdebris_03", "mechdebris_04" } },
    { { "fx_iceshred", TNULL, TNULL, TNULL } },
};

AExplosionEffect::AExplosionEffect()
    : m_vPosition(TVector4::VEC_ZERO)
{
    m_fTime = 0.0f;
    m_fShadowSpeed = 10.0f;
    m_fScale = 1.0f;
    m_pShadowParticle = TNULL;
    m_pFollowed = TNULL;
    m_aModels[0] = TNULL;
    m_aModels[1] = TNULL;
    m_aModels[2] = TNULL;
    m_oShadow.SetAlpha(1.0f);
}

AExplosionEffect::~AExplosionEffect()
{
    g_pExplosionGlowEmitter = TNULL;
    g_iNumExplosionEffects = 0;
    Stop();
}

void AExplosionEffect::Start(const TVector4 &a_rPosition, const TPString8 &a_rName1, const TPString8 &a_rName2,
                                const TString8 &a_rModel1, const TString8 &a_rModel2, TINT a_iUnk,
                                const TVector4 &a_rColour, TFLOAT a_fUnk)
{
    m_pEffectName1 = &a_rName1;
    m_pEffectName2 = &a_rName2;
    m_iDebrisType = a_iUnk;

    if (!m_aModels[0] && a_rModel1.Length()) {
        m_aModels[0] = AModelManager::ms_pSingleton->CreateInstance(a_rModel1);
        m_aModels[0]->SetBlendModeAlpha();
        m_aModels[0]->SetMatrix(TMatrix44::IDENTITY);
        m_aModels[0]->m_iFlags |= 0x10;
        m_aModels[0]->m_vScale = TVector4(0.5f, 0.5f, 1.0f, 1.0f);
        m_aModels[0]->SetPosition(a_rPosition);
        m_aModels[0]->SetOpacity(0.0f);
        m_aModels[0]->SetVisible(1);
    }
    if (!m_aModels[1] && a_rModel2.Length()) {
        m_aModels[1] = AModelManager::ms_pSingleton->CreateInstance(a_rModel2);
        m_aModels[1]->SetBlendModeAlpha();
        m_aModels[1]->SetMatrix(TMatrix44::IDENTITY);
        m_aModels[1]->m_iFlags |= 0x10;
        m_aModels[1]->SetPosition(a_rPosition);
        m_aModels[1]->m_vScale = TVector4(0.8f, 0.8f, 1.0f, 1.0f);
        m_aModels[1]->SetPosition(a_rPosition);
        m_aModels[1]->SetOpacity(0.0f);
        m_aModels[1]->SetVisible(1);
    }
    if (!m_aModels[2] && a_rModel2.Length()) {
        m_aModels[2] = AModelManager::ms_pSingleton->CreateInstance(a_rModel2);
        m_aModels[2]->SetBlendModeAlpha();
        m_aModels[2]->SetMatrix(TMatrix44::IDENTITY);
        m_aModels[2]->m_iFlags |= 0x10;
        m_aModels[2]->SetPosition(a_rPosition);
        m_aModels[2]->m_vScale = TVector4(0.8f, 0.8f, 1.0f, 1.0f);
        m_aModels[2]->SetPosition(a_rPosition);
        m_aModels[2]->SetOpacity(0.0f);
        m_aModels[2]->SetVisible(1);
        m_aModels[2]->m_fTurn = g_fTwoPi;
    }

    // The rats share one emitter for their shadows.
    if (!g_pExplosionGlowEmitter) {
        AParticleSystemGeneric *pEffect = AParticleManager::ms_pSingleton->StartEffect(
            g_strDropglowMegahealth, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (pEffect)
            g_pExplosionGlowEmitter = pEffect->GetEmitter(g_strDropglowMegahealth);
    }
    if (g_pExplosionGlowEmitter) {
        g_iNumExplosionEffects++;
        m_pShadowParticle = g_pExplosionGlowEmitter->EmitOne();
        if (m_pShadowParticle) {
            m_pShadowParticle->m_fSize = a_fUnk * 0.5f;
            m_oShadow.SetParticle(m_pShadowParticle);
        }
    }
    m_oShadow.Init(25.0f, 0.0f, a_rColour);
    m_fScale = a_fUnk;
    m_vPosition = a_rPosition;
    m_fTime = 0.0f;
    m_fShadowSpeed = a_fUnk * 10.0f;
    m_oShadow.SetAlpha(1.0f);
    m_pFollowed = TNULL;
    ThrowDebris();
}

void AExplosionEffect::Update(TFLOAT a_fDeltaTime)
{
    if (IsDone() == TTRUE)
        return;

    if (m_pFollowed) {
        m_vPosition = m_pFollowed->GetCentre();
        if (m_aModels[0])
            m_aModels[0]->SetPosition(m_vPosition);
        if (m_aModels[1])
            m_aModels[1]->SetPosition(m_vPosition);
        if (m_aModels[2])
            m_aModels[2]->SetPosition(m_vPosition);
    }

    // The two effects start when the time passes 0.165 and 0.66 seconds.
    m_fTime += a_fDeltaTime;
    if (m_fTime - a_fDeltaTime < 0.165f && m_fTime >= 0.165f && m_pEffectName1)
        AParticleManager::ms_pSingleton->StartEffect(*m_pEffectName1, m_vPosition, TVector4::VEC_NEGY, TTRUE);
    if (m_fTime - a_fDeltaTime < 0.66f && m_fTime >= 0.66f && m_pEffectName2)
        AParticleManager::ms_pSingleton->StartEffect(*m_pEffectName2, m_vPosition, TVector4::VEC_NEGY, TTRUE);

    AGroundParticle *pShadow = &m_oShadow;
    TBOOL bActive = TTRUE;
    if (pShadow->m_pParticle == TNULL)
        bActive = TFALSE;
    if (bActive)
        pShadow->UpdateAt(m_vPosition, a_fDeltaTime);

    if (m_aModels[0])
        UpdateFlash();
    if (m_aModels[1])
        UpdateFireball();
    if (m_aModels[2])
        UpdateRing();
    UpdateShadow(a_fDeltaTime);
}

void AExplosionEffect::UpdateBillboards()
{
    for (TINT i = 0; i < 3; i++) {
        if (m_aModels[i])
            m_aModels[i]->UpdateBillboard();
    }
}

TBOOL AExplosionEffect::IsDone() const
{
    return m_aModels[0] == TNULL && m_aModels[1] == TNULL && m_aModels[2] == TNULL;
}

void AExplosionEffect::Stop()
{
    for (TINT i = 0; i < 3; i++) {
        if (m_aModels[i]) {
            AModelInstance *pModel = m_aModels[i];
            m_aModels[i] = TNULL;
            AModelManager::ms_pSingleton->DestroyInstance(pModel);
        }
    }
    AGroundParticle *pShadow = &m_oShadow;
    TBOOL bActive = TTRUE;
    if (pShadow->m_pParticle == TNULL)
        bActive = TFALSE;
    if (bActive)
        pShadow->ReleaseParticle();
    if (--g_iNumExplosionEffects == 0 && g_pExplosionGlowEmitter) {
        g_pExplosionGlowEmitter->m_pData->m_pSystem->Kill();
        g_pExplosionGlowEmitter = TNULL;
    }
    m_pShadowParticle = TNULL;
    m_pFollowed = TNULL;
}

void AExplosionEffect::SetFollowed(void *a_pUnk)
{
    m_pFollowed = static_cast<ANTWorldEntity *>(a_pUnk);
}

// The first model's squash and stretch: it widens over 0.132 seconds, then
// over the next 0.33 seconds stretches and fades out.
void AExplosionEffect::UpdateFlash()
{
    TVector4 vScale(1.0f, 1.0f, 1.0f, 1.0f);
    TFLOAT fAlpha = 0.0f;
    if (m_fTime >= 0.0f) {
        if (m_fTime <= 0.132f) {
            TFLOAT fT = m_fTime * (1.0f / 0.132f);
            vScale.x = fT * (1.0f - 0.5f) + 0.5f;
            vScale.z = fT * (1.4f - 0.5f) + 0.5f;
        } else if (m_fTime <= 0.462f) {
            TFLOAT fT = (m_fTime - 0.132f) * (1.0f / 0.33f);
            vScale.x = fT * (2.5f - 1.0f) + 1.0f;
            vScale.z = fT * (1.8f - 1.4f) + 1.4f;
        } else {
            vScale.x = 2.5f;
            vScale.z = 1.8f;
        }
        if (m_fTime <= 0.132f) {
            fAlpha = 1.0f;
        } else if (m_fTime <= 0.462f) {
            fAlpha = 1.0f - (m_fTime - 0.132f) * (1.0f / 0.33f);
        } else {
            m_aModels[0]->SetVisible(0);
            return;
        }

        vScale *= m_fScale;
    }
    m_aModels[0]->SetOpacity(fAlpha);
    m_aModels[0]->m_vScale = vScale;
}

// The second model: it appears at 0.165 seconds, grows until 0.33, then
// stretches and fades out until 0.825.
void AExplosionEffect::UpdateFireball()
{
    TVector4 vScale(1.0f, 1.0f, 1.0f, 1.0f);
    TFLOAT fAlpha = 0.0f;
    if (m_fTime >= 0.165f) {
        if (m_fTime <= 0.33f) {
            TFLOAT fT = (m_fTime - 0.165f) * (1.0f / (0.33f - 0.165f));
            vScale.x = fT * (1.05f - 0.8f) + 0.8f;
            vScale.z = fT * (0.975f - 0.8f) + 0.8f;
        } else if (m_fTime <= 0.825f) {
            TFLOAT fT = (m_fTime - 0.33f) * (1.0f / (0.825f - 0.33f));
            vScale.x = fT * (1.8f - 1.05f) + 1.05f;
            vScale.z = fT * (1.5f - 0.975f) + 0.975f;
        } else {
            vScale.x = 1.8f;
            vScale.z = 1.5f;
        }
        if (m_fTime <= 0.33f) {
            fAlpha = (m_fTime - 0.165f) * (1.0f / (0.33f - 0.165f));
        } else if (m_fTime > 0.825f) {
            m_aModels[1]->SetVisible(0);
            return;
        } else {
            fAlpha = 1.0f - (m_fTime - 0.33f) * (1.0f / (0.825f - 0.33f));
        }
        vScale *= m_fScale;
    }
    m_aModels[1]->SetOpacity(fAlpha);
    m_aModels[1]->m_vScale = vScale;
}

// The third model: it appears at 0.33 seconds, grows until 0.495, keeps
// growing for a second while it fades out, then the rat is done.
void AExplosionEffect::UpdateRing()
{
    TVector4 vScale(1.0f, 1.0f, 1.0f, 1.0f);
    TFLOAT fAlpha = 0.0f;
    if (m_fTime >= 0.33f) {
        if (m_fTime <= 0.495f)
{
            TFLOAT fT = (m_fTime - 0.33f) / (0.495f - 0.33f);
            vScale.z = vScale.x = fT * (0.875f - 0.5f) + 0.5f;
        } else if (m_fTime <= 1.495f)
            vScale.z = vScale.x = (m_fTime - 0.495f) * (2.0f - 0.875f) + 0.875f;
        else
            vScale.z = vScale.x = 2.0f;
        if (m_fTime <= 0.495f) {
            TFLOAT fT = (m_fTime - 0.33f) / (0.495f - 0.33f);
            fAlpha = fT * 0.8f;
        } else if (m_fTime > 1.495f) {
            m_aModels[2]->SetVisible(0);
            Stop();
            return;
        } else {
            fAlpha = (m_fTime - 0.495f) * (0.0f - 0.8f) + 0.8f;
        }
        vScale *= m_fScale;
    }
    m_aModels[2]->SetOpacity(fAlpha);
    m_aModels[2]->m_vScale = vScale;
}

void AExplosionEffect::UpdateShadow(TFLOAT a_fDeltaTime)
{
    TFLOAT f = m_oShadow.m_vColour.w;
    if (f == 0.0f)
        return;
    if (m_pShadowParticle != TNULL) {
        TFLOAT f2 = m_pShadowParticle->m_fSize;
        f2 += a_fDeltaTime * m_fShadowSpeed;
        if (f2 < 0.0f)
            f2 = 0.0f;
        m_pShadowParticle->m_fSize = f2;
        TFLOAT fSpeed = m_fScale * -10.0f;
    m_fShadowSpeed += a_fDeltaTime * fSpeed;
    }
    f = f - a_fDeltaTime;
    if (f < 0.0f)
        f = 0.0f;
    m_oShadow.SetAlpha( f);
}

// The debris's thrower set through an inline (its parameter keeps the 0 in
// a register across the loop). Not an AProjectileDebris member: that class
// has a vtable, so its unit would get an out-of-line copy the original
// doesn't have.
static inline void SetDebrisThrower(AProjectileDebris *a_pDebris, ANTWorldEntity *a_pThrower)
{
    a_pDebris->m_pThrower = a_pThrower;
}

// Throws ten pieces of debris of the prop's type from its position.
void AExplosionEffect::ThrowDebris()
{
    TINT iType = m_iDebrisType;
    if (iType != -1) {
        TVector4 vPosition = m_vPosition;
        TVector4 vVelocity = TVector4::VEC_ZERO;
        TVector4 vScale(1.5f, 1.5f, 1.5f, 1.0f);
        const TCHAR **ppNames = g_aDebrisModelNames[iType].m_apNames;
        TINT iName = 0;
        for (TINT i = 0; i < 10; i++) {
            // The returned vector's temporary is freed after this
            // statement, so oScale gets its stack slot.
            vVelocity = GetRandomThrowVelocity(2, 3.0f, 6.0f, 4);
            AProjectileShotView *pProjectile = AProjectileManager::ms_pSingleton->Fire(7, vPosition, vVelocity);
            if (pProjectile) {
                TVector4 oScale = vScale;
                TVector4 oZero = TVector4::VEC_ZERO;
                AProjectileDebris *pDebris = (AProjectileDebris *)pProjectile;
                pDebris->SetModel(ppNames[iName], oScale, oZero);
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

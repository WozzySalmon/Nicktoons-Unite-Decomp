// Unit 0x7F1FA970-0x7F1FB0D0 (was game/ACrystalFire.cpp): ACrystalFire
// (include/game/ACrystalFire.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/ACrystalFire.h"
#include "game/ARandom.h"
#include "game/AGameplayData.h"
#include "toshi/TMatrix44.h"

extern const TFLOAT g_fHalfPi __asm__("g_fHalfPi");
extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");
extern const TFLOAT g_fUnk0 __asm__("g_fCrystalMinScale");

TDEFINE_CLASS(ACrystalFire, ACrystal, 0x10000, 16);

ACrystalFire::ACrystalFire()
    : ACrystal()
{
    m_pParticle = 0;

    m_oGrowScale.AddKey(8.0f, 1.0f);
    m_oGrowScale.AddKey(-2.67f, 0.0f);
    m_oOpacity.AddKey(-0.4f, 0.9f);
    m_oOpacity.AddKey(-3.6f, 0.0f);
}

void ACrystalFire::LoadModel(const TString8 &a_rModelName)
{
    ACrystal::LoadModel(a_rModelName);
    SetHalfSize(TVector4(0.4f, 0.3f, 0.4f, 1.0f));
}

void ACrystalFire::Spawn(const TVector4 &a_rcVec, const TVector4 &a_rcDirection, const TVector4 &a_rcUp,
                               AParticle *a_pParticle)
{
    TVector4 vPosition(a_rcVec);
    TMatrix44 oTransform;

    vPosition.y += -0.02f;
    oTransform.GetTranslation() = vPosition;
    oTransform.LookAtDirection(a_rcDirection, a_rcUp);
    oTransform.RotateX2(-g_fHalfPi);

    SetMatrix(oTransform);
    StartGrowing();

    m_pParticle = a_pParticle;
    a_pParticle->m_vPosition = vPosition;
    m_oFireTransform.LookAtDirection(a_rcDirection, TVector4::VEC_POSX);
    const TFLOAT fTwoPi = g_fTwoPi;
    m_oFireTransform.RotateZ2(fTwoPi * ARandom::GetSingleton()->m_oRandom.GetFloat());
    m_oFireTransform.GetTranslation() = vPosition;
    m_pParticle->m_pMatrix = &m_oFireTransform;

    AEffectTuning *pUnk34 = AGameplayData::ms_pSingleton->m_pEffects;
    TFLOAT fMin = pUnk34->m_fCrystalFireMin;
    TFLOAT fMax = pUnk34->m_fCrystalFireMax;
    m_fScaleFactor = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
}

void ACrystalFire::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iActive) {
        AKeyframedValue *pUnk144 = &m_oOpacity;

        pUnk144->Update(a_fDeltaTime);
        TFLOAT fValue = pUnk144->m_fValue;
        if (fValue <= 0.0f) {
            m_iActive = 0;
            SetVisible(0);
            AParticle *pParticle = m_pParticle;
            pParticle->Reset();
            m_pParticle = 0;
        } else {
            m_oStaticMesh.m_fOpacity = fValue;
            AParticle *pParticle = m_pParticle;

            TUINT32 uiColour = pParticle->m_uiColour;
            TFLOAT fR = (TFLOAT)(TINT)(uiColour >> 24) * (1.0f / 255.0f);
            TFLOAT fG = (TFLOAT)(TINT)((uiColour >> 16) & 0xFF) * (1.0f / 255.0f);
            TFLOAT fB = (TFLOAT)(TINT)((uiColour >> 8) & 0xFF) * (1.0f / 255.0f);
            pParticle->m_uiColour = ((TINT)(fR * 255.0f) << 24) | ((TINT)(fG * 255.0f) << 16) |
                                    ((TINT)(fB * 255.0f) << 8) | (TINT)(fValue * 255.0f);

            AKeyframedValue *pUnk100 = &m_oGrowScale;
            pUnk100->Update(a_fDeltaTime);
            TFLOAT fColour = pUnk100->m_fValue * m_fScaleFactor;
            if (g_fUnk0 > fColour)
                fColour = g_fUnk0;
            m_oStaticMesh.m_vScale.Set(fColour, fColour, fColour, 1.0f);
            m_pParticle->m_fSize = fColour;
        }
        ANTWorldEntity::Tick(a_fDeltaTime);
    }
}

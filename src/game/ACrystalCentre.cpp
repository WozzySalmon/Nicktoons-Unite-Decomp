// Unit 0x7F1FA3A8-0x7F1FA970 (was game/ACrystalCentre.cpp): ACrystalCentre
// (include/game/ACrystalCentre.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/ACrystalCentre.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/ARandom.h"
#include "game/AParticle.h"
#include "toshi/TMath.h"

// Pooled string (a TPString8Initialiser table fills it in).
extern TPString8 g_strFreezeDecalCentre __asm__("g_strFreezeDecalCentre");
extern const TFLOAT g_fCrystalMinScale __asm__("g_fCrystalMinScale");
extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");

TDEFINE_CLASS(ACrystalCentre, ACrystalIce, 0x10000, 16);

// The two words are cleared together: the effect pointer is written first,
// then the timer (as in the original constructor).
static inline void ClearEffect(TINT &a_riTimer, AParticleEmitter *&a_rpEffect)
{
    a_riTimer = 0;
    a_rpEffect = TNULL;
}

ACrystalCentre::ACrystalCentre()
{
    ClearEffect(m_iEffectState, m_pEmitter);
}

void ACrystalCentre::LoadModelWithTime(const TString8 &a_rModelName, TFLOAT a_fTime)
{
    ACrystalIce::LoadModel(a_rModelName);
    m_fScaleFactor = a_fTime;
}

void ACrystalCentre::Spawn(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2)
{
    ACrystalIce::Spawn(a_rUnk1, a_rUnk2);

    AParticleSystemGeneric *pEffect = AParticleManager::ms_pSingleton->StartEffect(
        g_strFreezeDecalCentre, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
    if (pEffect != 0) {
        m_pEmitter = pEffect->GetEmitter(g_strFreezeDecalCentre);
        AParticle *pObj = m_pEmitter->EmitOne();
        if (pObj != 0) {
            TVector4 v = a_rUnk1;
            v.y += -0.02f;
            pObj->m_vPosition = v;

            m_mtx1A0.LookAtDirection(a_rUnk2, TVector4::VEC_POSX);
            TFLOAT fScale = g_fTwoPi;
            m_mtx1A0.RotateZ2(fScale * ARandom::GetSingleton()->m_oRandom.GetFloat());
            m_mtx1A0.SetTranslation(v);
            pObj->m_pMatrix = &m_mtx1A0;
        }
    }
    m_iEffectState = 1;
}

void ACrystalCentre::Hide()
{
    SetVisible(0);
    m_iActive = 0;
    m_iEffectState = 0;
    if (m_pEmitter != 0) {
        m_pEmitter->m_pData->m_pSystem->Kill();
        m_pEmitter = 0;
    }
}

void ACrystalCentre::Tick(TFLOAT a_fTime)
{
    if (m_iActive == 0)
        return;

    if (m_iEffectState == 2) {
        if (m_pEmitter != 0 && m_pEmitter->GetNumParticles() != 0)
            return;
        m_iActive = 0;
        m_iEffectState = 0;
        if (m_pEmitter != 0) {
            m_pEmitter->m_pData->m_pSystem->StopEmitting(0, 1);
            m_pEmitter = 0;
        }
        return;
    }

    AKeyframedValue *pObj144 = &m_oOpacity;
    pObj144->Update(a_fTime);
    TFLOAT fValue = pObj144->m_fValue;
    if (fValue <= 0.0f) {
        SetVisible(0);
        m_iEffectState = 2;
    } else {
        m_oStaticMesh.m_fOpacity = fValue;
        AKeyframedValue *pObj100 = &m_oGrowScale;
        pObj100->Update(a_fTime);
        TFLOAT fScaled = pObj100->m_fValue;
        TMath::Clip(fScaled, g_fCrystalMinScale, 1.0f);
        fScaled *= m_fScaleFactor;
        m_oStaticMesh.m_vScale.Set(fScaled, fScaled, fScaled, 1.0f);
    }
    ANTWorldEntity::Tick(a_fTime);
}

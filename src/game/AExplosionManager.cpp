// Unit 0x7F1FF8A8-0x7F1FFB9C: AExplosionManager.
#include <new>
#include "game/AAnimationBreakpointSound.h"
#include "game/AExplosionManager.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/ACounterHudElement.h"
#include "game/ASoundManager.h"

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

AExplosionManager::AExplosionManager()
{
    StopAll();
}

AExplosionEffect *AExplosionManager::StartExplosion(const TVector4 &a_rUnk1, const TPString8 &a_rUnk2,
                               const TPString8 &a_rUnk3, const TString8 &a_rUnk4,
                               const TString8 &a_rUnk5, TINT a_iUnk6,
                               const TVector4 &a_rUnk7, TINT a_iUnk8,
                               TFLOAT a_fUnk9)
{
    AFreeCamera *pCamera = ACameraManager::ms_pSingleton->GetCurrentCamera();
    if (pCamera == TNULL || !pCamera->IsPointInsideFrustum(a_rUnk1))
        return TNULL;

    AExplosionEffect *pFree = TNULL;
    for (TINT i = 0; i < 8; i++) {
        if (m_aRat[i].IsDone() && pFree == TNULL) {
            pFree = &m_aRat[i];
            break;
        }
    }
    if (pFree == TNULL)
        return TNULL;

    pFree->Start(a_rUnk1, a_rUnk2, a_rUnk3, a_rUnk4, a_rUnk5, a_iUnk6, a_rUnk7, a_fUnk9);
    if (a_iUnk8 == 1)
        ASoundManager::ms_pSingleton->PlayCue3D(0x11D, a_rUnk1.AsVector3(), -1.0f);
    return pFree;
}

void AExplosionManager::Update(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 8; i++) {
        if (m_aRat[i].IsDone() == 0)
            m_aRat[i].Update(a_fDeltaTime);
    }
}

void AExplosionManager::UpdateBillboards()
{
    for (TINT i = 0; i < 8; i++) {
        if (m_aRat[i].IsDone() == 0)
            m_aRat[i].UpdateBillboards();
    }
}

void AExplosionManager::StopAll()
{
    for (TINT i = 0; i < 8; i++) {
        if (m_aRat[i].IsDone() == 0)
            m_aRat[i].Stop();
    }
}

AExplosionManager::~AExplosionManager()
{
}

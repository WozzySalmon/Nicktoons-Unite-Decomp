// Unit 0x7F1FF8A8-0x7F1FFB9C: AExplosionManager.
#include <new>
#include "game/AAnimationBreakpointSound.h"
#include "game/AExplosionManager.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/ACounterHudElement.h"
#include "game/ASoundManager.h"
#include "game/ATextFormat.h"

template <> AExplosionManager *TSingleton<AExplosionManager>::ms_pSingleton = TNULL;

// Functions and data defined in other files.

AExplosionManager::AExplosionManager()
{
    StopAll();
}

AExplosionEffect *AExplosionManager::StartExplosion(const TVector4 &a_rPoint, const TPString8 &a_rName1,
                               const TPString8 &a_rName2, const TString8 &a_rModel1,
                               const TString8 &a_rModel2, TINT a_iDebrisType,
                               const TVector4 &a_rColour, TINT a_iUnk8,
                               TFLOAT a_fScale)
{
    AFreeCamera *pCamera = ACameraManager::ms_pSingleton->GetCurrentCamera();
    if (pCamera == TNULL || !pCamera->IsPointInsideFrustum(a_rPoint))
        return TNULL;

    AExplosionEffect *pFree = TNULL;
    for (TINT i = 0; i < 8; i++) {
        if (m_aEffects[i].IsDone() && pFree == TNULL) {
            pFree = &m_aEffects[i];
            break;
        }
    }
    if (pFree == TNULL)
        return TNULL;

    pFree->Start(a_rPoint, a_rName1, a_rName2, a_rModel1, a_rModel2, a_iDebrisType, a_rColour, a_fScale);
    if (a_iUnk8 == 1)
        ASoundManager::ms_pSingleton->PlayCue3D(0x11D, a_rPoint.AsVector3(), -1.0f);
    return pFree;
}

void AExplosionManager::Update(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 8; i++) {
        if (m_aEffects[i].IsDone() == 0)
            m_aEffects[i].Update(a_fDeltaTime);
    }
}

void AExplosionManager::UpdateBillboards()
{
    for (TINT i = 0; i < 8; i++) {
        if (m_aEffects[i].IsDone() == 0)
            m_aEffects[i].UpdateBillboards();
    }
}

void AExplosionManager::StopAll()
{
    for (TINT i = 0; i < 8; i++) {
        if (m_aEffects[i].IsDone() == 0)
            m_aEffects[i].Stop();
    }
}

AExplosionManager::~AExplosionManager()
{
}

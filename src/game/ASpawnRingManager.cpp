// Unit 0x7F1FE320-0x7F1FE5D0: ASpawnRingManager.
#include <new>
#include "game/AAnimationBreakpointSound.h"
#include "game/ASpawnRingManager.h"
#include "game/AExplosionEffect.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"

template <> ASpawnRingManager *TSingleton<ASpawnRingManager>::ms_pSingleton = TNULL;

ASpawnRingManager::ASpawnRingManager()
{
    ReleaseAll();
}

ASpawnRingEffect *ASpawnRingManager::Spawn(void *a_pPlayer)
{
    ANTWorldEntity *pPlayer = static_cast<ANTWorldEntity *>(a_pPlayer);
    AFreeCamera *pCamera = ACameraManager::ms_pSingleton->GetCurrentCamera();
    if (pCamera == TNULL || !pCamera->IsPointInsideFrustum(pPlayer->m_vTranslation))
        return TNULL;

    TINT iNumType2 = 0;
    TINT iNumType1 = 0;
    ASpawnRingEffect *pFree = TNULL;
    for (TINT i = 0; i < 10; i++) {
        ASpawnRingEffect *pRat = &m_aEffects[i];
        if (pRat->m_iInUse == 0) {
            if (pFree == TNULL)
                pFree = pRat;
        } else {
            if (pRat->m_iKind == 1)
                iNumType1++;
            if (pRat->m_iKind == 2)
                iNumType2++;
        }
    }
    if (pFree == TNULL)
        return TNULL;

    // Near the camera a type 2 rat, a little farther a type 1, with at
    // most two of each.
    TFLOAT fDistSq = TVector4::DistanceSq(pCamera->GetMatrix().GetTranslation(), pPlayer->m_vTranslation);
    TINT iType = 0;
    if (fDistSq < 100.0f) {
        if (iNumType2 <= 1)
            iType = 2;
        else if (iNumType1 <= 1)
            iType = 1;
    } else if (fDistSq < 625.0f) {
        if (iNumType1 <= 1)
            iType = 1;
    }
    pFree->Start(pPlayer, iType);
    return pFree;
}

void ASpawnRingManager::Update(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 10; i++) {
        ASpawnRingEffect *pRat = &m_aEffects[i];
        if (pRat->m_iInUse != 0)
            pRat->Update(a_fDeltaTime);
    }
}

void ASpawnRingManager::ReleaseAll()
{
    for (TINT i = 0; i < 10; i++) {
        ASpawnRingEffect *pRat = &m_aEffects[i];
        if (pRat->m_iInUse != 0)
            pRat->Stop(0);
    }
}

ASpawnRingManager::~ASpawnRingManager()
{
}

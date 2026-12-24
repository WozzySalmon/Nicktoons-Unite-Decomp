// Unit 0x7F1FE320-0x7F1FE5D0: TUnk7F1FE320.
#include <new>
#include "game/AAnimationBreakpointSound.h"
#include "game/TUnk7F1FE320.h"
#include "game/AExplosionEffect.h"
#include "game/TUnk80195670.h"

TUnk7F1FE320::TUnk7F1FE320()
{
    ReleaseAll();
}

ASpawnRingEffect *TUnk7F1FE320::Spawn(void *a_pPlayer)
{
    ANTWorldEntity *pPlayer = static_cast<ANTWorldEntity *>(a_pPlayer);
    AFreeCamera *pCamera = ACameraManager::ms_pSingleton->GetUnk4();
    if (pCamera == TNULL || !pCamera->IsPointInsideFrustum(pPlayer->m_vTranslation))
        return TNULL;

    TINT iNumType2 = 0;
    TINT iNumType1 = 0;
    ASpawnRingEffect *pFree = TNULL;
    for (TINT i = 0; i < 10; i++) {
        ASpawnRingEffect *pRat = &m_aRat[i];
        if (pRat->m_iUnk10 == 0) {
            if (pFree == TNULL)
                pFree = pRat;
        } else {
            if (pRat->m_iUnk94 == 1)
                iNumType1++;
            if (pRat->m_iUnk94 == 2)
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

void TUnk7F1FE320::Update(TFLOAT a_fUnk)
{
    for (TINT i = 0; i < 10; i++) {
        ASpawnRingEffect *pRat = &m_aRat[i];
        if (pRat->m_iUnk10 != 0)
            pRat->Update(a_fUnk);
    }
}

void TUnk7F1FE320::ReleaseAll()
{
    for (TINT i = 0; i < 10; i++) {
        ASpawnRingEffect *pRat = &m_aRat[i];
        if (pRat->m_iUnk10 != 0)
            pRat->Stop(0);
    }
}

TUnk7F1FE320::~TUnk7F1FE320()
{
}

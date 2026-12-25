// Unit 0x7F1E14E0-0x7F1E16F0: the water splashes, AWaterSplashManager
// (include/game/AWaterSplashManager.h).

#include <new>
#include "toshi/TMemory.h"
#include "game/AWaterSplashManager.h"
#include "game/ALevelWorld.h"

template <> AWaterSplashManager *TSingleton<AWaterSplashManager>::ms_pSingleton = TNULL;

AWaterSplashManager::AWaterSplashManager()
{
    AWaterSplash *pSplashes = m_aSplashes.GetArray();
    for (TINT i = 0; i <= 15; i++)
        pSplashes[i].Init(AWaterSplash::KIND_WATER);
    if (ALevelWorld::ms_pSingleton->m_oParams.m_bToxicWater) {
        for (TINT i = 0; i < NUM_PER_KIND; i++)
            pSplashes[NUM_PER_KIND + i].Init(AWaterSplash::KIND_TOXIC);
    }
}

void AWaterSplashManager::StartSplash(const TVector4 &a_rPosition, const TVector4 &a_rNormal, TINT a_iKind,
                               TFLOAT a_fScale)
{
    AWaterSplash *pSplash = GetFreeSplash(a_iKind);
    if (pSplash)
        pSplash->Start(a_rPosition, a_rNormal, a_fScale);
}

TFLOAT AWaterSplashManager::UnkStripped()
{
    return 0.0f;
}

void AWaterSplashManager::Update(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < NUM_SPLASHES; i++)
        m_aSplashes[i].Update(a_fDeltaTime);
}

AWaterSplash *AWaterSplashManager::GetFreeSplash(TINT a_iKind)
{
    for (TINT i = 0; i < NUM_PER_KIND; i++) {
        AWaterSplash *pSplash = &m_aSplashes[a_iKind * NUM_PER_KIND + i];
        if (pSplash->m_fTimer <= 0.0f)
            return pSplash;
    }
    return TNULL;
}

AWaterSplashManager::~AWaterSplashManager()
{
}

// Unit 0x7F1E14E0-0x7F1E16F0: the water splashes, TUnk80195D60
// (include/game/TUnk80195D60.h).

#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk80195D60.h"
#include "game/TUnk80195918.h"

template <> TUnk80195D60 *TSingleton<TUnk80195D60>::ms_pSingleton = TNULL;

TUnk80195D60::TUnk80195D60()
{
    TUnk7F1E0E88 *pSplashes = m_aSplashes.GetArray();
    for (TINT i = 0; i <= 15; i++)
        pSplashes[i].Init(TUnk7F1E0E88::KIND_WATER);
    if (TUnk80195918::ms_pSingleton->m_iUnk54) {
        for (TINT i = 0; i < NUM_PER_KIND; i++)
            pSplashes[NUM_PER_KIND + i].Init(TUnk7F1E0E88::KIND_TOXIC);
    }
}

void TUnk80195D60::StartSplash(const TVector4 &a_rPosition, const TVector4 &a_rNormal, TINT a_iKind,
                               TFLOAT a_fScale)
{
    TUnk7F1E0E88 *pSplash = GetFreeSplash(a_iKind);
    if (pSplash)
        pSplash->Start(a_rPosition, a_rNormal, a_fScale);
}

TFLOAT TUnk80195D60::UnkStripped()
{
    return 0.0f;
}

void TUnk80195D60::Update(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < NUM_SPLASHES; i++)
        m_aSplashes[i].Update(a_fDeltaTime);
}

TUnk7F1E0E88 *TUnk80195D60::GetFreeSplash(TINT a_iKind)
{
    for (TINT i = 0; i < NUM_PER_KIND; i++) {
        TUnk7F1E0E88 *pSplash = &m_aSplashes[a_iKind * NUM_PER_KIND + i];
        if (pSplash->m_fTimer <= 0.0f)
            return pSplash;
    }
    return TNULL;
}

TUnk80195D60::~TUnk80195D60()
{
}

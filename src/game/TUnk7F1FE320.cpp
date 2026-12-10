// Unit 0x7F1FE320-0x7F1FE5D0: TUnk7F1FE320.
#include <new>
#include "game/AAnimationBreakpointSound.h"
#include "game/TUnk7F1FE320.h"
#include "game/TUnk7F1FE5D0.h"
#include "game/TUnk80195670.h"

TUnk7F1FE320::TUnk7F1FE320()
{
    Unk7F1FE500();
}

TUnk7F1FD720 *TUnk7F1FE320::Unk7F1FE384(void *a_pPlayer)
{
    ANTWorldEntity *pPlayer = static_cast<ANTWorldEntity *>(a_pPlayer);
    AFreeCamera *pCamera = TUnk7F01FCE8::ms_pSingleton->GetUnk4();
    if (pCamera == TNULL || !pCamera->IsPointInsideFrustum(pPlayer->m_vTranslation))
        return TNULL;

    TINT iNumType2 = 0;
    TINT iNumType1 = 0;
    TUnk7F1FD720 *pFree = TNULL;
    for (TINT i = 0; i < 10; i++) {
        TUnk7F1FD720 *pRat = &m_aRat[i];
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
    if (!(fDistSq >= 100.0f)) {
        if (iNumType2 <= 1)
            iType = 2;
        else if (iNumType1 <= 1)
            iType = 1;
    } else if (!(fDistSq >= 625.0f)) {
        if (iNumType1 <= 1)
            iType = 1;
    }
    pFree->Unk7F1FD9D0(pPlayer, iType);
    return pFree;
}

void TUnk7F1FE320::Unk7F1FE4A4(TFLOAT a_fUnk)
{
    for (TINT i = 0; i < 10; i++) {
        TUnk7F1FD720 *pRat = &m_aRat[i];
        if (pRat->m_iUnk10 != 0)
            pRat->Unk7F1FDC24(a_fUnk);
    }
}

void TUnk7F1FE320::Unk7F1FE500()
{
    for (TINT i = 0; i < 10; i++) {
        TUnk7F1FD720 *pRat = &m_aRat[i];
        if (pRat->m_iUnk10 != 0)
            pRat->Unk7F1FDEA4(0);
    }
}

TUnk7F1FE320::~TUnk7F1FE320()
{
}

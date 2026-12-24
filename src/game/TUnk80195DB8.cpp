// Unit 0x7F1FF8A8-0x7F1FFB9C: TUnk80195DB8.
#include <new>
#include "game/AAnimationBreakpointSound.h"
#include "game/TUnk80195DB8.h"
#include "game/TUnk80195670.h"
#include "game/TUnk801959B8.h"
#include "game/ASoundManager.h"

// Functions and data defined in other files (some still the original's
// code, so named by address).

void Unk7F0124B0(void *a_pOut, TINT a_i1, TINT a_i2, PPropertyValue *a_pValue) __asm__("FormatTags__FPUsiiRC14PPropertyValue");

// The rats' shared particle emitter and how many rats use it.
extern AParticleEmitter *lbl_80195DB0 __asm__("lbl_80195DB0");

extern TINT lbl_80195DB4 __asm__("lbl_80195DB4");

// 2 pi, a constant in .sdata2 that several units read.
extern const TFLOAT lbl_801984D0;

// The name of the bubbles effect.
extern TPString8 lbl_80196E44;

// The name of the rats' shadow emitter.
extern TPString8 lbl_80196F40 __asm__("lbl_80196F40");

TUnk80195DB8::TUnk80195DB8()
{
    Unk7F1FFACC();
}

TUnk7F1FE5D0 *TUnk80195DB8::Unk7F1FF90C(const TVector4 &a_rUnk1, const TPString8 &a_rUnk2,
                               const TPString8 &a_rUnk3, const TString8 &a_rUnk4,
                               const TString8 &a_rUnk5, TINT a_iUnk6,
                               const TVector4 &a_rUnk7, TINT a_iUnk8,
                               TFLOAT a_fUnk9)
{
    AFreeCamera *pCamera = TUnk7F01FCE8::ms_pSingleton->GetUnk4();
    if (pCamera == TNULL || !pCamera->IsPointInsideFrustum(a_rUnk1))
        return TNULL;

    TUnk7F1FE5D0 *pFree = TNULL;
    for (TINT i = 0; i < 8; i++) {
        if (m_aRat[i].Unk7F1FEFCC() && pFree == TNULL) {
            pFree = &m_aRat[i];
            break;
        }
    }
    if (pFree == TNULL)
        return TNULL;

    pFree->Unk7F1FE8A4(a_rUnk1, a_rUnk2, a_rUnk3, a_rUnk4, a_rUnk5, a_iUnk6, a_rUnk7, a_fUnk9);
    if (a_iUnk8 == 1)
        ASoundManager::ms_pSingleton->Unk7F03CE84(0x11D, a_rUnk1.AsVector3(), -1.0f);
    return pFree;
}

void TUnk80195DB8::Unk7F1FFA1C(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 8; i++) {
        if (m_aRat[i].Unk7F1FEFCC() == 0)
            m_aRat[i].Unk7F1FEDB0(a_fDeltaTime);
    }
}

void TUnk80195DB8::Unk7F1FFA7C()
{
    for (TINT i = 0; i < 8; i++) {
        if (m_aRat[i].Unk7F1FEFCC() == 0)
            m_aRat[i].Unk7F1FEF84();
    }
}

void TUnk80195DB8::Unk7F1FFACC()
{
    for (TINT i = 0; i < 8; i++) {
        if (m_aRat[i].Unk7F1FEFCC() == 0)
            m_aRat[i].Unk7F1FEFFC();
    }
}

TUnk80195DB8::~TUnk80195DB8()
{
}

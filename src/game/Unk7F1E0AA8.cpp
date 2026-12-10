// Unit 0x7F1E0AA8-0x7F1E0E88: the ground shockwaves, TUnk80195D50
// (include/game/TUnk80195D50.h).

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/TUnk80195D50.h"
#include "game/ANTCharEntity.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "game/AAnimationBreakpointParticles.h"

// The pooled names of the three kinds of shockwave (game/Unk7F045B60.cpp).
extern TPString8 lbl_80197210; // "shockwave"
extern TPString8 lbl_80197214; // "shockwave_fleabot"
extern TPString8 lbl_80197218; // "shockwave_phase_sholdier"

template <> TUnk80195D50 *TSingleton<TUnk80195D50>::ms_pSingleton = TNULL;

TUnk80195D50::TUnk80195D50()
{
    for (TINT i = NUM_KINDS - 1; i >= 0; i--)
        m_apEmitters[i] = TNULL;
}

void TUnk80195D50::Unk7F1E0B30(ANTCharEntity *a_pEntity, TINT a_iUnk, TVector4 *a_pPos, TINT a_iKind,
                               TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4)
{
    if (m_apEmitters[a_iKind] == TNULL) {
        TPString8 aNames[NUM_KINDS] = { lbl_80197210, lbl_80197218, lbl_80197214 };
        AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
            aNames[a_iKind], TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (pSystem)
            m_apEmitters[a_iKind] = pSystem->GetEmitter(aNames[a_iKind]);
    }
    if (m_apEmitters[a_iKind] == TNULL)
        return;
    TUnk7F1DFF10 *pShot = GetFreeShot();
    if (pShot) {
        AParticle *pParticle = m_apEmitters[a_iKind]->Unk7F233D80();
        if (pParticle)
            pShot->Unk7F1E0024(a_pEntity, pParticle, a_iUnk, *a_pPos, (TINT)a_pEntity->Unk7F0803B8(), a_f1, a_f2, a_f3,
                               a_f4);
    }
}

void TUnk80195D50::Update(TFLOAT a_fDeltaTime)
{
    TBOOL bActive = TFALSE;
    for (TINT i = 0; i < NUM_SHOTS; i++) {
        if (m_aShots[i].Unk7F1E03A8(a_fDeltaTime))
            bActive = TTRUE;
    }
    if (!bActive) {
        for (TINT i = 0; i < NUM_KINDS; i++) {
            if (m_apEmitters[i]) {
                m_apEmitters[i]->m_pUnkC->m_pUnk0->Unk7F22CF78();
                m_apEmitters[i] = TNULL;
            }
        }
    }
}

TUnk7F1DFF10 *TUnk80195D50::GetFreeShot()
{
    TUnk7F1DFF10 *pShot = m_aShots.GetArray();
    for (TINT i = 0; i < NUM_SHOTS; i++, pShot++) {
        if (pShot->m_fUnk0C <= 0.0f)
            return pShot;
    }
    return TNULL;
}

// Left out by the original linker: only its constant is left.
TSTRIPPED TFLOAT TUnk80195D50_UnkStripped()
{
    return -1.0f;
}

TUnk80195D50::~TUnk80195D50()
{
}

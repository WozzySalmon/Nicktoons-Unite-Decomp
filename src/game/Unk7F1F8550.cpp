// Unit 0x7F1F8550-0x7F1F8870: TUnk80195D88 (include/game/TUnk80195D88.h), the
// manager of the eight entity-following effect particles.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/TUnk80195D88.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/TMemory.h"

extern TPString8 lbl_80197148 __asm__("lbl_80197148");

TUnk80195D88::TUnk80195D88()
    : TUnk80195D88Singleton(this)
    , m_pEmitter(TNULL)
{
}

TUnk80195D88::~TUnk80195D88()
{
}

TUnk7F1F8410 *TUnk80195D88::Unk7F1F85B4(ANTWorldEntity *a_pEntity, TFLOAT a_fValue)
{
    TUnk7F1F8380 *pFollower = Unk7F1F8804(a_pEntity);
    if (pFollower == TNULL) {
        pFollower = Unk7F1F87C4();
        if (pFollower != TNULL) {
            if (m_pEmitter == TNULL) {
                AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197148, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pSystem)
                    m_pEmitter = pSystem->Unk7F22CE88(lbl_80197148);
            }
            if (m_pEmitter != TNULL) {
                AParticle *pParticle = m_pEmitter->Unk7F233D80();
                if (pParticle) {
                    pParticle->m_fUnk5C = a_fValue;
                    pFollower->Unk7F1F8394(a_pEntity, pParticle);
                } else {
                    TINT iActive = 0;
                    for (TINT i = 0; i < 8; i++) {
                        TUnk7F1F8380 *pCheck = &m_aoFollowers[i];
                        if (pCheck->IsActive())
                            iActive++;
                    }
                    if (iActive == 0) {
                        m_pEmitter->m_pUnkC->m_pUnk0->Unk7F22CF78();
                        m_pEmitter = TNULL;
                    }
                }
            }
        }
    }
    return reinterpret_cast<TUnk7F1F8410 *>(pFollower);
}

void TUnk80195D88::Unk7F1F86D8()
{
    for (TINT i = 0; i < 8; i++)
        m_aoFollowers[i].Unk7F1F844C();
}

// NonMatching: the original reads the followers through an index and a
// separate pointer (lwzx plus one pointer for the call); every form tried
// gives a different pointer split (42 vs 43 instructions).
void TUnk80195D88::Unk7F1F8718(ANTWorldEntity *a_pEntity)
{
    if (m_pEmitter != TNULL) {
        TINT iActive = 0;
        TUnk7F1F8380 *pFollower = m_aoFollowers;
        for (TINT i = 0; i < 8; i++, pFollower++) {
            TUnk7F1F8380 *pCheck = &m_aoFollowers[i];
            if (pCheck->IsActive()) {
                if (a_pEntity == pCheck->m_pEntity)
                    pFollower->Unk7F1F8410();
                else
                    iActive++;
            }
        }
        if (iActive == 0) {
            m_pEmitter->m_pUnkC->m_pUnk0->Unk7F22CF78();
            m_pEmitter = TNULL;
        }
    }
}

TUnk7F1F8380 *TUnk80195D88::Unk7F1F87C4()
{
    TUnk7F1F8380 *pFollower = &m_aoFollowers[0];
    for (TINT i = 0; i < 8; i++) {
        TUnk7F1F8380 *pCheck = &m_aoFollowers[i];
        if (!pCheck->IsActive())
            return pFollower;
        pFollower++;
    }
    return TNULL;
}

TUnk7F1F8380 *TUnk80195D88::Unk7F1F8804(ANTWorldEntity *a_pEntity)
{
    for (TINT i = 0; i < 8; i++) {
        if (a_pEntity == m_aoFollowers[i].m_pEntity)
            return &m_aoFollowers[i];
    }
    return TNULL;
}

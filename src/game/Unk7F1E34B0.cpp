// Unit 0x7F1E34B0-0x7F1E37D8: TUnk7F1E34B0 (include/game/TUnk7F1E34B0.h), the
// dash effect of the Doomsday trooper. It owns the .ctors entry for the two
// colours at the end.
#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F1E34B0.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AParticle.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/TPString8.h"

extern TPString8 lbl_80196EC8;
extern TPString8 lbl_80196ECC;

// A colour from its channels, as 0xRRGGBBAA.
static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

// The scale of the two effects (in .sdata2).
extern const TFLOAT s_afScale[2] __asm__("lbl_801982FC");
const TFLOAT s_afScale[2] = { 2.5f, 0.9375f };

const TUINT32 g_uiUnk801974E4 __asm__("lbl_801974E4") = MakeColour(0xFF, 0xFF, 0xFF, 0x00);
const TUINT32 g_uiUnk801974E8 __asm__("lbl_801974E8") = MakeColour(0xFF, 0xFF, 0xFF, 0xFF);

TUnk7F1E34B0::TUnk7F1E34B0()
{
    m_iState = 0;
    m_fSize = 0.0f;
    for (TINT i = 0; i < 2; i++) {
        m_apSystems[i] = TNULL;
        m_apParticles[i] = TNULL;
    }
}

TUnk7F1E34B0::~TUnk7F1E34B0()
{
}

void TUnk7F1E34B0::Unk7F1E350C()
{
    m_iState = 1;
    m_fSize = 0.0f;
    for (TINT i = 0; i < 2; i++) {
        TPString8 oName = (i == 0) ? lbl_80196EC8 : lbl_80196ECC;
        m_apSystems[i] = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(oName, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (m_apSystems[i]) {
            m_apParticles[i] = m_apSystems[i]->Unk7F22CE88(oName)->Unk7F233D80();
            if (m_apParticles[i]) {
                m_apParticles[i]->m_uiColour = g_uiUnk801974E8;
                m_apParticles[i]->m_fUnk5C = m_fSize * s_afScale[i];
            }
        }
    }
}

void TUnk7F1E34B0::Unk7F1E363C()
{
    if (m_iState == 1) {
        m_iState = 0;
        m_fSize = 0.0f;
        for (TINT i = 0; i < 2; i++) {
            if (m_apSystems[i]) {
                if (m_apParticles[i]) {
                    m_apParticles[i]->Reset();
                    m_apParticles[i] = TNULL;
                }
                m_apSystems[i]->Unk7F22CF78();
                m_apSystems[i] = TNULL;
            }
        }
    }
}

void TUnk7F1E34B0::Unk7F1E36CC(void *a_pUnk, TFLOAT a_fDeltaTime)
{
    if (m_iState != 0) {
        m_fSize += a_fDeltaTime * 0.65f;
        if (!(m_fSize <= 1.0f))
            m_fSize = 1.0f;
        for (TINT i = 0; i < 2; i++) {
            if (m_apParticles[i]) {
                m_apParticles[i]->m_fUnk5C = m_fSize * s_afScale[i];
                m_apParticles[i]->m_vUnk10 = *(TVector4 *)a_pUnk;
            }
        }
    }
}

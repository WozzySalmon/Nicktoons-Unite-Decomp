// Unit 0x7F1EA950-0x7F1EB0BC: the walker's chains, TUnk7F1EA950
// (include/game/TUnk7F1EA950.h).

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "toshi/TColor.h"
#include "game/TUnk7F1EA950.h"
#include "game/APlayerEntity.h"
#include "game/AParticle.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "game/AAnimationBreakpointParticles.h"

extern const TFLOAT g_fPi __asm__("lbl_801984C8");
extern const TFLOAT g_fHalfPi __asm__("lbl_801984CC");
extern const TFLOAT g_fTwoPi __asm__("lbl_801984D0");

// The pooled "walker_chains_explosion" and "walker_chains_orbit"
// (game/Unk7F045B60.cpp).
extern TPString8 lbl_801972CC;
extern TPString8 lbl_801972D0;

// The rings' spin directions and heights below the player's top. Class
// members: the original has them before the functions' constants, where
// GCC 2.95 puts a global (a file-static constant comes after them).
const TFLOAT TUnk7F1EA950::ms_afSpeeds[3] = { -1.0f, 1.0f, -1.0f };
const TFLOAT TUnk7F1EA950::ms_afHeights[3] = { -0.1f, -0.2f, 0.0f };

// The emitter all chains share and the number of chains using it.
AParticleEmitter *lbl_80195D80 = TNULL;
TINT lbl_80195D84 = 0;

// The rings' tilts: evaluated by the unit's static initialiser.
TFLOAT g_afChainTilts[3] = { -g_fPi * 0.125f, 0.0f, g_fPi * 0.125f };

static inline TMatrix44 Multiply(const TMatrix44 &a_rcLeft, const TMatrix44 &a_rcRight)
{
    TMatrix44 oResult;
    oResult.Multiply(a_rcLeft, a_rcRight);
    return oResult;
}

static inline void SetIdentity(TMatrix44 &a_rMatrix)
{
    a_rMatrix = TMatrix44::IDENTITY;
}

TUnk7F1EA950::TUnk7F1EA950()
    : m_pOwner(TNULL)
{
    m_iUnkF4 = 0;
    m_fTimer = -1.0f;
    m_fUnkFC = -1.0f;
    m_fUnk100 = -1.0f;
    for (TINT i = 0; i < 3; i++) {
        m_apChains[i] = TNULL;
        m_afAngle[i] = 0.0f;
    }
}

TUnk7F1EA950::~TUnk7F1EA950()
{
    lbl_80195D84 = 0;
    lbl_80195D80 = TNULL;
}

void TUnk7F1EA950::Unk7F1EA9E4(APlayerEntity *a_pOwner)
{
    m_pOwner = a_pOwner;
    m_iUnkF4 = 1;
    m_fTimer = 1.0f;
}

void TUnk7F1EA950::Unk7F1EAA00()
{
    if (m_iUnkF4 == 2)
        m_iUnkF4 = 3;
    m_fTimer = -0.1f;
    Unk7F1EAA50(0.0f);
}

void TUnk7F1EA950::Unk7F1EAA50(TFLOAT a_fDeltaTime)
{
    switch (m_iUnkF4) {
        case 1: {
            // DEADCODE: StartChains overwrites the timer, so this leaves no
            // instruction, but the function matches only with it. States 2 and
            // 3 start with the same line.
            m_fTimer -= a_fDeltaTime;
            StartChains(0.5f, ms_afSpeeds);
            lbl_80195D84++;
            if (lbl_80195D80 == TNULL) {
                AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                    lbl_801972D0, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pSystem)
                    lbl_80195D80 = pSystem->GetEmitter(lbl_801972D0);
            }
            if (lbl_80195D80 != TNULL) {
                for (TINT j = 0; j < 3; j++) {
                    m_apChains[j] = lbl_80195D80->Unk7F233D80();
                    if (m_apChains[j]) {
                        m_apChains[j]->m_pUnk6C = &m_aRings[j];
                        m_apChains[j]->m_uiColour = Unk7F211480Colour(1.0f, 1.0f, 1.0f, 0.0f);
                    }
                }
            }
            break;
        }
        case 2:
            Unk7F1EAD74(a_fDeltaTime);
            m_fTimer -= a_fDeltaTime;
            if (!(m_fTimer > 0.0f)) {
                m_iUnkF4 = 3;
                m_fTimer = 10.0f;
                for (TINT i = 0; i < 3; i++) {
                    if (m_apChains[i])
                        m_apChains[i]->m_uiColour = Unk7F211480Colour(1.0f, 1.0f, 1.0f, 1.0f);
                }
            } else {
                m_pOwner->Unk7F0A26D0(this);
                for (TINT i = 0; i < 3; i++) {
                    TFLOAT fFade = m_fTimer * 2.0f;
                    if (m_apChains[i])
                        m_apChains[i]->m_uiColour = Unk7F211480Colour(1.0f, 1.0f, 1.0f, 1.0f - fFade);
                }
            }
            break;
        case 3:
            m_fTimer -= a_fDeltaTime;
            if (!(m_fTimer > 0.0f)) {
                m_pOwner->Unk7F0A26D0(TNULL);
                m_pOwner = TNULL;
                m_iUnkF4 = 0;
                TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_801972CC, m_aRings[0].GetTranslation(), TVector4::VEC_NEGY, TTRUE);
                for (TINT i = 0; i < 3; i++) {
                    if (m_apChains[i]) {
                        m_apChains[i]->m_iUnk6C = 0;
                        m_apChains[i]->Reset();
                        m_apChains[i] = TNULL;
                    }
                }
                if (--lbl_80195D84 == 0 && lbl_80195D80) {
                    lbl_80195D80->m_pUnkC->m_pUnk0->Unk7F22CF78();
                    lbl_80195D80 = TNULL;
                }
            } else {
                if (m_pOwner->Unk7F084624() == 0x81 || m_pOwner->Unk7F084624() == 0xB)
                    m_fTimer = 0.0f;
                Unk7F1EAD74(a_fDeltaTime);
            }
            break;
    }
}

void TUnk7F1EA950::Unk7F1EAD74(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 3; i++) {
        TMatrix44 oSpin;
        SetIdentity(oSpin);
        m_afAngle[i] = m_afSpeed[i] * a_fDeltaTime + m_afAngle[i];
        if (!(g_fTwoPi > m_afAngle[i]))
            m_afAngle[i] -= g_fTwoPi;
        oSpin.Unk7F293218(g_afChainTilts[i]);
        oSpin.Unk7F2932B8(m_afAngle[i]);
        m_aRings[i] = Multiply(m_pOwner->Unk7F083F24(), oSpin);
        m_aRings[i].GetTranslation().y -= m_pOwner->Unk158() + ms_afHeights[i];
        m_aRings[i].Unk7F293218(g_fHalfPi);
        if (m_apChains[i])
            m_apChains[i]->m_vUnk10 = m_aRings[i].GetTranslation();
    }
}

void TUnk7F1EA950::Unk7F1EB01C()
{
    if (m_iUnkF4 == 3)
        m_fTimer -= 0.1f;
}

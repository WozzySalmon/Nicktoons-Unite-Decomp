// Unit 0x7F1EA950-0x7F1EB0BC: the walker's chains, AWalkerChains
// (include/game/AWalkerChains.h).

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "toshi/TColor.h"
#include "game/AWalkerChains.h"
#include "game/APlayerEntity.h"
#include "game/AParticle.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "game/AAnimationBreakpointParticles.h"

extern const TFLOAT g_fPi __asm__("g_fPi");
extern const TFLOAT g_fHalfPi __asm__("g_fHalfPi");
extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");

// The pooled "walker_chains_explosion" and "walker_chains_orbit"
// (game/APooledStrings.cpp).
extern TPString8 g_strWalkerChainsExplosion;
extern TPString8 g_strWalkerChainsOrbit;

// The rings' spin directions and heights below the player's top. Class
// members: the original has them before the functions' constants, where
// GCC 2.95 puts a global (a file-static constant comes after them).
const TFLOAT AWalkerChains::ms_afSpeeds[3] = { -1.0f, 1.0f, -1.0f };
const TFLOAT AWalkerChains::ms_afHeights[3] = { -0.1f, -0.2f, 0.0f };

// The emitter all chains share and the number of chains using it.
AParticleEmitter *g_pWalkerChainsEmitter = TNULL;
TINT g_iChainSoundCounter = 0;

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

AWalkerChains::AWalkerChains()
    : m_pOwner(TNULL)
{
    m_iChainState = 0;
    m_fTimer = -1.0f;
    m_fUnkFC = -1.0f;
    m_fUnk100 = -1.0f;
    for (TINT i = 0; i < 3; i++) {
        m_apChains[i] = TNULL;
        m_afAngle[i] = 0.0f;
    }
}

AWalkerChains::~AWalkerChains()
{
    g_iChainSoundCounter = 0;
    g_pWalkerChainsEmitter = TNULL;
}

void AWalkerChains::Catch(APlayerEntity *a_pOwner)
{
    m_pOwner = a_pOwner;
    m_iChainState = 1;
    m_fTimer = 1.0f;
}

void AWalkerChains::Break()
{
    if (m_iChainState == 2)
        m_iChainState = 3;
    m_fTimer = -0.1f;
    Update(0.0f);
}

void AWalkerChains::Update(TFLOAT a_fDeltaTime)
{
    switch (m_iChainState) {
        case 1: {
            // DEADCODE: StartChains overwrites the timer, so this leaves no
            // instruction, but the function matches only with it. States 2 and
            // 3 start with the same line.
            m_fTimer -= a_fDeltaTime;
            StartChains(0.5f, ms_afSpeeds);
            g_iChainSoundCounter++;
            if (g_pWalkerChainsEmitter == TNULL) {
                AParticleSystemGeneric *pSystem = AParticleManager::ms_pSingleton->StartEffect(
                    g_strWalkerChainsOrbit, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pSystem)
                    g_pWalkerChainsEmitter = pSystem->GetEmitter(g_strWalkerChainsOrbit);
            }
            if (g_pWalkerChainsEmitter != TNULL) {
                for (TINT j = 0; j < 3; j++) {
                    m_apChains[j] = g_pWalkerChainsEmitter->EmitOne();
                    if (m_apChains[j]) {
                        m_apChains[j]->m_pMatrix = &m_aRings[j];
                        m_apChains[j]->m_uiColour = Unk7F211480Colour(1.0f, 1.0f, 1.0f, 0.0f);
                    }
                }
            }
            break;
        }
        case 2:
            MoveParticles(a_fDeltaTime);
            m_fTimer -= a_fDeltaTime;
            if (m_fTimer <= 0.0f) {
                m_iChainState = 3;
                m_fTimer = 10.0f;
                for (TINT i = 0; i < 3; i++) {
                    if (m_apChains[i])
                        m_apChains[i]->m_uiColour = Unk7F211480Colour(1.0f, 1.0f, 1.0f, 1.0f);
                }
            } else {
                m_pOwner->SetChains(this);
                for (TINT i = 0; i < 3; i++) {
                    TFLOAT fFade = m_fTimer * 2.0f;
                    if (m_apChains[i])
                        m_apChains[i]->m_uiColour = Unk7F211480Colour(1.0f, 1.0f, 1.0f, 1.0f - fFade);
                }
            }
            break;
        case 3:
            m_fTimer -= a_fDeltaTime;
            if (m_fTimer <= 0.0f) {
                m_pOwner->SetChains(TNULL);
                m_pOwner = TNULL;
                m_iChainState = 0;
                AParticleManager::ms_pSingleton->StartEffect(g_strWalkerChainsExplosion, m_aRings[0].GetTranslation(), TVector4::VEC_NEGY, TTRUE);
                for (TINT i = 0; i < 3; i++) {
                    if (m_apChains[i]) {
                        m_apChains[i]->m_iUnk6C = 0;
                        m_apChains[i]->Reset();
                        m_apChains[i] = TNULL;
                    }
                }
                if (--g_iChainSoundCounter == 0 && g_pWalkerChainsEmitter) {
                    g_pWalkerChainsEmitter->m_pData->m_pSystem->Kill();
                    g_pWalkerChainsEmitter = TNULL;
                }
            } else {
                if (m_pOwner->GetState() == 0x81 || m_pOwner->GetState() == 0xB)
                    m_fTimer = 0.0f;
                MoveParticles(a_fDeltaTime);
            }
            break;
    }
}

void AWalkerChains::MoveParticles(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 3; i++) {
        TMatrix44 oSpin;
        SetIdentity(oSpin);
        m_afAngle[i] = m_afSpeed[i] * a_fDeltaTime + m_afAngle[i];
        if (g_fTwoPi <= m_afAngle[i])
            m_afAngle[i] -= g_fTwoPi;
        oSpin.RotateX2(g_afChainTilts[i]);
        oSpin.RotateY2(m_afAngle[i]);
        m_aRings[i] = Multiply(m_pOwner->GetTransform(), oSpin);
        m_aRings[i].GetTranslation().y -= m_pOwner->GetEffectHeight() + ms_afHeights[i];
        m_aRings[i].RotateX2(g_fHalfPi);
        if (m_apChains[i])
            m_apChains[i]->m_vPosition = m_aRings[i].GetTranslation();
    }
}

void AWalkerChains::Struggle()
{
    if (m_iChainState == 3)
        m_fTimer -= 0.1f;
}

// Unit 0x7F1E34B0-0x7F1E37D8: ADashEffect (include/game/ADashEffect.h), the
// dash effect of the Doomsday trooper. It owns the .ctors entry for the two
// colours at the end.
#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/ADashEffect.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AParticle.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/TPString8.h"

extern TPString8 g_strCharge1;
extern TPString8 g_strCharge2;

// A colour from its channels, as 0xRRGGBBAA.
static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

// The scale of the two effects (in .sdata2).
extern const TFLOAT s_afScale[2] __asm__("s_afScale");
const TFLOAT s_afScale[2] = { 2.5f, 0.9375f };

const TUINT32 g_uiDashClearColour __asm__("g_uiDashClearColour") = MakeColour(0xFF, 0xFF, 0xFF, 0x00);
const TUINT32 g_uiDashColour __asm__("g_uiDashColour") = MakeColour(0xFF, 0xFF, 0xFF, 0xFF);

ADashEffect::ADashEffect()
{
    m_iState = 0;
    m_fSize = 0.0f;
    for (TINT i = 0; i < 2; i++) {
        m_apSystems[i] = TNULL;
        m_apParticles[i] = TNULL;
    }
}

ADashEffect::~ADashEffect()
{
}

void ADashEffect::Start()
{
    m_iState = 1;
    m_fSize = 0.0f;
    for (TINT i = 0; i < 2; i++) {
        TPString8 oName = (i == 0) ? g_strCharge1 : g_strCharge2;
        m_apSystems[i] = AParticleManager::ms_pSingleton->StartEffect(oName, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (m_apSystems[i]) {
            m_apParticles[i] = m_apSystems[i]->GetEmitter(oName)->EmitOne();
            if (m_apParticles[i]) {
                m_apParticles[i]->m_uiColour = g_uiDashColour;
                m_apParticles[i]->m_fSize = m_fSize * s_afScale[i];
            }
        }
    }
}

void ADashEffect::Stop()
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
                m_apSystems[i]->Kill();
                m_apSystems[i] = TNULL;
            }
        }
    }
}

void ADashEffect::Update(void *a_pUnk, TFLOAT a_fDeltaTime)
{
    if (m_iState != 0) {
        m_fSize += a_fDeltaTime * 0.65f;
        if (m_fSize > 1.0f)
            m_fSize = 1.0f;
        for (TINT i = 0; i < 2; i++) {
            if (m_apParticles[i]) {
                m_apParticles[i]->m_fSize = m_fSize * s_afScale[i];
                m_apParticles[i]->m_vPosition = *(TVector4 *)a_pUnk;
            }
        }
    }
}

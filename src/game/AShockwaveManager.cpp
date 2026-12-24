// Unit 0x7F1E0AA8-0x7F1E0E88: the ground shockwaves, AShockwaveManager
// (include/game/AShockwaveManager.h).

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/AShockwaveManager.h"
#include "game/ANTCharEntity.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "game/AAnimationBreakpointParticles.h"

// The pooled names of the three kinds of shockwave (game/APooledStrings.cpp).
extern TPString8 g_strShockwave; // "shockwave"
extern TPString8 g_strShockwaveFleabot; // "shockwave_fleabot"
extern TPString8 g_strShockwavePhaseSholdier; // "shockwave_phase_sholdier"

template <> AShockwaveManager *TSingleton<AShockwaveManager>::ms_pSingleton = TNULL;

AShockwaveManager::AShockwaveManager()
{
    for (TINT i = NUM_KINDS - 1; i >= 0; i--)
        m_apEmitters[i] = TNULL;
}

void AShockwaveManager::StartShockwave(ANTCharEntity *a_pEntity, TINT a_iUnk, TVector4 *a_pPos, TINT a_iKind,
                               TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4)
{
    if (m_apEmitters[a_iKind] == TNULL) {
        TPString8 aNames[NUM_KINDS] = { g_strShockwave, g_strShockwavePhaseSholdier, g_strShockwaveFleabot };
        AParticleSystemGeneric *pSystem = AParticleManager::ms_pSingleton->StartEffect(
            aNames[a_iKind], TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (pSystem)
            m_apEmitters[a_iKind] = pSystem->GetEmitter(aNames[a_iKind]);
    }
    if (m_apEmitters[a_iKind] == TNULL)
        return;
    AShockwave *pShot = GetFreeShot();
    if (pShot) {
        AParticle *pParticle = m_apEmitters[a_iKind]->EmitOne();
        if (pParticle)
            pShot->Start(a_pEntity, pParticle, a_iUnk, *a_pPos, (TINT)a_pEntity->GetPhasedOut(), a_f1, a_f2, a_f3,
                               a_f4);
    }
}

void AShockwaveManager::Update(TFLOAT a_fDeltaTime)
{
    TBOOL bActive = TFALSE;
    for (TINT i = 0; i < NUM_SHOTS; i++) {
        if (m_aShots[i].Update(a_fDeltaTime))
            bActive = TTRUE;
    }
    if (!bActive) {
        for (TINT i = 0; i < NUM_KINDS; i++) {
            if (m_apEmitters[i]) {
                m_apEmitters[i]->m_pData->m_pSystem->Kill();
                m_apEmitters[i] = TNULL;
            }
        }
    }
}

AShockwave *AShockwaveManager::GetFreeShot()
{
    AShockwave *pShot = m_aShots.GetArray();
    for (TINT i = 0; i < NUM_SHOTS; i++, pShot++) {
        if (pShot->m_fTimeLeft <= 0.0f)
            return pShot;
    }
    return TNULL;
}

// Left out by the original linker: only its constant is left.
TSTRIPPED TFLOAT AShockwaveManager_UnkStripped()
{
    return -1.0f;
}

AShockwaveManager::~AShockwaveManager()
{
}

// Unit 0x7F026294-0x7F02633C: AParticleTargetOption, the emitter-position option of
// AAnimationBreakpointParticles (a file of its own: the original's
// _GLOBAL_.I/.D pair of the next file is named after its GetClass).
// No "bad_alloc": the original has no .rodata for this file.
#include "game/AAnimationBreakpointParticles.h"

// Pooled strings (a TPString8Initialiser table fills them in).
extern TPString8 g_strSyncToEmitterPos __asm__("g_strTarget");
extern TPString8 g_strThis __asm__("g_strThis");

AParticleTargetOption::AParticleTargetOption()
{
    m_strUnk04.m_oRef.m_pPtr = TNULL;
}

TBOOL AParticleTargetOption::Create(const PProperties *a_pProperties)
{
    m_pUnk00 = TNULL;
    TPString8 strValue;
    if (a_pProperties->GetOptionalPropertyValue(strValue, g_strSyncToEmitterPos) && strValue == g_strThis)
        m_pUnk00 = TNULL;
    return TTRUE;
}

AAnimatableObject *AParticleTargetOption::Unk7F026334(AAnimatableObject *a_pObject)
{
    return a_pObject;
}

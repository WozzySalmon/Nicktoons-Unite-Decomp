// Unit 0x7F230D0C-0x7F2312C4 (was game/AParticleEmitSphere.cpp): AParticleEmitSphere
// (include/game/AParticleEmitSphere.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AParticleEmitSphere.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/PPropertyReader.h"
#include "game/ARandom.h"

// Pooled strings (a TPString8Initialiser table fills them in).
extern TPString8 g_strRadius __asm__("g_strRadius");
extern TPString8 g_strInwardVelocity __asm__("g_strInwardVelocity");
extern TPString8 g_strInheritDir __asm__("g_strInheritDir");

TDEFINE_CLASS(AParticleEmitSphere, AParticleEmitStrategy, 0x10000, 4);

AParticleEmitSphere::AParticleEmitSphere()
    : m_fRadius(0.0f)
{
    m_uiFlags = 0;
}

void AParticleEmitSphere::LoadProperties(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
{
    a_pProperties->GetOptionalPropertyValue(m_fRadius, g_strRadius);

    TBOOL bInwardVelocity = 0;
    a_pProperties->GetOptionalPropertyBool(bInwardVelocity, g_strInwardVelocity);
    if (bInwardVelocity)
        m_uiFlags |= 1;

    TBOOL bInheritDir = 0;
    a_pProperties->GetOptionalPropertyBool(bInheritDir, g_strInheritDir);
    if (bInheritDir)
        m_uiFlags |= 2;
}

// Tests one bit of the emitter's flags (inlined, so the test is a TBOOL value).
static inline TBOOL IsFlagSet(TUINT8 a_uiFlags, TUINT8 a_uiFlag) { return (a_uiFlags & a_uiFlag) != 0; }

void AParticleEmitSphere::PickDirectionAndPosition(AParticleEmitter *a_pEmitter, TVector4 *a_pDirection, TVector4 *a_pPosition)
{
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;

    TVector4 vDirection;
    vDirection.x = pRandom->GetFloatMinMax(-1.0f, 1.0f);
    vDirection.y = pRandom->GetFloatMinMax(-1.0f, 1.0f);
    vDirection.z = pRandom->GetFloatMinMax(-1.0f, 1.0f);
    vDirection.w = 1.0f;
    vDirection.Normalise();

    TVector4 vOffset = vDirection;
    vOffset.Multiply(m_fRadius);

    *a_pPosition = a_pEmitter->m_pData->m_pSystem->m_vPosition + vOffset;

    if (IsFlagSet(m_uiFlags, 2) == TTRUE) {
        *a_pDirection = a_pEmitter->m_pData->m_vVelocity;
    } else {
        if (IsFlagSet(m_uiFlags, 1) == TTRUE) {
            a_pDirection->Negate3(vDirection);
        } else {
            *a_pDirection = vDirection;
        }
    }
}

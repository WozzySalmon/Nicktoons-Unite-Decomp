// Unit 0x7F22EBE8-0x7F22EFC8 (was game/Unk7F22EBE8.cpp): AParticleScale
// (include/game/AParticleScale.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "game/AParticleScale.h"
#include "game/AParticleTest.h"
#include "game/AParticle.h"
#include "toshi/PPropertyReader.h"

// Pooled strings (TPString8Initialiser tables fill them in).
extern TPString8 g_strInterpolateMode __asm__("lbl_80196CB0");
extern TPString8 g_strRate __asm__("lbl_80196D50");
extern TPString8 g_strTargetSize __asm__("lbl_80196DB8");

TDEFINE_CLASS(AParticleScale, AParticleAffector, 0x10000, 4);

AParticleScale::AParticleScale()
    : m_eMode(MODE_LERP)
{
}

void AParticleScale::Create(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
{
    AParticleAffector::Create(a_pProperties, a_pEmitterType);

    TPString8 strMode;
    m_eMode = MODE_LERP;

    if (a_pProperties->GetOptionalPropertyValue(strMode, g_strInterpolateMode) == TTRUE &&
        ((const TString8 *)strMode)->CompareNoCase("linear") == 0)
        m_eMode = MODE_LINEAR;

    a_pProperties->GetRequiredPropertyValue(m_fRate, g_strRate);
    a_pProperties->GetRequiredPropertyValue(m_fTargetSize, g_strTargetSize);
}

// The tests are written as !(a <= b) and !(a >= b): the original's
// compares (cror un, eq, lt or gt, then bso) jump on a <= b or a >= b, and
// a > b or a < b give ble or bge instead.
void AParticleScale::Apply(AParticle *a_pParticle, TFLOAT a_fDeltaTime)
{
    TFLOAT fScale = a_pParticle->m_fUnk5C;

    if (m_pTest && (m_pTest->Test(a_pParticle) != TTRUE || fScale == m_fTargetSize))
        return;

    if (m_eMode == MODE_LERP) {
        fScale = TMath::Lerp(fScale, m_fTargetSize, TMath::Min(a_fDeltaTime * m_fRate, 1.0f));
    } else {
        TFLOAT fStep = a_fDeltaTime * m_fRate;

        if (!(fScale <= m_fTargetSize)) {
            fScale -= fStep;
            if (!(fScale >= m_fTargetSize))
                fScale = m_fTargetSize;
        } else {
            fScale += fStep;
            if (!(fScale <= m_fTargetSize))
                fScale = m_fTargetSize;
        }
    }

    if (!(fScale >= 0.0f))
        fScale = 0.0f;

    a_pParticle->m_fUnk5C = fScale;
}

// Unit 0x7F22D41C-0x7F22D7C4 (was game/Unk7F22D41C.cpp): AParticleAlpha
// (include/game/AParticleAlpha.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AParticleAlpha.h"
#include "game/AParticleTest.h"
#include "game/AParticle.h"
#include "toshi/PPropertyReader.h"

// The emitter type (game/Unk7F231408.cpp, 0xF0 bytes), with only what the
// alpha uses: the low byte of a colour word at 0x74 (the alpha, as in
// AParticle).
class AParticleEmitterType {
public:
    TUINT8 m_aUnk00[0x77];
    TUINT8 m_uiAlpha; // 0x77
};

// Pooled strings (TPString8Initialiser tables fill them in).
extern TPString8 g_strAlpha __asm__("lbl_80196BA8");
extern TPString8 g_strInitAlpha __asm__("lbl_80196CA4");

TDEFINE_CLASS(AParticleAlpha, AParticleAffector, 0x10000, 4);

// One instruction differs: the original reads the low byte of iAlpha for
// m_uiInitAlpha straight from the stack (lbz r0, 0xb(r1)); here GCC reads
// it through the copy of &iAlpha it keeps in r4 for the next call
// (lbz r0, 0x3(r4)). See docs/prodg_notes.md for what was tried.
void AParticleAlpha::Create(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
{
    AParticleAffector::Create(a_pProperties, a_pEmitterType);

    TINT iAlpha;

    if (!a_pProperties->GetOptionalPropertyValue(iAlpha, g_strInitAlpha))
        iAlpha = m_pEmitterType->m_uiAlpha;
    else
        iAlpha = TFLOAT(iAlpha);

    m_uiInitAlpha = iAlpha;

    a_pProperties->GetRequiredPropertyValue(iAlpha, g_strAlpha);
    m_uiAlpha = iAlpha = TFLOAT(iAlpha);
}

void AParticleAlpha::Apply(AParticle *a_pParticle, TFLOAT a_fDeltaTime)
{
    if (m_pTest && !m_pTest->Test(a_pParticle))
        return;

    TFLOAT fFraction;

    if (!m_pTest)
        fFraction = 1.0f - a_pParticle->m_fAge / a_pParticle->m_fLifeTime;
    else
        fFraction = 1.0f - m_pTest->GetFraction(a_pParticle);

    TINT iScale = fFraction * 255.0f;
    a_pParticle->m_uiColour = (a_pParticle->m_uiColour & 0xFFFFFF00) | (m_uiAlpha + (((m_uiInitAlpha - m_uiAlpha) * iScale) >> 8));
}

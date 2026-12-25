// Unit 0x7F22DEA4-0x7F22E53C (was game/AParticleColour.cpp): AParticleColour
// (include/game/AParticleColour.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AParticleColour.h"
#include "game/AParticleTest.h"
#include "game/AParticle.h"
#include "toshi/PPropertyReader.h"
#include "game/AParticleEmitterType.h"

// Pooled string (a TPString8Initialiser table fills it in).
extern TPString8 g_strC0 __asm__("g_strColour");

TDEFINE_CLASS(AParticleColour, AParticleAffector, 0x10000, 4);

void AParticleColour::Create(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
{
    AParticleAffector::Create(a_pProperties, a_pEmitterType);

    PPropertyValueArray *pColour = a_pProperties->GetOptionalProperty(g_strC0, PPropertyValue::TYPE_ARRAY)->GetArray();

    m_iRed = pColour->GetValue(0)->GetInteger();
    m_iGreen = pColour->GetValue(1)->GetInteger();
    m_iBlue = pColour->GetValue(2)->GetInteger();
    m_iAlpha = pColour->GetValue(3)->GetInteger();

    m_iRed = TINT(TFLOAT(m_iRed));
    m_iGreen = TINT(TFLOAT(m_iGreen));
    m_iBlue = TINT(TFLOAT(m_iBlue));
    m_iAlpha = TINT(TFLOAT(m_iAlpha));

    m_uiBaseColour = (TUINT32(m_iRed) << 24) | (TUINT32(m_iGreen) << 16) | (TUINT32(m_iBlue) << 8) | TUINT32(m_iAlpha);
    m_uiColour = m_uiBaseColour;
}

void AParticleColour::Apply(AParticle *a_pParticle, TFLOAT a_fDeltaTime)
{
    if (a_pParticle->m_uiColour == m_uiColour) {
        return;
    }

    if (!m_pTest) {
        TINT iScale = TINT((1.0f - a_pParticle->m_fAge / a_pParticle->m_fLifeTime) * 255.0f);
        TUINT32 uiColour = m_pEmitterType->m_uiStartColour;

        TINT iR = (uiColour >> 24);
        TINT iG = ((uiColour >> 16) & 0xFF);
        TINT iB = ((uiColour >> 8) & 0xFF);
        TINT iA = (uiColour & 0xFF);

        TINT iNewR = m_iRed + ((iR - m_iRed) * iScale >> 8);
        TINT iNewG = m_iGreen + ((iG - m_iGreen) * iScale >> 8);
        TINT iNewB = m_iBlue + ((iB - m_iBlue) * iScale >> 8);
        TINT iNewA = m_iAlpha + ((iA - m_iAlpha) * iScale >> 8);

        a_pParticle->m_uiColour = (TUINT32(iNewR) << 24) | (TUINT32(iNewG) << 16) | (TUINT32(iNewB) << 8) | TUINT32(iNewA);
    } else if (m_pTest->Test(a_pParticle) == TTRUE) {
        TUINT32 uiColour = m_pEmitterType->m_uiStartColour;

        TINT iR = (uiColour >> 24);
        TINT iG = ((uiColour >> 16) & 0xFF);
        TINT iB = ((uiColour >> 8) & 0xFF);
        TINT iA = (uiColour & 0xFF);

        TINT iScale = TINT((1.0f - m_pTest->GetFraction(a_pParticle)) * 255.0f);

        TINT iNewR = m_iRed + ((iR - m_iRed) * iScale >> 8);
        TINT iNewG = m_iGreen + ((iG - m_iGreen) * iScale >> 8);
        TINT iNewB = m_iBlue + ((iB - m_iBlue) * iScale >> 8);
        TINT iNewA = m_iAlpha + ((iA - m_iAlpha) * iScale >> 8);

        a_pParticle->m_uiColour = (TUINT32(iNewR) << 24) | (TUINT32(iNewG) << 16) | (TUINT32(iNewB) << 8) | TUINT32(iNewA);
    }
}

// Tints the C0 colour's red, green and blue by a_uiColour's.
void AParticleColour::Tint(TUINT32 a_uiColour)
{
    TINT iArg0 = (a_uiColour >> 24);
    TINT iArg1 = ((a_uiColour >> 16) & 0xFF);
    TINT iArg2 = ((a_uiColour >> 8) & 0xFF);

    TUINT32 uiColour = m_uiBaseColour;
    TINT iUnk0 = (uiColour >> 24);
    TINT iUnk1 = ((uiColour >> 16) & 0xFF);
    TINT iUnk2 = ((uiColour >> 8) & 0xFF);

    TFLOAT fArg0 = TFLOAT(iArg0) * (1.0f / 255.0f);
    TFLOAT fArg1 = TFLOAT(iArg1) * (1.0f / 255.0f);
    TFLOAT fArg2 = TFLOAT(iArg2) * (1.0f / 255.0f);

    m_iRed = TINT(TFLOAT(iUnk0) * fArg0);
    m_iGreen = TINT(TFLOAT(iUnk1) * fArg1);
    m_iBlue = TINT(TFLOAT(iUnk2) * fArg2);

    m_uiColour = (TUINT32(m_iRed) << 24) | (TUINT32(m_iGreen) << 16) |
                         (TUINT32(m_iBlue) << 8) | m_iAlpha;
}

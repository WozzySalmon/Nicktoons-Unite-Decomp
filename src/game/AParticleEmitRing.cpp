// Unit 0x7F230704-0x7F230D0C (was game/AParticleEmitRing.cpp): AParticleEmitRing
// (include/game/AParticleEmitRing.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AParticleEmitRing.h"
#include "toshi/TMath.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/TMatrix44.h"
#include "toshi/PPropertyReader.h"
#include "game/ARandom.h"

// Pooled string (a TPString8Initialiser table fills it in).
extern TPString8 g_strRadius __asm__("g_strRadius");

// 2 * PI, in .sdata2.
extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");


TDEFINE_CLASS(AParticleEmitRing, AParticleEmitStrategy, 0x10000, 4);

void AParticleEmitRing::LoadProperties(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
{
    a_pProperties->GetRequiredPropertyValue(m_fRadius, g_strRadius);
}

void AParticleEmitRing::PickDirectionAndPosition(AParticleEmitter *a_pEmitter, TVector4 *a_pDirection, TVector4 *a_pPosition)
{
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    const TFLOAT fTwoPi = g_fTwoPi;
    TFLOAT fSin, fCos;
    TMath::SinCos(fTwoPi * pRandom->GetFloat(), fSin, fCos);

    TVector4 vDirection = a_pEmitter->m_pData->m_vVelocity;
    TMatrix44 oMatrix;
    if (TMath::Abs(TVector4::DotProduct3(vDirection, TVector4::VEC_NEGY)) > 0.9f)
        oMatrix.LookAtDirection(vDirection, TVector4::VEC_POSZ);
    else
        oMatrix.LookAtDirection(vDirection, TVector4::VEC_NEGY);

    TVector4 vY = oMatrix.AsBasisVector4(BASISVECTOR_UP);
    vY.Multiply(fCos);
    TVector4 vX = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
    vX.Multiply(fSin);
    vX.Add(vY);
    vX.Multiply(m_fRadius);
    TVector4 vPosition = a_pEmitter->m_pData->m_pSystem->m_vPosition + vX;
    *a_pPosition = vPosition;

    a_pDirection->x = pRandom->GetFloatMinMax(-1.0f, 1.0f);
    a_pDirection->y = pRandom->GetFloatMinMax(-1.0f, 1.0f);
    a_pDirection->z = pRandom->GetFloatMinMax(-1.0f, 1.0f);
    a_pDirection->w = 1.0f;
    a_pDirection->Normalise();
}

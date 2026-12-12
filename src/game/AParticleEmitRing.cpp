// Unit 0x7F230704-0x7F230D0C (was game/Unk7F230704.cpp): AParticleEmitRing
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
extern TPString8 g_strRadius __asm__("lbl_80196D4C");

// 2 * PI, in .sdata2.
extern const TFLOAT g_fTwoPi __asm__("lbl_801984D0");


TDEFINE_CLASS(AParticleEmitRing, AParticleEmitStrategy, 0x10000, 4);

void AParticleEmitRing::Unk4(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
{
    a_pProperties->GetRequiredPropertyValue(m_fRadius, g_strRadius);
}

void AParticleEmitRing::Unk5(AParticleEmitter *a_pEmitter, TVector4 *a_pDirection, TVector4 *a_pPosition)
{
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    const TFLOAT fTwoPi = g_fTwoPi;

    TFLOAT fSin, fCos;
    TMath::SinCos(fTwoPi * pRandom->GetFloat(), fSin, fCos);

    TVector4 vDirection = a_pEmitter->m_pUnkC->m_vUnk90;
    TMatrix44 oMatrix;
    if (! (__builtin_fabsf(vDirection.Unk7F299154(TVector4::VEC_NEGY)) <= 0.9f))
        oMatrix.Unk7F2933F8(vDirection, TVector4::VEC_POSZ);
    else
        oMatrix.Unk7F2933F8(vDirection, TVector4::VEC_NEGY);

    TVector4 vY;
    *(TVector4 *)&vY = *(TVector4 *)&oMatrix.m_f21;
    vY.Multiply(fCos);

    TVector4 vX;
    *(TVector4 *)&vX = *(TVector4 *)&oMatrix.m_f11;
    vX.Multiply(fSin);

    vX.x += vY.x;
    vX.y += vY.y;
    vX.z += vY.z;
    vX.Multiply(m_fRadius);

    TVector4 vPosition = vX;
    TVector4 vSum;
    vSum.x = a_pEmitter->m_pUnkC->m_pUnk0->m_vPosition.x + vPosition.x;
    vSum.y = a_pEmitter->m_pUnkC->m_pUnk0->m_vPosition.y + vPosition.y;
    vSum.z = a_pEmitter->m_pUnkC->m_pUnk0->m_vPosition.z + vPosition.z;
    vSum.w = a_pEmitter->m_pUnkC->m_pUnk0->m_vPosition.w;
    *a_pPosition = vSum;

    const TFLOAT fMinusOne = -1.0f;
    const TFLOAT fOne = 1.0f;
    a_pDirection->x = 2.0f * pRandom->GetFloat() + fMinusOne;
    a_pDirection->y = 2.0f * pRandom->GetFloat() + fMinusOne;
    a_pDirection->w = fOne;
    a_pDirection->z = 2.0f * pRandom->GetFloat() + fMinusOne;
    a_pDirection->Normalise();
}

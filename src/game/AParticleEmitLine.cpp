// Unit 0x7F22FFEC-0x7F230704 (was game/AParticleEmitLine.cpp): AParticleEmitLine
// (include/game/AParticleEmitLine.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "game/AParticleEmitLine.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/PPropertyReader.h"
#include "game/ARandom.h"
#include "toshi/TMatrix44.h"
#include "toshi/TQuaternion.h"

// Pooled strings (a TPString8Initialiser table fills them in).
extern TPString8 g_strWidth __asm__("g_strWidth");
extern TPString8 g_strHalfAngle __asm__("g_strHalfAngle");

extern const TFLOAT g_fHalfPi __asm__("g_fHalfPi");
// The vector the angle is measured against (an up vector kept in .bss).
extern TVector4 s_oCameraDirection __asm__("s_oCameraDirection");
extern TQuaternion g_oIdentityQuat __asm__("g_oIdentityQuat");

TDEFINE_CLASS(AParticleEmitLine, AParticleEmitStrategy, 0x10000, 4);

void AParticleEmitLine::LoadProperties(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
{
    a_pProperties->GetRequiredPropertyValue(m_fHalfWidth, g_strWidth);
    m_fHalfWidth = m_fHalfWidth * 0.5f;

    const PPropertyValue *pValue = a_pProperties->GetOptionalProperty(g_strHalfAngle, PPropertyValue::TYPE_ARRAY);
    PPropertyValueArray *pArray = pValue->GetArray();
    TFLOAT fFirst = pArray->GetValue(0)->GetFloat();
    TFLOAT fSecond = pArray->GetValue(1)->GetFloat();
    TFLOAT fAngle = fFirst * 0.01745329424738884f;
    m_fHalfAngleMin = fAngle;
    m_fHalfAngleMax = fSecond * 0.01745329424738884f;
    if (g_fHalfPi < fAngle)
        m_fHalfAngleMin = g_fHalfPi;
    if (g_fHalfPi < m_fHalfAngleMax)
        m_fHalfAngleMax = g_fHalfPi;
}

void AParticleEmitLine::PickDirectionAndPosition(AParticleEmitter *a_pEmitter, TVector4 *a_pDirection, TVector4 *a_pPosition)
{
    TVector4 vDirection = a_pEmitter->m_pData->m_vVelocity;
    vDirection.Negate3();

    TRandom &rRandom = ARandom::GetSingleton()->m_oRandom;
    TRandom *pRandom = &rRandom;
    TVector4 vResult = TVector4::VEC_ZERO;
    if (m_fHalfAngleMin == 0.0f && m_fHalfAngleMax == 0.0f) {
        vResult = vDirection;
    } else {
        TFLOAT fDot = TVector4::DotProduct3(vDirection, s_oCameraDirection);
        TMath::Clip(fDot, -1.0f, 1.0f);

        TVector4 vAxis;
        if (1.0f - TMath::Abs(fDot) < 0.001f) {
            vAxis = TVector4::VEC_POSX;
        } else {
            vAxis.CrossProduct(vDirection, s_oCameraDirection);
            vAxis.Normalise();
        }

        TFLOAT fMinAngle = m_fHalfAngleMin;
        TFLOAT fMaxAngle = m_fHalfAngleMax;
        TFLOAT fAngle;
        if (fMinAngle == fMaxAngle)
            fAngle = fMinAngle;
        else
            fAngle = fMinAngle + (fMaxAngle - fMinAngle) * pRandom->GetFloat();
        if (pRandom->GetInt(2) == 0)
            fAngle = -fAngle;

        TQuaternion qRotation = g_oIdentityQuat;
        qRotation.RotateAroundAxis(*(const TVector3 *)&vAxis, fAngle);
        TQuaternion::RotateVector(vResult, qRotation, vDirection);
    }

    *a_pDirection = vResult;

    TFLOAT fDotY = TMath::Abs(TVector4::DotProduct3(*a_pDirection, TVector4::VEC_NEGY));

    TMatrix44 mMatrix;
    if (fDotY > 0.9f)
        mMatrix.LookAtDirection(*a_pDirection, TVector4::VEC_POSZ);
    else
        mMatrix.LookAtDirection(*a_pDirection, TVector4::VEC_NEGY);

    TVector4 vLineDirection = mMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
    const TVector4 &rOrigin = a_pEmitter->m_pData->m_pSystem->m_vPosition;
    TVector4 vPosition = rOrigin + vLineDirection * pRandom->GetFloatMinMax(-m_fHalfWidth, m_fHalfWidth);
    *a_pPosition = vPosition;
}

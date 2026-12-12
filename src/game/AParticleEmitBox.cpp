// Unit 0x7F22EFC8-0x7F22F9FC (was game/Unk7F22EFC8.cpp): AParticleEmitBox
// (include/game/AParticleEmitBox.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AParticleEmitBox.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/PPropertyReader.h"
#include "game/ARandom.h"
#include "toshi/TMatrix44.h"
#include "toshi/TQuaternion.h"

// Pooled strings (a TPString8Initialiser table fills them in).
extern TPString8 g_strWidth __asm__("lbl_80196DE8");
extern TPString8 g_strLength __asm__("lbl_80196CB8");
extern TPString8 g_strHeight __asm__("lbl_80196C84");
extern TPString8 g_strEmitFromCenter __asm__("lbl_80196C34");
extern TPString8 g_strHalfAngle __asm__("lbl_80196C80");

extern TVector4 s_oCameraDirection;
extern const TFLOAT lbl_801984D0;
extern const TQuaternion lbl_8012EEC0 __asm__("lbl_8012EEC0");

// Clamps a float into a range in place (game/Unk7F28F5D8.cpp).
void Unk7F28FC74(TFLOAT &a_rValue, TFLOAT a_fMin, TFLOAT a_fMax) __asm__("fn_7F28FC74");

TDEFINE_CLASS(AParticleEmitBox, AParticleEmitStrategy, 0x10000, 4);

AParticleEmitBox::AParticleEmitBox()
{
    m_iUnk18 = 0;
}

void AParticleEmitBox::Unk4(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
{
    a_pProperties->GetRequiredPropertyValue(m_fUnk4, g_strWidth);
    m_fUnk4 *= 0.5f;
    a_pProperties->GetRequiredPropertyValue(m_fUnk8, g_strLength);
    m_fUnk8 *= 0.5f;
    a_pProperties->GetRequiredPropertyValue(m_fUnkC, g_strHeight);
    m_fUnkC *= 0.5f;

    a_pProperties->GetOptionalPropertyBool(m_iUnk18, g_strEmitFromCenter);

    PPropertyValueArray *pAngles = a_pProperties->GetOptionalProperty(g_strHalfAngle, PPropertyValue::TYPE_ARRAY)->GetArray();
    TFLOAT fAngle0 = pAngles->GetValue(0)->GetFloat();
    TFLOAT fAngle1 = pAngles->GetValue(1)->GetFloat();
    // The original's degree-to-radian constant is 0x3C8EFA36.
    m_fUnk10 = fAngle0 * 0.017453294f;
    m_fUnk14 = fAngle1 * 0.017453294f;
}

void AParticleEmitBox::Unk5(AParticleEmitter *a_pEmitter, TVector4 *a_pDirection, TVector4 *a_pPosition)
{
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;

    TVector4 vVelocity;
    vVelocity = a_pEmitter->m_pUnkC->m_vUnk90;
    vVelocity.w = 1.0f;

    TMatrix44 oMatrix;
    if (__builtin_fabsf(TVector4::DotProduct3(vVelocity, TVector4::VEC_NEGY)) <= 0.9f)
        oMatrix.Unk7F2933F8(vVelocity, TVector4::VEC_POSZ);
    else
        oMatrix.Unk7F2933F8(vVelocity, TVector4::VEC_NEGY);

    TVector4 vAxis = *(const TVector4 *)&oMatrix.m_f21;
    TVector4 vOffsets = vAxis;
    TVector4 vResult;
    TVector4 vScaled;

    *a_pPosition = a_pEmitter->m_pUnkC->m_pUnk0->m_vPosition;

    {
        TFLOAT fMin = -m_fUnk4;
        TFLOAT fMax = m_fUnk4;
        vScaled.Multiply(vAxis, fMin + (fMax - fMin) * pRandom->GetFloat());
        vResult = vScaled;
        a_pPosition->Add(vResult);
    }
    {
        TFLOAT fMin = -m_fUnk8;
        TFLOAT fMax = m_fUnk8;
        vScaled.Multiply(vOffsets, fMin + (fMax - fMin) * pRandom->GetFloat());
        vResult = vScaled;
        a_pPosition->Add(vResult);
    }
    {
        TFLOAT fMin = -m_fUnkC;
        TFLOAT fMax = m_fUnkC;
        vScaled.Multiply(vVelocity, fMin + (fMax - fMin) * pRandom->GetFloat());
        vResult = vScaled;
        a_pPosition->Add(vResult);
    }

    if (m_iUnk18 == 1) {
        if (TVector4::DistanceSq(*a_pPosition, a_pEmitter->m_pUnkC->m_pUnk0->m_vPosition) == 0.0f) {
            *a_pDirection = vVelocity;
        } else {
            vResult = *a_pPosition - a_pEmitter->m_pUnkC->m_pUnk0->m_vPosition;
            *a_pDirection = vResult;
            a_pDirection->Normalise();
        }
    } else {
        if (m_fUnk10 == 0.0f && m_fUnk14 == 0.0f) {
            vResult = vVelocity;
        } else {
            vResult = TVector4::VEC_ZERO;
            TFLOAT fDot = TVector4::DotProduct3(vVelocity, s_oCameraDirection);
            Unk7F28FC74(fDot, -1.0f, 1.0f);

            if (1.0f - __builtin_fabsf(fDot) < 0.001f) {
                vScaled = TVector4::VEC_POSX;
            } else {
                vScaled.CrossProduct(vVelocity, s_oCameraDirection);
                vScaled.Normalise();
            }

            TFLOAT fAngle = m_fUnk10;
            if (m_fUnk14 != m_fUnk10)
                fAngle = m_fUnk10 + (m_fUnk14 - m_fUnk10) * pRandom->GetFloat();

            TQuaternion q1(lbl_8012EEC0);
            q1.RotateAroundAxis(*(const TVector3 *)&vScaled, fAngle);

            TFLOAT fTwoPi = lbl_801984D0;
            TQuaternion q2(lbl_8012EEC0);
            q2.RotateAroundAxis(*(const TVector3 *)&vVelocity, fTwoPi * pRandom->GetFloat());
            q2 *= q1;

            TQuaternion::RotateVector(vResult, q2, vVelocity);
        }
        *a_pDirection = vResult;
    }
}

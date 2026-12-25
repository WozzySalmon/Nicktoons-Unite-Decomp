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
extern TPString8 g_strWidth __asm__("g_strWidth");
extern TPString8 g_strLength __asm__("g_strLength");
extern TPString8 g_strHeight __asm__("g_strHeight");
extern TPString8 g_strEmitFromCenter __asm__("g_strEmitFromCenter");
extern TPString8 g_strHalfAngle __asm__("g_strHalfAngle");

extern TVector4 s_oCameraDirection;
extern const TFLOAT g_fTwoPi;
extern const TQuaternion g_oIdentityQuat __asm__("g_oIdentityQuat");

// Clamps a float into a range in place (game/Unk7F28F5D8.cpp).
void Unk7F28FC74(TFLOAT &a_rValue, TFLOAT a_fMin, TFLOAT a_fMax) __asm__("Clip__5TMathRfff");

TDEFINE_CLASS(AParticleEmitBox, AParticleEmitStrategy, 0x10000, 4);

AParticleEmitBox::AParticleEmitBox()
{
    m_iEmitFromCenter = 0;
}

void AParticleEmitBox::LoadProperties(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
{
    a_pProperties->GetRequiredPropertyValue(m_fHalfWidth, g_strWidth);
    m_fHalfWidth *= 0.5f;
    a_pProperties->GetRequiredPropertyValue(m_fHalfLength, g_strLength);
    m_fHalfLength *= 0.5f;
    a_pProperties->GetRequiredPropertyValue(m_fHalfHeight, g_strHeight);
    m_fHalfHeight *= 0.5f;

    a_pProperties->GetOptionalPropertyBool(m_iEmitFromCenter, g_strEmitFromCenter);

    PPropertyValueArray *pAngles = a_pProperties->GetOptionalProperty(g_strHalfAngle, PPropertyValue::TYPE_ARRAY)->GetArray();
    TFLOAT fAngle0 = pAngles->GetValue(0)->GetFloat();
    TFLOAT fAngle1 = pAngles->GetValue(1)->GetFloat();
    // The original's degree-to-radian constant is 0x3C8EFA36.
    m_fMinAngle = fAngle0 * 0.017453294f;
    m_fMaxAngle = fAngle1 * 0.017453294f;
}

void AParticleEmitBox::PickDirectionAndPosition(AParticleEmitter *a_pEmitter, TVector4 *a_pDirection, TVector4 *a_pPosition)
{
    TVector4 vVelocity = a_pEmitter->m_pData->m_vVelocity;
    vVelocity.w = 1.0f;
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;

    TMatrix44 oMatrix;
    if (__builtin_fabsf(TVector4::DotProduct3(vVelocity, TVector4::VEC_NEGY)) > 0.9f)
        oMatrix.LookAtDirection(vVelocity, TVector4::VEC_POSZ);
    else
        oMatrix.LookAtDirection(vVelocity, TVector4::VEC_NEGY);

    TVector4 vRight = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
    TVector4 vUp = oMatrix.AsBasisVector4(BASISVECTOR_UP);

    *a_pPosition = a_pEmitter->m_pData->m_pSystem->m_vPosition;
    *a_pPosition += vRight * pRandom->GetFloatMinMax(-m_fHalfWidth, m_fHalfWidth);
    *a_pPosition += vUp * pRandom->GetFloatMinMax(-m_fHalfLength, m_fHalfLength);
    *a_pPosition += vVelocity * pRandom->GetFloatMinMax(-m_fHalfHeight, m_fHalfHeight);

    if (m_iEmitFromCenter == 1) {
        if (TVector4::DistanceSq(*a_pPosition, a_pEmitter->m_pData->m_pSystem->m_vPosition) == 0.0f) {
            *a_pDirection = vVelocity;
        } else {
            *a_pDirection = *a_pPosition - a_pEmitter->m_pData->m_pSystem->m_vPosition;
            a_pDirection->Normalise();
        }
    } else {
        TVector4 vResult = TVector4::VEC_ZERO;
        if (m_fMinAngle == 0.0f && m_fMaxAngle == 0.0f) {
            vResult = vVelocity;
        } else {
            TFLOAT fDot = TVector4::DotProduct3(vVelocity, s_oCameraDirection);
            Unk7F28FC74(fDot, -1.0f, 1.0f);

            TVector4 vAxis;
            if (1.0f - __builtin_fabsf(fDot) < 0.001f) {
                vAxis = TVector4::VEC_POSX;
            } else {
                vAxis.CrossProduct(vVelocity, s_oCameraDirection);
                vAxis.Normalise();
            }

            TFLOAT fMinAngle = m_fMinAngle;
            TFLOAT fMaxAngle = m_fMaxAngle;
            TFLOAT fAngle;
            if (fMinAngle == fMaxAngle)
                fAngle = fMinAngle;
            else
                fAngle = fMinAngle + (fMaxAngle - fMinAngle) * pRandom->GetFloat();

            TQuaternion qTilt = g_oIdentityQuat;
            qTilt.RotateAroundAxis(vAxis.AsVector3(), fAngle);

            // DEADLOCAL: 16 bytes of the original's frame that no instruction
            // touches; the function matches only with an unused local here.
            // Its type and name are guesses.
            TVector4 vUnused;
            const TFLOAT fTwoPi = g_fTwoPi;
            TQuaternion qTurn = g_oIdentityQuat;
            TFLOAT fTurnAngle = fTwoPi * pRandom->GetFloat();
            qTurn.RotateAroundAxis(vVelocity.AsVector3(), fTurnAngle);
            qTurn *= qTilt;

            TQuaternion::RotateVector(vResult, qTurn, vVelocity);
        }
        *a_pDirection = vResult;
    }
}

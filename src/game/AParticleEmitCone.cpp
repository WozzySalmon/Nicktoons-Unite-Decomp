// Unit 0x7F22F9FC-0x7F22FFEC (was game/AParticleEmitCone.cpp): AParticleEmitCone
// (include/game/AParticleEmitCone.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AParticleEmitCone.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TMath.h"
#include "toshi/TQuaternion.h"
#include "toshi/TRandom.h"

// Pooled string (a TPString8Initialiser table fills it in).
extern TPString8 g_strConeHalfAngle __asm__("g_strConeHalfAngle");

// Globals built by other units.
extern const TVector4 s_oCameraDirection __asm__("s_oCameraDirection");
extern TQuaternion g_oIdentityQuat __asm__("g_oIdentityQuat");
extern const TFLOAT g_fHalfPi __asm__("g_fHalfPi");
extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");

// The constants the original holds in this unit's .rodata.

// pi / 180: "ConeHalfAngle" is in degrees.
static const TFLOAT s_fDegToRad = 0.01745329424738884f;

TDEFINE_CLASS(AParticleEmitCone, AParticleEmitStrategy, 0x10000, 4);

void AParticleEmitCone::LoadProperties(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
{
    PPropertyValueArray *pAngles = a_pProperties->GetOptionalProperty(g_strConeHalfAngle, PPropertyValue::TYPE_ARRAY)->GetArray();

    TFLOAT fMin = pAngles->GetValue(0)->GetFloat();
    TFLOAT fMax = pAngles->GetValue(1)->GetFloat();

    m_fHalfAngleMin = fMin * s_fDegToRad;
    m_fHalfAngleMax = fMax * s_fDegToRad;

    if (g_fHalfPi < m_fHalfAngleMin)
        m_fHalfAngleMin = g_fHalfPi;
    if (g_fHalfPi < m_fHalfAngleMax)
        m_fHalfAngleMax = g_fHalfPi;
}

void AParticleEmitCone::PickDirectionAndPosition(AParticleEmitter *a_pEmitter, TVector4 *a_pDirection, TVector4 *a_pPosition)
{
    TVector4 vEmitterDirection = a_pEmitter->m_pData->m_vVelocity;
    TRandom oRandom;
    TVector4 vDirection = TVector4::VEC_ZERO;

    if (m_fHalfAngleMin == 0.0f && m_fHalfAngleMax == 0.0f) {
        vDirection = vEmitterDirection;
    } else {
        TFLOAT fDot = TVector4::DotProduct3(vEmitterDirection, s_oCameraDirection);
        TMath::Clip(fDot, -1.0f, 1.0f);

        TVector4 vAxis;
        if (1.0f - TMath::Abs(fDot) < 0.001f) {
            vAxis = TVector4::VEC_POSX;
        } else {
            vAxis.CrossProduct(vEmitterDirection, s_oCameraDirection);
            vAxis.Normalise();
        }

        TFLOAT fMinAngle = m_fHalfAngleMin;
        TFLOAT fMaxAngle = m_fHalfAngleMax;
        TFLOAT fAngle;
        if (fMinAngle == fMaxAngle)
            fAngle = fMinAngle;
        else
            fAngle = oRandom.GetFloatBetween(fMinAngle, fMaxAngle);

        TQuaternion qTilt = g_oIdentityQuat;
        qTilt.RotateAroundAxis(vAxis.AsVector3(), fAngle);

        // DEADLOCAL: the original's frame has 16 unused bytes between the two
        // quaternions; a third one is a guess.
        TQuaternion qUnused;
        TQuaternion qTurn = g_oIdentityQuat;
        TFLOAT fTurn = oRandom.GetFloatMax(g_fTwoPi);
        qTurn.RotateAroundAxis(vEmitterDirection.AsVector3(), fTurn);
        qTurn *= qTilt;

        TQuaternion::RotateVector(vDirection, qTurn, vEmitterDirection);
    }

    *a_pDirection = vDirection;
    *a_pPosition = a_pEmitter->m_pData->m_pSystem->m_vPosition;
}

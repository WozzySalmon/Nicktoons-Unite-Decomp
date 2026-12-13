// Unit 0x7F22F9FC-0x7F22FFEC (was game/Unk7F22F9FC.cpp): AParticleEmitCone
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
extern TPString8 g_strConeHalfAngle __asm__("lbl_80196BFC");

// Globals built by other units.
extern const TVector4 g_vUnk800E8A70 __asm__("s_oCameraDirection");
extern TQuaternion g_oIdentityQuat __asm__("lbl_8012EEC0");
extern const TFLOAT g_fHalfPi __asm__("lbl_801984CC");
extern const TFLOAT g_fTwoPi __asm__("lbl_801984D0");

// The constants the original holds in this unit's .rodata.

// pi / 180: "ConeHalfAngle" is in degrees.
static const TFLOAT s_fDegToRad = 0.01745329424738884f;

TDEFINE_CLASS(AParticleEmitCone, AParticleEmitStrategy, 0x10000, 4);

void AParticleEmitCone::Unk4(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
{
    PPropertyValueArray *pAngles = a_pProperties->GetOptionalProperty(g_strConeHalfAngle, PPropertyValue::TYPE_ARRAY)->GetArray();

    TFLOAT fMin = pAngles->GetValue(0)->GetFloat();
    TFLOAT fMax = pAngles->GetValue(1)->GetFloat();

    m_fUnk4 = fMin * s_fDegToRad;
    m_fUnk8 = fMax * s_fDegToRad;

    if (!(g_fHalfPi >= m_fUnk4))
        m_fUnk4 = g_fHalfPi;
    if (!(g_fHalfPi >= m_fUnk8))
        m_fUnk8 = g_fHalfPi;
}

void AParticleEmitCone::Unk5(AParticleEmitter *a_pEmitter, TVector4 *a_pDirection, TVector4 *a_pPosition)
{
    TVector4 vEmitterDirection = a_pEmitter->m_pUnkC->m_vUnk90;
    TRandom oRandom;
    TVector4 vDirection = TVector4::VEC_ZERO;

    if (m_fUnk4 == 0.0f && m_fUnk8 == 0.0f) {
        vDirection = vEmitterDirection;
    } else {
        TFLOAT fDot = TVector4::DotProduct3(vEmitterDirection, g_vUnk800E8A70);
        TMath::Clip(fDot, -1.0f, 1.0f);

        TVector4 vAxis;
        if (!(1.0f - TMath::Abs(fDot) >= 0.001f)) {
            vAxis = TVector4::VEC_POSX;
        } else {
            vAxis.CrossProduct(vEmitterDirection, g_vUnk800E8A70);
            vAxis.Normalise();
        }

        TFLOAT fMinAngle = m_fUnk4;
        TFLOAT fMaxAngle = m_fUnk8;
        TFLOAT fAngle;
        if (fMinAngle == fMaxAngle)
            fAngle = fMinAngle;
        else
            fAngle = fMinAngle + (fMaxAngle - fMinAngle) * oRandom.GetFloat();

        TQuaternion qTilt;
        qTilt = g_oIdentityQuat;
        qTilt.RotateAroundAxis((const TVector3 &)vAxis, fAngle);

        // FRAMEGAP: the original's frame has an unused 16-byte slot here (0xE0, between the quaternions) that no
        // instruction touches. An unused local here matches, but it is not
        // written (no padding locals); see docs/prodg_notes.md "Frame gaps".
        TQuaternion qTurn;
        qTurn = g_oIdentityQuat;
        qTurn.RotateAroundAxis((const TVector3 &)vEmitterDirection, g_fTwoPi * oRandom.GetFloat());
        qTurn *= qTilt;

        TQuaternion::RotateVector(vDirection, qTurn, vEmitterDirection);
    }

    *a_pDirection = vDirection;
    *a_pPosition = a_pEmitter->m_pUnkC->m_pUnk0->m_vPosition;
}

// Unit 0x7F235448-0x7F236B6C (was game/Unk7F235448.cpp):
// AParticleEmitterQuad (include/game/AParticleEmitterQuad.h).

#include <new>
// Nothing here uses these strings, but the original's .rodata has them
// after "bad_alloc", so the file includes the header that brings them.
#include "toshi/TTextureFactory.h"
#include "game/AParticleEmitterQuad.h"
#include "toshi/TVector3.h"
#include "game/AParticleEmitStrategy.h"
#include "game/ARandom.h"
#include "game/AAnimationBreakpointParticles.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TQuaternion.h"

// The maths functions and constants of the C runtime/Toshi maths unit, which
// is still the original's code. The names come from their addresses.
namespace TMath {
TFLOAT Unk7F311380(TFLOAT a_fValue) __asm__("fn_7F311380");
TFLOAT Unk7F3115AC(TFLOAT a_fY, TFLOAT a_fX) __asm__("fn_7F3115AC");
TFLOAT Unk7F312088(TFLOAT a_fValue) __asm__("fn_7F312088");
}
extern const TFLOAT lbl_801984E8 __asm__("lbl_801984E8");
extern TQuaternion lbl_8012EEC0 __asm__("lbl_8012EEC0");

TClass *AParticleEmitterQuad::GetClass() const { return &ms_oClass; }

TObject *AParticleEmitterQuad::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AParticleEmitterQuad(); }

void AParticleEmitterQuad::InitialiseClass() {}
void AParticleEmitterQuad::DeinitialiseClass() {}

TObject *AParticleEmitterQuad::CreateTObject() { return new (g_pUnk800E86D0[0]) AParticleEmitterQuad(); }

AParticleEmitterQuad::AParticleEmitterQuad() {}

// OpenBarnyard's TMatrix44::GetEulerXYZ, inlined here (its compares in the
// negated forms the original's cror/bso branches come from). Kept out of
// TMatrix44.h: an unused inline's float constants would be added to the
// .rodata of every unit that includes it.
static inline void GetEulerXYZ(const TMatrix44 &a_rMatrix, TVector3 &a_rOutVec)
{
    TFLOAT fVal1 = a_rMatrix.m_f31;
    if (!(fVal1 >= -1.0f))
        fVal1 = -1.0f;
    if (!(fVal1 <= 1.0f))
        fVal1 = 1.0f;

    TFLOAT fVal2 = TMath::Unk7F312088(1.0f - fVal1 * fVal1);
    if (!(a_rMatrix.m_f11 >= 0.0f) && !(a_rMatrix.m_f33 >= 0.0f))
        fVal2 = -fVal2;

    if (fVal2 > 0.001f || !(fVal2 >= -0.001f)) {
        TFLOAT fVal3 = 1.0f / fVal2;
        a_rOutVec.x = TMath::Unk7F3115AC(a_rMatrix.m_f32 * fVal3, a_rMatrix.m_f33 * fVal3);
        a_rOutVec.y = TMath::Unk7F3115AC(fVal1, fVal2);
        a_rOutVec.z = TMath::Unk7F3115AC(a_rMatrix.m_f21 * fVal3, a_rMatrix.m_f11 * fVal3);
    } else {
        a_rOutVec.x = TMath::Unk7F3115AC(-a_rMatrix.m_f32, a_rMatrix.m_f22);
        a_rOutVec.y = -TMath::Unk7F311380(fVal1);
        a_rOutVec.z = 0.0f;
    }
}

AParticle *AParticleEmitterQuad::Unk7(TFLOAT a_fUnused)
{
    if (Unk7F233F84() == 0)
        return TNULL;

    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    AParticle *pParticle = Unk7F233E44();
    if (!pParticle)
        return TNULL;

    TVector4 vDirection;
    TVector4 vPosition;
    AParticleEmitStrategy *pStrategy = (AParticleEmitStrategy *)m_pUnkC->m_pUnk4->m_pUnkAC;
    if (pStrategy) {
        pStrategy->Unk5(this, &vDirection, &vPosition);
    } else {
        vPosition = m_pUnkC->m_pUnk0->m_vPosition;
        vDirection = m_pUnkC->m_vUnk90;
    }

    if (m_pUnkC->m_pUnk4->m_uiUnkDC & 0x10) {
        TVector4 vOrigin = m_pUnkC->m_pUnk0->m_vPosition;
        vPosition -= vOrigin;
    }

    TFLOAT fMin, fMax;
    if (m_pUnkC->m_afUnk70[0] != -1.0f && m_pUnkC->m_afUnk70[1] != -1.0f) {
        fMin = m_pUnkC->m_afUnk70[0];
        fMax = m_pUnkC->m_afUnk70[1];
    } else {
        fMin = m_pUnkC->m_pUnk4->m_afInitSpeed[0];
        fMax = m_pUnkC->m_pUnk4->m_afInitSpeed[1];
    }
    if (fMin == fMax)
        vDirection.Multiply(fMin);
    else
        vDirection.Multiply(fMin + (fMax - fMin) * pRandom->GetFloat());
    pParticle->m_vUnk20 = vDirection;

    vPosition += vDirection * a_fUnused;

    if (m_pUnkC->m_iUnk14 == 0) {
        pParticle->SetPosition(vPosition + m_pUnkC->m_pUnk0->m_vDirection * 0.005f);
    } else {
        TVector4 vRandom;
        vRandom.Multiply(m_pUnkC->m_avUnk50[0], pRandom->GetFloat());
        TVector4 vRandom2;
        vRandom2.Multiply(m_pUnkC->m_avUnk50[1], pRandom->GetFloat());
        vRandom.Lerp4(vRandom, vRandom2, pRandom->GetFloat());
        vRandom.Add(m_pUnkC->m_avUnk20[0]);
        pParticle->m_vUnk10 = vRandom;
        pParticle->m_vUnk10.w = vRandom.w;
    }

    pParticle->m_fUnk5C = m_pUnkC->m_pUnk4->m_afSize[0] +
                          (m_pUnkC->m_pUnk4->m_afSize[1] - m_pUnkC->m_pUnk4->m_afSize[0]) * pRandom->GetFloat();

    if (m_pUnkC->m_pUnk4->m_afLifeTime[0] == -1.0f && m_pUnkC->m_pUnk4->m_afLifeTime[1] == -1.0f)
        pParticle->m_fLifeTime = m_pUnkC->m_pUnk4->m_afLifeTime[1];
    else
        pParticle->m_fLifeTime = m_pUnkC->m_pUnk4->m_afLifeTime[0] +
                            (m_pUnkC->m_pUnk4->m_afLifeTime[1] - m_pUnkC->m_pUnk4->m_afLifeTime[0]) * pRandom->GetFloat();

    pParticle->m_iUnk60 = ((m_pUnkC->m_pUnk4->m_uiUnkDC & 2) || m_pUnkC->m_pUnk4->m_oUnkD0.IsEmpty() == 1)
                              ? 0
                              : pRandom->GetInt(m_pUnkC->m_pUnk4->m_oUnkD0.Size());

    TUnk7F2346A0 *pData = m_pUnkC;
    TFLOAT afAngleRange[6];
    afAngleRange[0] = pData->m_pUnk4->m_afInitAngularSpeed[0];
    afAngleRange[1] = pData->m_pUnk4->m_afInitAngularSpeed[1];
    afAngleRange[2] = pData->m_pUnk4->m_afInitAngularSpeed[2];
    afAngleRange[3] = pData->m_pUnk4->m_afInitAngularSpeed[3];
    afAngleRange[4] = pData->m_pUnk4->m_afInitAngularSpeed[4];
    afAngleRange[5] = pData->m_pUnk4->m_afInitAngularSpeed[5];
    TFLOAT fAngle1 = afAngleRange[0] + (afAngleRange[1] - afAngleRange[0]) * pRandom->GetFloat();
    TFLOAT fAngle2 = afAngleRange[2] + (afAngleRange[3] - afAngleRange[2]) * pRandom->GetFloat();
    TVector4 vAngle(fAngle1, fAngle2,
                    afAngleRange[4] + (afAngleRange[5] - afAngleRange[4]) * pRandom->GetFloat(), 1.0f);
    if (pParticle->m_uiUnk68 & 1)
        pParticle->m_vUnk40.z = vAngle.z;
    else if (!(pParticle->m_uiUnk68 & 4))
        pParticle->m_vUnk40 = vAngle;

    pData = m_pUnkC;
    TFLOAT afSpeedRange[6];
    afSpeedRange[0] = pData->m_pUnk4->m_afInitAngularSpeed[0];
    afSpeedRange[1] = pData->m_pUnk4->m_afInitAngularSpeed[1];
    afSpeedRange[2] = pData->m_pUnk4->m_afInitAngularSpeed[2];
    afSpeedRange[3] = pData->m_pUnk4->m_afInitAngularSpeed[3];
    afSpeedRange[4] = pData->m_pUnk4->m_afInitAngularSpeed[4];
    afSpeedRange[5] = pData->m_pUnk4->m_afInitAngularSpeed[5];
    TFLOAT fSpeed1 = afSpeedRange[0] + (afSpeedRange[1] - afSpeedRange[0]) * pRandom->GetFloat();
    TFLOAT fSpeed2 = afSpeedRange[2] + (afSpeedRange[3] - afSpeedRange[2]) * pRandom->GetFloat();
    TVector4 vSpeed(fSpeed1, fSpeed2,
                    afSpeedRange[4] + (afSpeedRange[5] - afSpeedRange[4]) * pRandom->GetFloat(), 1.0f);
    if ((pParticle->m_uiUnk68 & 1) || (pParticle->m_uiUnk68 & 4))
        pParticle->m_vUnk30.z = vSpeed.z;
    else if (!(pParticle->m_uiUnk68 & 4))
        pParticle->m_vUnk30 = vSpeed;

    TUINT32 uiFrom = m_pUnkC->m_pUnk4->m_uiUnk74;
    TUINT32 uiTo = m_pUnkC->m_pUnk4->m_uiUnk78;
    if (uiFrom == uiTo) {
        pParticle->m_uiColour = uiTo;
    } else {
        TUINT8 uiFromA = (TUINT8)(uiFrom >> 24);
        TUINT8 uiFromB = (TUINT8)(uiFrom >> 16);
        TUINT8 uiFromC = (TUINT8)(uiFrom >> 8);
        TUINT8 uiFromD = (TUINT8)uiFrom;
        TUINT8 uiToA = (TUINT8)(uiTo >> 24);
        TUINT8 uiToB = (TUINT8)(uiTo >> 16);
        TUINT8 uiToC = (TUINT8)(uiTo >> 8);
        TUINT8 uiToD = (TUINT8)uiTo;
        TFLOAT fT = pRandom->GetFloat();
        pParticle->m_uiColour = (TUINT32)(TINT)((TINT)(uiToA - uiFromA) * fT + uiFromA) << 24 |
                                (TUINT32)(TINT)((TINT)(uiToB - uiFromB) * fT + uiFromB) << 16 |
                                (TUINT32)(TINT)((TINT)(uiToC - uiFromC) * fT + uiFromC) << 8 |
                                (TUINT32)(TINT)((TINT)(uiToD - uiFromD) * fT + uiFromD);
    }

    // The quad's remaining data: an orthonormal basis around the emitter's
    // direction, turned into the Euler angles the particle renders with.
    TVector4 vDir = m_pUnkC->m_pUnk0->m_vDirection;
    TVector4 vUp = TVector4::VEC_NEGY;
    if (!(lbl_801984E8 >= TMath::Abs(vDir.Unk7F299154(vUp))))
        vUp = TVector4::VEC_POSZ;

    TVector4 vRight;
    vRight.CrossProduct(vDir, vUp);
    vRight.Normalise();
    vUp.CrossProduct(vDir, vRight);
    vUp.Normalise();
    vRight.w = 0.0f;
    vUp.w = 0.0f;
    vDir.w = 0.0f;

    TMatrix44 oBasis;
    oBasis.AsBasisVector4(BASISVECTOR_RIGHT) = vRight;
    oBasis.AsBasisVector4(BASISVECTOR_UP) = vUp;
    oBasis.AsBasisVector4(BASISVECTOR_FORWARD) = vDir;
    TVector3 vEuler;
    GetEulerXYZ(oBasis, vEuler);
    TVector4 vAngles(vEuler.x, vEuler.y, vEuler.z, 1.0f);
    if (pParticle->m_uiUnk68 & 1)
        pParticle->m_vUnk40.z = vAngles.z;
    else if (!(pParticle->m_uiUnk68 & 4))
        pParticle->m_vUnk40 = vAngles;
    return pParticle;
}

TINT AParticleEmitterQuad::Unk10(AParticle *a_pParticle, void *a_pUnused, TVector4 &a_rA, TVector4 &a_rB,
                                 TVector4 &a_rC, TVector4 &a_rD, TFLOAT a_fAngle)
{
    TVector4 vPosition = a_pParticle->m_vUnk10;
    if (m_pUnkC->m_pUnk4->m_uiUnkDC & 0x10) {
        const TVector4 &rOrigin = m_pUnkC->m_pUnk0->m_vPosition;
        vPosition.x += rOrigin.x;
        vPosition.y += rOrigin.y;
        vPosition.z += rOrigin.z;
    }

    if (a_pParticle->m_uiUnk68 & 1) {
        TFLOAT fScale = TMath::Lerp(0.70710677f, 1.0f, 2.0f * TMath::Abs(a_fAngle - 0.5f)) *
                        a_pParticle->m_fUnk5C;
        TUnk7F21D4E8 *pManager = TUnk7F21D4E8::ms_pSingleton;
        TVector4 v0;
        v0 = pManager->m_vUnkF0 * fScale;
        TVector4 v1;
        v1 = pManager->m_vUnk110 * fScale;
        TVector4 v2;
        v2 = pManager->m_vUnk100 * fScale;
        TVector4 v3;
        v3 = pManager->m_vUnk120 * fScale;
        a_rB.AsVector3().Set(v0.x + vPosition.x, v0.y + vPosition.y, v0.z + vPosition.z);
        a_rA.AsVector3().Set(v1.x + vPosition.x, v1.y + vPosition.y, v1.z + vPosition.z);
        a_rD.AsVector3().Set(v2.x + vPosition.x, v2.y + vPosition.y, v2.z + vPosition.z);
        a_rC.AsVector3().Set(v3.x + vPosition.x, v3.y + vPosition.y, v3.z + vPosition.z);
        return 1;
    }

    TFLOAT fHalf = a_pParticle->m_fUnk5C * 0.5f;
    a_rA.AsVector3().Set(-fHalf, fHalf, 0.0f);
    a_rB.AsVector3().Set(-fHalf, -fHalf, 0.0f);
    a_rC.AsVector3().Set(fHalf, fHalf, 0.0f);
    a_rD.AsVector3().Set(fHalf, -fHalf, 0.0f);

    const TVector4 &rRotation = a_pParticle->m_vUnk40;
    if (a_pParticle->m_pUnk6C != TNULL) {
        if (rRotation.z != 0.0f) {
            a_rA.AsVector3().RotateZ(rRotation.z);
            a_rB.AsVector3().RotateZ(rRotation.z);
            a_rC.AsVector3().RotateZ(rRotation.z);
            a_rD.AsVector3().RotateZ(rRotation.z);
        }
        TMatrix44 *pMatrix = (TMatrix44 *)a_pParticle->m_pUnk6C;
        TMatrix44::TransformVector(a_rA.AsVector3(), *pMatrix, a_rA.AsVector3());
        TMatrix44::TransformVector(a_rB.AsVector3(), *pMatrix, a_rB.AsVector3());
        TMatrix44::TransformVector(a_rC.AsVector3(), *pMatrix, a_rC.AsVector3());
        TMatrix44::TransformVector(a_rD.AsVector3(), *pMatrix, a_rD.AsVector3());
        return 0;
    }

    TQuaternion qX = lbl_8012EEC0;
    qX.RotateAroundAxis(TVector3::VEC_POSX, rRotation.x);
    TQuaternion qY = lbl_8012EEC0;
    qY.RotateAroundAxis(TVector3::VEC_POSY, rRotation.y);
    TQuaternion qZ = lbl_8012EEC0;
    qZ.RotateAroundAxis(TVector3::VEC_POSZ, rRotation.z);
    TQuaternion q;
    q = qZ * qY * qX;
    TQuaternion::RotateVector(a_rA.AsVector3(), q, a_rA.AsVector3());
    TQuaternion::RotateVector(a_rB.AsVector3(), q, a_rB.AsVector3());
    TQuaternion::RotateVector(a_rC.AsVector3(), q, a_rC.AsVector3());
    TQuaternion::RotateVector(a_rD.AsVector3(), q, a_rD.AsVector3());
    a_rA.x += vPosition.x;
    a_rA.y += vPosition.y;
    a_rA.z += vPosition.z;
    a_rB.x += vPosition.x;
    a_rB.y += vPosition.y;
    a_rB.z += vPosition.z;
    a_rC.x += vPosition.x;
    a_rC.y += vPosition.y;
    a_rC.z += vPosition.z;
    a_rD.x += vPosition.x;
    a_rD.y += vPosition.y;
    a_rD.z += vPosition.z;
    return 0;
}

TClass AParticleEmitterQuad::ms_oClass("AParticleEmitterQuad", &AParticleEmitter::ms_oClass,
                                       AParticleEmitterQuad::CreateTObject,
                                       AParticleEmitterQuad::CreateTObjectInPlace,
                                       AParticleEmitterQuad::InitialiseClass,
                                       AParticleEmitterQuad::DeinitialiseClass, 0x10000,
                                       sizeof(AParticleEmitterQuad), 4);

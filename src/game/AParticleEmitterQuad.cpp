// Unit 0x7F235448-0x7F236B6C (was game/Unk7F235448.cpp):
// AParticleEmitterQuad (include/game/AParticleEmitterQuad.h).

#include <new>
// Nothing here uses these strings, but the original's .rodata has them
// after "bad_alloc", so the file includes the header that brings them.
#include "toshi/TTextureFactory.h"
#include "game/AParticleEmitterQuad.h"
#include "toshi/TVector2.h"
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
extern const TFLOAT g_fMinFloat __asm__("g_fMinFloat");
extern TQuaternion g_oIdentityQuat __asm__("g_oIdentityQuat");

TClass *AParticleEmitterQuad::GetClass() const { return &ms_oClass; }

TObject *AParticleEmitterQuad::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AParticleEmitterQuad(); }

void AParticleEmitterQuad::InitialiseClass() {}
void AParticleEmitterQuad::DeinitialiseClass() {}

TObject *AParticleEmitterQuad::CreateTObject() { return new (g_apPoolBlocks[0]) AParticleEmitterQuad(); }

AParticleEmitterQuad::AParticleEmitterQuad() {}

// OpenBarnyard's TMatrix44::GetEulerXYZ, inlined here (its compares in the
// negated forms the original's cror/bso branches come from). Kept out of
// TMatrix44.h: an unused inline's float constants would be added to the
// .rodata of every unit that includes it.
static inline void GetEulerXYZ(const TMatrix44 &a_rMatrix, TVector3 &a_rOutVec)
{
    TFLOAT fVal1 = a_rMatrix.m_f31;
    if (fVal1 < -1.0f)
        fVal1 = -1.0f;
    if (fVal1 > 1.0f)
        fVal1 = 1.0f;

    TFLOAT fVal2 = TMath::Unk7F312088(1.0f - fVal1 * fVal1);
    if (a_rMatrix.m_f11 < 0.0f && a_rMatrix.m_f33 < 0.0f)
        fVal2 = -fVal2;

    if (fVal2 > 0.001f || fVal2 < -0.001f) {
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

AParticle *AParticleEmitterQuad::EmitParticle(TFLOAT a_fUnused)
{
    if (CanEmit() == 0)
        return TNULL;

    TRandom &rRandom = ARandom::GetSingleton()->m_oRandom;
    TRandom *pRandom = &rRandom;
    AParticle *pParticle = NewParticle();
    if (!pParticle)
        return TNULL;

    TVector4 vDirection;
    TVector4 vPosition;
    AParticleEmitStrategy *pStrategy = (AParticleEmitStrategy *)m_pData->m_pType->m_pEmitStrategy;
    if (pStrategy) {
        pStrategy->PickDirectionAndPosition(this, &vDirection, &vPosition);
    } else {
        m_pData->m_pSystem->GetPosition(vPosition);
        vDirection = m_pData->m_vVelocity;
    }

    if (m_pData->m_pType->m_uiFlags & 0x10) {
        TVector4 vOrigin = m_pData->m_pSystem->m_vPosition;
        vPosition -= vOrigin;
    }

    TFLOAT fMin, fMax;
    if (m_pData->m_afSizeOverride[0] != -1.0f && m_pData->m_afSizeOverride[1] != -1.0f) {
        fMin = m_pData->m_afSizeOverride[0];
        fMax = m_pData->m_afSizeOverride[1];
    } else {
        fMin = m_pData->m_pType->m_afInitSpeed[0];
        fMax = m_pData->m_pType->m_afInitSpeed[1];
    }
    if (fMin == fMax)
        vDirection *= fMin;
    else
        vDirection *= fMin + (fMax - fMin) * pRandom->GetFloat();
    pParticle->m_vVelocity = vDirection;

    vPosition += vDirection * a_fUnused;

    if (m_pData->m_iInBox == 0) {
        pParticle->SetPosition(vPosition + m_pData->m_pSystem->m_vDirection * 0.005f);
    } else {
        TVector4 vRandom;
        vRandom.Multiply(m_pData->m_avEmitAxes[0], pRandom->GetFloat());
        TVector4 vRandom2;
        vRandom2.Multiply(m_pData->m_avEmitAxes[1], pRandom->GetFloat());
        vRandom.Lerp4(vRandom, vRandom2, pRandom->GetFloat());
        vRandom.Add(m_pData->m_avEmitPositions[0]);
        pParticle->SetPositionRef(vRandom);
    }

    TFLOAT fMinSize = m_pData->m_pType->m_afSize[0];
    TFLOAT fMaxSize = m_pData->m_pType->m_afSize[1];
    pParticle->m_fSize = pRandom->GetFloatMinMax(fMinSize, fMaxSize);

    TFLOAT fMinLife = m_pData->m_pType->m_afLifeTime[0];
    TFLOAT fMaxLife = m_pData->m_pType->m_afLifeTime[1];
    if (fMinLife == -1.0f && fMaxLife == -1.0f)
        pParticle->m_fLifeTime = fMaxLife;
    else
        pParticle->m_fLifeTime = pRandom->GetFloatMinMax(fMinLife, fMaxLife);

    TINT iIndex;
    if ((m_pData->m_pType->m_uiFlags & 2) || m_pData->m_pType->m_oFrames.IsEmpty() == TTRUE)
        iIndex = 0;
    else
        iIndex = pRandom->GetInt(m_pData->m_pType->m_oFrames.Size());
    pParticle->m_iFrame = iIndex;

    AParticleEmitterData *pData = m_pData;
    TVector2 vAngleRangeX(&pData->m_pType->m_afInitAngularSpeed[0]);
    TVector2 vAngleRangeY(&pData->m_pType->m_afInitAngularSpeed[2]);
    TVector2 vAngleRangeZ(&pData->m_pType->m_afInitAngularSpeed[4]);
    TVector4 vAngle(pRandom->GetFloatMinMax(vAngleRangeX.x, vAngleRangeX.y), pRandom->GetFloatMinMax(vAngleRangeY.x, vAngleRangeY.y),
                    pRandom->GetFloatMinMax(vAngleRangeZ.x, vAngleRangeZ.y), 1.0f);
    if (pParticle->m_uiFlags & 1)
        pParticle->m_vAngles.z = vAngle.z;
    else if (!(pParticle->m_uiFlags & 4))
        pParticle->SetAngles(vAngle);

    pData = m_pData;
    TVector2 vSpeedRangeX(&pData->m_pType->m_afInitAngularSpeed[0]);
    TVector2 vSpeedRangeY(&pData->m_pType->m_afInitAngularSpeed[2]);
    TVector2 vSpeedRangeZ(&pData->m_pType->m_afInitAngularSpeed[4]);
    TVector4 vSpeed(pRandom->GetFloatMinMax(vSpeedRangeX.x, vSpeedRangeX.y), pRandom->GetFloatMinMax(vSpeedRangeY.x, vSpeedRangeY.y),
                    pRandom->GetFloatMinMax(vSpeedRangeZ.x, vSpeedRangeZ.y), 1.0f);
    if ((pParticle->m_uiFlags & 1) || (pParticle->m_uiFlags & 4))
        pParticle->m_vAngularSpeed.z = vSpeed.z;
    else if (!(pParticle->m_uiFlags & 4))
        pParticle->SetAngularSpeed(vSpeed);

    TUINT32 uiFrom = m_pData->m_pType->m_uiStartColour;
    TUINT32 uiTo = m_pData->m_pType->m_uiEndColour;
    if (uiFrom == uiTo) {
        pParticle->m_uiColour = uiTo;
    } else {
        TINT iFromA = uiFrom >> 24;
        TINT iFromB = (uiFrom >> 16) & 0xFF;
        TINT iFromC = (uiFrom >> 8) & 0xFF;
        TINT iFromD = uiFrom & 0xFF;
        TINT iToA = uiTo >> 24;
        TINT iToB = (uiTo >> 16) & 0xFF;
        TINT iToC = (uiTo >> 8) & 0xFF;
        TINT iToD = uiTo & 0xFF;
        TFLOAT fT = pRandom->GetFloat();
        pParticle->m_uiColour = ((TINT)((iToA - iFromA) * fT) + iFromA) << 24 |
                                ((TINT)((iToB - iFromB) * fT) + iFromB) << 16 |
                                ((TINT)((iToC - iFromC) * fT) + iFromC) << 8 |
                                ((TINT)((iToD - iFromD) * fT) + iFromD);
    }

    // The quad's remaining data: an orthonormal basis around the emitter's
    // direction, turned into the Euler angles the particle renders with.
    TVector3 vEuler;
    TVector4 vDir = m_pData->m_pSystem->m_vDirection;
    TVector4 vRight;
    TVector4 vUp = TVector4::VEC_NEGY;
    if (g_fMinFloat < TMath::Abs(TVector4::DotProduct3(vDir, vUp)))
        vUp = TVector4::VEC_POSZ;

    vRight.CrossProduct(vDir, vUp);
    vRight.Normalise();
    vUp.CrossProduct(vDir, vRight);
    vUp.Normalise();
    vRight.w = 0.0f;
    vUp.w = 0.0f;
    vDir.w = 0.0f;

    TMatrix44 oBasis;
    oBasis.SetBasisVector4(BASISVECTOR_RIGHT, vRight);
    oBasis.SetBasisVector4(BASISVECTOR_UP, vUp);
    oBasis.SetBasisVector4(BASISVECTOR_FORWARD, vDir);
    GetEulerXYZ(oBasis, vEuler);
    TVector4 vAngles(vEuler.x, vEuler.y, vEuler.z, 1.0f);
    if (pParticle->m_uiFlags & 1)
        pParticle->m_vAngles.z = vAngles.z;
    else if (!(pParticle->m_uiFlags & 4))
        pParticle->SetAngles(vAngles);
    return pParticle;
}

TINT AParticleEmitterQuad::GetParticleCorners(AParticle *a_pParticle, void *a_pUnused, TVector4 &a_rA, TVector4 &a_rB,
                                 TVector4 &a_rC, TVector4 &a_rD, TFLOAT a_fAngle)
{
    TVector4 vPosition = a_pParticle->m_vPosition;
    if (m_pData->m_pType->m_uiFlags & 0x10) {
        TVector4 vOrigin = m_pData->m_pSystem->m_vPosition;
        vPosition += vOrigin;
    }

    if (a_pParticle->m_uiFlags & 1) {
        TFLOAT fScale = TMath::Lerp(0.70710677f, 1.0f, 2.0f * TMath::Abs(a_fAngle - 0.5f)) *
                        a_pParticle->m_fSize;
        AParticleManager *pManager = AParticleManager::ms_pSingleton;
        TVector4 v0, v1, v2, v3;
        v0.Multiply(pManager->m_vCornerBottomLeft, fScale);
        v2.Multiply(pManager->m_vCornerTopLeft, fScale);
        v1.Multiply(pManager->m_vCornerBottomRight, fScale);
        v3.Multiply(pManager->m_vCornerTopRight, fScale);
        a_rB.AsVector3() = (v0 + vPosition).AsVector3();
        a_rA.AsVector3() = (v2 + vPosition).AsVector3();
        a_rD.AsVector3() = (v1 + vPosition).AsVector3();
        a_rC.AsVector3() = (v3 + vPosition).AsVector3();
        return 1;
    }

    TFLOAT fHalf = a_pParticle->m_fSize * 0.5f;
    a_rA.AsVector3().Set(-fHalf, fHalf, 0.0f);
    a_rC.AsVector3().Set(fHalf, fHalf, 0.0f);
    a_rB.AsVector3().Set(-fHalf, -fHalf, 0.0f);
    a_rD.AsVector3().Set(fHalf, -fHalf, 0.0f);

    TVector4 vRotation = a_pParticle->GetAngles();
    if (a_pParticle->m_pMatrix != TNULL) {
        if (vRotation.z != 0.0f) {
            a_rA.AsVector3().RotateZ(vRotation.z);
            a_rC.AsVector3().RotateZ(vRotation.z);
            a_rB.AsVector3().RotateZ(vRotation.z);
            a_rD.AsVector3().RotateZ(vRotation.z);
        }
        TMatrix44 *pMatrix = (TMatrix44 *)a_pParticle->m_pMatrix;
        pMatrix->GetTranslation() = vPosition;
        TMatrix44::TransformVector(a_rA.AsVector3(), *pMatrix, a_rA.AsVector3());
        TMatrix44::TransformVector(a_rC.AsVector3(), *pMatrix, a_rC.AsVector3());
        TMatrix44::TransformVector(a_rB.AsVector3(), *pMatrix, a_rB.AsVector3());
        TMatrix44::TransformVector(a_rD.AsVector3(), *pMatrix, a_rD.AsVector3());
    } else {
        TQuaternion qX = g_oIdentityQuat;
        TQuaternion qY = g_oIdentityQuat;
        TQuaternion qZ = g_oIdentityQuat;
        qX.RotateAroundAxis(TVector3::VEC_POSX, vRotation.x);
        qY.RotateAroundAxis(TVector3::VEC_POSY, vRotation.y);
        qZ.RotateAroundAxis(TVector3::VEC_POSZ, vRotation.z);
        qZ = qZ * qY * qX;
        TQuaternion::RotateVector(a_rA.AsVector3(), qZ, a_rA.AsVector3());
        TQuaternion::RotateVector(a_rC.AsVector3(), qZ, a_rC.AsVector3());
        TQuaternion::RotateVector(a_rB.AsVector3(), qZ, a_rB.AsVector3());
        TQuaternion::RotateVector(a_rD.AsVector3(), qZ, a_rD.AsVector3());
        TVector3 vOffset = vPosition.AsVector3();
        a_rA.AsVector3() += vOffset;
        a_rC.AsVector3() += vOffset;
        a_rB.AsVector3() += vOffset;
        a_rD.AsVector3() += vOffset;
    }
    return 0;
}

TClass AParticleEmitterQuad::ms_oClass("AParticleEmitterQuad", &AParticleEmitter::ms_oClass,
                                       AParticleEmitterQuad::CreateTObject,
                                       AParticleEmitterQuad::CreateTObjectInPlace,
                                       AParticleEmitterQuad::InitialiseClass,
                                       AParticleEmitterQuad::DeinitialiseClass, 0x10000,
                                       sizeof(AParticleEmitterQuad), 4);

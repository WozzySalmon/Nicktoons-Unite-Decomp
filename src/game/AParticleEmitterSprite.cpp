// Unit 0x7F236B6C-0x7F237CD4 (was game/AParticleEmitterSprite.cpp):
// AParticleEmitterSprite (include/game/AParticleEmitterSprite.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AParticleEmitterSprite.h"
#include "game/AParticleEmitStrategy.h"
#include "game/ARandom.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/AAnimationBreakpointParticles.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector3.h"
#include "toshi/Helpers.h"

TClass *AParticleEmitterSprite::GetClass() const { return &ms_oClass; }

TObject *AParticleEmitterSprite::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AParticleEmitterSprite(); }

void AParticleEmitterSprite::InitialiseClass() {}
void AParticleEmitterSprite::DeinitialiseClass() {}

TObject *AParticleEmitterSprite::CreateTObject() { return new (g_apPoolBlocks[0]) AParticleEmitterSprite(); }

AParticleEmitterSprite::AParticleEmitterSprite() {}

AParticle *AParticleEmitterSprite::EmitParticle(TFLOAT a_fUnused)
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
        vDirection *= pRandom->GetFloatBetween(fMin, fMax);
    pParticle->m_vVelocity = vDirection;

    vPosition += vDirection * a_fUnused;

    if (m_pData->m_iInBox == 0) {
        pParticle->SetPositionRef(vPosition);
    } else {
        TVector4 vRandom;
        vRandom.Multiply(m_pData->m_avEmitAxes[0], pRandom->GetFloat());
        TVector4 vScaled;
        vScaled.Multiply(m_pData->m_avEmitAxes[1], pRandom->GetFloat());
        vRandom.Lerp4(vRandom, vScaled, pRandom->GetFloat());
        vRandom.Add(m_pData->m_avEmitPositions[0]);
        pParticle->SetPositionRef(vRandom);
    }

    fMin = m_pData->m_pType->m_afSize[0];
    fMax = m_pData->m_pType->m_afSize[1];
    pParticle->m_fSize = pRandom->GetFloatBetween(fMin, fMax);

    fMin = m_pData->m_pType->m_afLifeTime[0];
    fMax = m_pData->m_pType->m_afLifeTime[1];
    if (fMin == -1.0f && fMax == -1.0f)
        pParticle->m_fLifeTime = fMax;
    else
        pParticle->m_fLifeTime = pRandom->GetFloatBetween(fMin, fMax);

    TINT iIndex;
    if ((m_pData->m_pType->m_uiFlags & 2) || m_pData->m_pType->m_oFrames.IsEmpty() == TTRUE)
        iIndex = 0;
    else
        iIndex = pRandom->GetInt(m_pData->m_pType->m_oFrames.Size());
    pParticle->m_iFrame = iIndex;

    fMin = m_pData->m_pType->m_afInitAngle[4];
    fMax = m_pData->m_pType->m_afInitAngle[5];
    TFLOAT fScale = pRandom->GetFloatBetween(fMin, fMax);
    // A sprite turns only about z: x and y stay 0.
    pParticle->SetAngles(0.0f, 0.0f, fScale);

    fMin = m_pData->m_pType->m_afInitAngularSpeed[4];
    fMax = m_pData->m_pType->m_afInitAngularSpeed[5];
    TFLOAT fRotation = pRandom->GetFloatBetween(fMin, fMax);
    pParticle->SetAngularSpeed(0.0f, 0.0f, fRotation);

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

    if (m_pData->m_pType->m_uiFlags & 8) {
        pParticle->m_uiFlags |= 4;
        const TFLOAT *pScale = &m_pData->m_pType->m_vAxis.x;
        TFLOAT *pOut = &pParticle->m_fUnk6C;
        for (TINT i = 0; i < 4; i++)
            pOut[i] = pScale[i];
    } else {
        pParticle->m_uiFlags |= 1;
    }
    return pParticle;
}

TINT AParticleEmitterSprite::GetParticleCorners(AParticle *a_pParticle, void *a_pUnused, TVector4 &a_rCorner0,
                                   TVector4 &a_rCorner1, TVector4 &a_rCorner2, TVector4 &a_rCorner3,
                                   TFLOAT a_fUnk)
{
    TVector4 vPosition = a_pParticle->m_vPosition;
    if (m_pData->m_pType->m_uiFlags & 0x10) {
        TVector4 vOrigin = m_pData->m_pSystem->m_vPosition;
        vPosition += vOrigin;
    }

    if (a_pParticle->m_uiFlags & 4) {
        TFLOAT fHalf = a_pParticle->m_fSize * 0.5f;
        a_rCorner0.AsVector3().Set(-fHalf, fHalf, 0.0f);
        a_rCorner2.AsVector3().Set(fHalf, fHalf, 0.0f);
        a_rCorner1.AsVector3().Set(-fHalf, -fHalf, 0.0f);
        a_rCorner3.AsVector3().Set(fHalf, -fHalf, 0.0f);

        TVector4 vRotation = a_pParticle->GetAngles();
        a_rCorner0.AsVector3().RotateZ(vRotation.z);
        a_rCorner2.AsVector3().RotateZ(vRotation.z);
        a_rCorner1.AsVector3().RotateZ(vRotation.z);
        a_rCorner3.AsVector3().RotateZ(vRotation.z);

        // The four floats at 0x6C are the particle's facing axis.
        TVector4 vAxis;
        a_pParticle->GetUnk6C(vAxis);
        TVector4 vCameraDir =
            ACameraManager::ms_pSingleton->GetCurrentCamera()->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
        vCameraDir.x = -vCameraDir.x;
        vCameraDir.y = -vCameraDir.y;
        vCameraDir.z = -vCameraDir.z;
        vCameraDir.w = 1.0f;

        TMatrix44 oMatrix;
        if (TMath::Abs(TVector4::DotProduct3(vAxis, vCameraDir)) > 0.99f) {
            oMatrix = ACameraManager::ms_pSingleton->GetCurrentCamera()->m_oMatrix.m_mMatrix;
        } else {
            oMatrix.LookAtDirection(vAxis, vCameraDir);
        }

        oMatrix.GetTranslation() = vPosition;
        TSwapValues(oMatrix.AsBasisVector4(BASISVECTOR_UP), oMatrix.AsBasisVector4(BASISVECTOR_FORWARD));
        TVector4 &rRight = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
        rRight.x = -rRight.x;
        rRight.y = -rRight.y;
        rRight.z = -rRight.z;

        TMatrix44::TransformVector(a_rCorner0.AsVector3(), oMatrix, a_rCorner0.AsVector3());
        TMatrix44::TransformVector(a_rCorner2.AsVector3(), oMatrix, a_rCorner2.AsVector3());
        TMatrix44::TransformVector(a_rCorner1.AsVector3(), oMatrix, a_rCorner1.AsVector3());
        TMatrix44::TransformVector(a_rCorner3.AsVector3(), oMatrix, a_rCorner3.AsVector3());
        return 0;
    }

    TFLOAT fSize = TMath::Lerp(0.70710678f, 1.0f, 2.0f * TMath::Abs(a_fUnk - 0.5f)) * a_pParticle->m_fSize;
    AParticleManager *pManager = AParticleManager::ms_pSingleton;
    TVector4 v0, v1, v2, v3;
    v0.Multiply(pManager->m_vCornerBottomLeft, fSize);
    v2.Multiply(pManager->m_vCornerTopLeft, fSize);
    v1.Multiply(pManager->m_vCornerBottomRight, fSize);
    v3.Multiply(pManager->m_vCornerTopRight, fSize);
    a_rCorner1.AsVector3() = (v0 + vPosition).AsVector3();
    a_rCorner0.AsVector3() = (v2 + vPosition).AsVector3();
    a_rCorner3.AsVector3() = (v1 + vPosition).AsVector3();
    a_rCorner2.AsVector3() = (v3 + vPosition).AsVector3();
    return 1;
}

TClass AParticleEmitterSprite::ms_oClass("AParticleEmitterSprite", &AParticleEmitter::ms_oClass,
                                         AParticleEmitterSprite::CreateTObject,
                                         AParticleEmitterSprite::CreateTObjectInPlace,
                                         AParticleEmitterSprite::InitialiseClass,
                                         AParticleEmitterSprite::DeinitialiseClass, 0x10000,
                                         sizeof(AParticleEmitterSprite), 4);

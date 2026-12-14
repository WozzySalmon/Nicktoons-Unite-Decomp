// Unit 0x7F236B6C-0x7F237CD4 (was game/Unk7F236B6C.cpp):
// AParticleEmitterSprite (include/game/AParticleEmitterSprite.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AParticleEmitterSprite.h"
#include "game/AParticleEmitStrategy.h"
#include "game/ARandom.h"
#include "game/TUnk80195670.h"
#include "game/AAnimationBreakpointParticles.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector3.h"
#include "toshi/Helpers.h"

TClass *AParticleEmitterSprite::GetClass() const { return &ms_oClass; }

TObject *AParticleEmitterSprite::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AParticleEmitterSprite(); }

void AParticleEmitterSprite::InitialiseClass() {}
void AParticleEmitterSprite::DeinitialiseClass() {}

TObject *AParticleEmitterSprite::CreateTObject() { return new (g_pUnk800E86D0[0]) AParticleEmitterSprite(); }

AParticleEmitterSprite::AParticleEmitterSprite() {}

AParticle *AParticleEmitterSprite::Unk7(TFLOAT a_fUnused)
{
    if (Unk7F233F84() == 0)
        return TNULL;

    AParticle *pParticle = Unk7F233E44();
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    if (!pParticle)
        return TNULL;

    TVector4 vDirection;
    TVector4 vPosition;
    TVector4 vRandom;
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
        pParticle->m_vUnk10 = vPosition;
    } else {
        vRandom.Multiply(m_pUnkC->m_avUnk50[0], pRandom->GetFloat());
        TVector4 vScaled;
        vScaled.Multiply(m_pUnkC->m_avUnk50[1], pRandom->GetFloat());
        vRandom.Lerp4(vRandom, vScaled, pRandom->GetFloat());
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

    T2DList<TUnk7F234350> &oTest = m_pUnkC->m_pUnk4->m_oUnkD0;
    pParticle->m_iUnk60 =
        ((m_pUnkC->m_pUnk4->m_uiUnkDC & 2) || oTest.IsEmpty() == TTRUE) ? 0 : pRandom->GetInt(oTest.Size());

    TFLOAT fMinAngle = m_pUnkC->m_pUnk4->m_afInitAngle[4];
    TFLOAT fMaxAngle = m_pUnkC->m_pUnk4->m_afInitAngle[5];
    TFLOAT fScale = fMinAngle + (fMaxAngle - fMinAngle) * pRandom->GetFloat();
    if (pParticle->m_uiUnk68 & 1) {
        pParticle->m_vUnk40.z = fScale;
    } else if (!(pParticle->m_uiUnk68 & 4)) {
        pParticle->m_vUnk40.y = 0.0f;
        pParticle->m_vUnk40.z = fScale;
        pParticle->m_vUnk40.x = 0.0f;
    }

    TFLOAT fMinSpeed = m_pUnkC->m_pUnk4->m_afInitAngularSpeed[4];
    TFLOAT fMaxSpeed = m_pUnkC->m_pUnk4->m_afInitAngularSpeed[5];
    TFLOAT fRotation = fMinSpeed + (fMaxSpeed - fMinSpeed) * pRandom->GetFloat();
    if (pParticle->m_uiUnk68 & 1) {
        pParticle->m_vUnk30.z = fRotation;
    } else if (!(pParticle->m_uiUnk68 & 4)) {
        pParticle->m_vUnk30.y = 0.0f;
        pParticle->m_vUnk30.z = fRotation;
        pParticle->m_vUnk30.x = 0.0f;
    }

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
        pParticle->m_uiColour = ((TINT)((TINT)(uiToA - uiFromA) * fT) + uiFromA) << 24 |
                                ((TINT)((TINT)(uiToB - uiFromB) * fT) + uiFromB) << 16 |
                                ((TINT)((TINT)(uiToC - uiFromC) * fT) + uiFromC) << 8 |
                                ((TINT)((TINT)(uiToD - uiFromD) * fT) + uiFromD);
    }

    if (m_pUnkC->m_pUnk4->m_uiUnkDC & 8) {
        pParticle->m_uiUnk68 |= 4;
        const TFLOAT *pScale = &m_pUnkC->m_pUnk4->m_vUnkC0.x;
        TFLOAT *pOut = &pParticle->m_fUnk6C;
        for (TINT i = 0; i < 4; i++)
            pOut[i] = pScale[i];
    } else {
        pParticle->m_uiUnk68 |= 1;
    }
    return pParticle;
}

TINT AParticleEmitterSprite::Unk10(AParticle *a_pParticle, void *a_pUnused, TVector4 &a_rCorner0,
                                   TVector4 &a_rCorner1, TVector4 &a_rCorner2, TVector4 &a_rCorner3,
                                   TFLOAT a_fUnk)
{
    TVector4 vPosition = a_pParticle->m_vUnk10;
    if (m_pUnkC->m_pUnk4->m_uiUnkDC & 0x10) {
        TVector4 vOrigin = m_pUnkC->m_pUnk0->m_vPosition;
        vPosition += vOrigin;
    }

    if (a_pParticle->m_uiUnk68 & 4) {
        TFLOAT fHalf = a_pParticle->m_fUnk5C * 0.5f;
        a_rCorner0.AsVector3().Set(-fHalf, fHalf, 0.0f);
        a_rCorner2.AsVector3().Set(fHalf, fHalf, 0.0f);
        a_rCorner1.AsVector3().Set(-fHalf, -fHalf, 0.0f);
        a_rCorner3.AsVector3().Set(fHalf, -fHalf, 0.0f);

        TVector4 vRotation = a_pParticle->GetUnk40();
        a_rCorner0.AsVector3().RotateZ(vRotation.z);
        a_rCorner2.AsVector3().RotateZ(vRotation.z);
        a_rCorner1.AsVector3().RotateZ(vRotation.z);
        a_rCorner3.AsVector3().RotateZ(vRotation.z);

        // The four floats at 0x6C are the particle's facing axis.
        TVector4 vAxis;
        a_pParticle->GetUnk6C(vAxis);
        TVector4 vCameraDir =
            TUnk80195670::ms_pSingleton->GetUnk4()->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
        vCameraDir.x = -vCameraDir.x;
        vCameraDir.y = -vCameraDir.y;
        vCameraDir.z = -vCameraDir.z;
        vCameraDir.w = 1.0f;

        TMatrix44 oMatrix;
        if (!(TMath::Abs(TVector4::DotProduct3(vAxis, vCameraDir)) <= 0.99f)) {
            oMatrix = TUnk80195670::ms_pSingleton->GetUnk4()->m_oMatrix.m_mMatrix;
        } else {
            oMatrix.Unk7F2933F8(vAxis, vCameraDir);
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

    TFLOAT fSize = TMath::Lerp(0.70710678f, 1.0f, 2.0f * TMath::Abs(a_fUnk - 0.5f)) * a_pParticle->m_fUnk5C;
    TUnk7F21D4E8 *pManager = TUnk7F21D4E8::ms_pSingleton;
    TVector4 v0, v1, v2, v3;
    v0.Multiply(pManager->m_vUnkF0, fSize);
    v2.Multiply(pManager->m_vUnk110, fSize);
    v1.Multiply(pManager->m_vUnk100, fSize);
    v3.Multiply(pManager->m_vUnk120, fSize);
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

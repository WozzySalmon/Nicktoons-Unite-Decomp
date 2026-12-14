// Unit 0x7F234504-0x7F235448 (was game/Unk7F234504.cpp):
// AParticleEmitterMesh (include/game/AParticleEmitterMesh.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AParticleEmitterMesh.h"
#include "game/AParticleSystemGeneric.h"
#include "game/AParticleEmitStrategy.h"
#include "game/ARandom.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TSkeleton.h"
#include "toshi/TManagedModel.h"
#include "toshi/TModel.h"
#include "game/TUnk7F2352D8.h"


TClass *AParticleEmitterMesh::GetClass() const { return &ms_oClass; }

TObject *AParticleEmitterMesh::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AParticleEmitterMesh(); }

void AParticleEmitterMesh::InitialiseClass() {}
void AParticleEmitterMesh::DeinitialiseClass() {}

TObject *AParticleEmitterMesh::CreateTObject() { return new (g_pUnk800E86D0[0]) AParticleEmitterMesh(); }

AParticleEmitterMesh::AParticleEmitterMesh() {}

AParticleEmitterMesh::~AParticleEmitterMesh() {}

void AParticleEmitterMesh::Unk6(TFLOAT a_fDeltaTime) { AParticleEmitter::Unk6(a_fDeltaTime); }

AParticle *AParticleEmitterMesh::Unk7(TFLOAT a_fUnused)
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
        const TVector4 &rOrigin = m_pUnkC->m_pUnk0->m_vPosition;
        vPosition.x -= rOrigin.x;
        vPosition.y -= rOrigin.y;
        vPosition.z -= rOrigin.z;
    }

    TFLOAT fMin = m_pUnkC->m_afUnk70[0];
    TFLOAT fMax = m_pUnkC->m_afUnk70[1];
    if (fMin == -1.0f || fMax == -1.0f) {
        fMin = m_pUnkC->m_pUnk4->m_afInitSpeed[0];
        fMax = m_pUnkC->m_pUnk4->m_afInitSpeed[1];
    }
    vDirection.Multiply(fMin == fMax ? fMin : fMin + (fMax - fMin) * pRandom->GetFloat());
    pParticle->m_vUnk20 = vDirection;

    TVector4 vScaled;
    vScaled.Multiply(vDirection, a_fUnused);
    vPosition.Add(vScaled);

    if (m_pUnkC->m_iUnk14 == 0) {
        pParticle->m_vUnk10 = vPosition;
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

    TFLOAT fMinScale = m_pUnkC->m_pUnk4->m_afInitAngle[4];
    TFLOAT fMaxScale = m_pUnkC->m_pUnk4->m_afInitAngle[5];
    TFLOAT fScale1 = fMinScale + (fMaxScale - fMinScale) * pRandom->GetFloat();
    TFLOAT fScale2 = fMinScale + (fMaxScale - fMinScale) * pRandom->GetFloat();
    TFLOAT fScale3 = fMinScale + (fMaxScale - fMinScale) * pRandom->GetFloat();
    if (!(pParticle->m_uiUnk68 & 1) && !(pParticle->m_uiUnk68 & 4)) {
        pParticle->m_vUnk40.x = fScale1;
        pParticle->m_vUnk40.y = fScale2;
    }
    if ((pParticle->m_uiUnk68 & 1) || (pParticle->m_uiUnk68 & 4))
        pParticle->m_vUnk40.z = fScale3;

    TFLOAT fRotMin1 = m_pUnkC->m_pUnk4->m_afInitAngularSpeed[0];
    TFLOAT fRotMax1 = m_pUnkC->m_pUnk4->m_afInitAngularSpeed[1];
    TFLOAT fRotMin2 = m_pUnkC->m_pUnk4->m_afInitAngularSpeed[2];
    TFLOAT fRotMax2 = m_pUnkC->m_pUnk4->m_afInitAngularSpeed[3];
    TFLOAT fRotMin3 = m_pUnkC->m_pUnk4->m_afInitAngularSpeed[4];
    TFLOAT fRotMax3 = m_pUnkC->m_pUnk4->m_afInitAngularSpeed[5];
    TFLOAT fRot1 = fRotMin1 + (fRotMax1 - fRotMin1) * pRandom->GetFloat();
    TFLOAT fRot2 = fRotMin2 + (fRotMax2 - fRotMin2) * pRandom->GetFloat();
    TFLOAT fRot3 = fRotMin3 + (fRotMax3 - fRotMin3) * pRandom->GetFloat();
    if (!(pParticle->m_uiUnk68 & 1) && !(pParticle->m_uiUnk68 & 4)) {
        pParticle->m_vUnk30.x = fRot1;
        pParticle->m_vUnk30.y = fRot2;
    }
    if ((pParticle->m_uiUnk68 & 1) || (pParticle->m_uiUnk68 & 4))
        pParticle->m_vUnk30.z = fRot3;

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
    return pParticle;
}

void AParticleEmitterMesh::Unk9()
{
    TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
    AParticle *pParticle;
    TFLOAT fAlpha = pContext->m_fUnk3B0;
    TFLOAT fUnusedLife = -1.0f;

    pParticle = (AParticle *)(((char *)this + 0x10) + 4);
    m_pUnkC->m_pUnk4->m_pUnkE4->UpdateState();
    pContext->m_uiClipFlags = 0x3F;
    pContext->m_pCurrentSkeletonInstance = m_pUnkC->m_pUnk4->m_pUnkE4;

    while ((char *)pParticle != (char *)this + 0xC) {
        if (pParticle != TNULL) {
            if (!(pParticle->m_fLifeTime == fUnusedLife) && !(pParticle->m_fAge >= pParticle->m_fLifeTime)) {
                TMatrix44 oMatrix = TMatrix44::IDENTITY;
                oMatrix.RotateX(pParticle->m_vUnk40.x);
                oMatrix.RotateY(pParticle->m_vUnk40.y);
                oMatrix.RotateZ(pParticle->m_vUnk40.z);
                TMatrix44 oResult;
                oResult.Multiply(pContext->m_oWorldViewMatrix, oMatrix);
                pContext->SetModelViewMatrix(oResult);
                pContext->m_fUnk3B0 = pParticle->GetAlpha();

                char *pManager = (char *)m_pUnkC->m_pUnk4->m_pUnkE0->GetModel() + 0x20;
                TINT iNum = *(TINT *)(pManager + 0x10);
                for (TUINT i = 0; i < iNum; i++) {
                    TUnk7F2352D8 *pListener = *(TUnk7F2352D8 **)(*(char **)(pManager + 0x14) + i * 4);
                    pListener->Unk6(oResult);
                }
            }
            pParticle = (AParticle *)*(void **)((char *)pParticle + 8);
        }
    }
    pContext->m_fUnk3B0 = fAlpha;
}

TINT AParticleEmitterMesh::Unk10(AParticle *a_pParticle, void *a_pUnused, TVector4 &a_rCorner0,
                                 TVector4 &a_rCorner1, TVector4 &a_rCorner2, TVector4 &a_rCorner3, TFLOAT a_fUnk)
{
    return 0;
}

TClass AParticleEmitterMesh::ms_oClass("AParticleEmitterMesh", &AParticleEmitter::ms_oClass,
                                       AParticleEmitterMesh::CreateTObject,
                                       AParticleEmitterMesh::CreateTObjectInPlace,
                                       AParticleEmitterMesh::InitialiseClass,
                                       AParticleEmitterMesh::DeinitialiseClass, 0x10000,
                                       sizeof(AParticleEmitterMesh), 4);

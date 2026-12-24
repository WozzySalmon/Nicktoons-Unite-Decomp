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
#include "toshi/TMesh.h"


TClass *AParticleEmitterMesh::GetClass() const { return &ms_oClass; }

TObject *AParticleEmitterMesh::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AParticleEmitterMesh(); }

void AParticleEmitterMesh::InitialiseClass() {}
void AParticleEmitterMesh::DeinitialiseClass() {}

TObject *AParticleEmitterMesh::CreateTObject() { return new (g_pUnk800E86D0[0]) AParticleEmitterMesh(); }

AParticleEmitterMesh::AParticleEmitterMesh() {}

AParticleEmitterMesh::~AParticleEmitterMesh() {}

void AParticleEmitterMesh::Update(TFLOAT a_fDeltaTime) { AParticleEmitter::Update(a_fDeltaTime); }

AParticle *AParticleEmitterMesh::EmitParticle(TFLOAT a_fUnused)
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
    AParticleEmitStrategy *pStrategy = (AParticleEmitStrategy *)m_pUnkC->m_pUnk4->m_pEmitStrategy;
    if (pStrategy) {
        pStrategy->PickDirectionAndPosition(this, &vDirection, &vPosition);
    } else {
        m_pUnkC->m_pSystem->GetPosition(vPosition);
        vDirection = m_pUnkC->m_vVelocity;
    }

    if (m_pUnkC->m_pUnk4->m_uiFlags & 0x10) {
        TVector4 vOrigin = m_pUnkC->m_pSystem->m_vPosition;
        vPosition -= vOrigin;
    }

    TFLOAT fMin, fMax;
    if (m_pUnkC->m_afSizeOverride[0] != -1.0f && m_pUnkC->m_afSizeOverride[1] != -1.0f) {
        fMin = m_pUnkC->m_afSizeOverride[0];
        fMax = m_pUnkC->m_afSizeOverride[1];
    } else {
        fMin = m_pUnkC->m_pUnk4->m_afInitSpeed[0];
        fMax = m_pUnkC->m_pUnk4->m_afInitSpeed[1];
    }
    if (fMin == fMax)
        vDirection *= fMin;
    else
        vDirection *= pRandom->GetFloatBetween(fMin, fMax);
    pParticle->m_vUnk20 = vDirection;

    vPosition += vDirection * a_fUnused;

    if (m_pUnkC->m_iInBox == 0) {
        pParticle->SetUnk10(vPosition);
    } else {
        TVector4 vRandom;
        vRandom.Multiply(m_pUnkC->m_avUnk50[0], pRandom->GetFloat());
        TVector4 vRandom2;
        vRandom2.Multiply(m_pUnkC->m_avUnk50[1], pRandom->GetFloat());
        vRandom.Lerp4(vRandom, vRandom2, pRandom->GetFloat());
        vRandom.Add(m_pUnkC->m_avUnk20[0]);
        pParticle->SetUnk10(vRandom);
    }

    fMin = m_pUnkC->m_pUnk4->m_afSize[0];
    fMax = m_pUnkC->m_pUnk4->m_afSize[1];
    pParticle->m_fUnk5C = pRandom->GetFloatBetween(fMin, fMax);

    fMin = m_pUnkC->m_pUnk4->m_afLifeTime[0];
    fMax = m_pUnkC->m_pUnk4->m_afLifeTime[1];
    if (fMin == -1.0f && fMax == -1.0f)
        pParticle->m_fLifeTime = fMax;
    else
        pParticle->m_fLifeTime = pRandom->GetFloatBetween(fMin, fMax);

    TFLOAT fMinScale = m_pUnkC->m_pUnk4->m_afInitAngle[4];
    TFLOAT fMaxScale = m_pUnkC->m_pUnk4->m_afInitAngle[5];
    TFLOAT fScale1 = pRandom->GetFloatBetween(fMinScale, fMaxScale);
    TFLOAT fScale2 = pRandom->GetFloatBetween(fMinScale, fMaxScale);
    TFLOAT fScale3 = pRandom->GetFloatBetween(fMinScale, fMaxScale);
    if (pParticle->m_uiFlags & 1) {
        pParticle->m_vUnk40.z = fScale3;
    } else if (!(pParticle->m_uiFlags & 4)) {
        pParticle->m_vUnk40.x = fScale1;
        pParticle->m_vUnk40.y = fScale2;
        pParticle->m_vUnk40.z = fScale3;
    }

    fMin = m_pUnkC->m_pUnk4->m_afInitAngularSpeed[0];
    fMax = m_pUnkC->m_pUnk4->m_afInitAngularSpeed[1];
    TFLOAT fRotMin2 = m_pUnkC->m_pUnk4->m_afInitAngularSpeed[2];
    TFLOAT fRotMax2 = m_pUnkC->m_pUnk4->m_afInitAngularSpeed[3];
    TFLOAT fRotMin3 = m_pUnkC->m_pUnk4->m_afInitAngularSpeed[4];
    TFLOAT fRotMax3 = m_pUnkC->m_pUnk4->m_afInitAngularSpeed[5];
    TFLOAT fRot1 = pRandom->GetFloatBetween(fMin, fMax);
    TFLOAT fRot2 = pRandom->GetFloatBetween(fRotMin2, fRotMax2);
    TFLOAT fRot3 = pRandom->GetFloatBetween(fRotMin3, fRotMax3);
    if (pParticle->m_uiFlags & 1) {
        pParticle->m_vUnk30.z = fRot3;
    } else if (!(pParticle->m_uiFlags & 4)) {
        pParticle->m_vUnk30.x = fRot1;
        pParticle->m_vUnk30.y = fRot2;
        pParticle->m_vUnk30.z = fRot3;
    }

    TUINT32 uiFrom = m_pUnkC->m_pUnk4->m_uiStartColour;
    TUINT32 uiTo = m_pUnkC->m_pUnk4->m_uiEndColour;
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
    return pParticle;
}

// Draws each live particle's mesh: the model's first level of detail, with
// the particle's rotation and position on top of the world-view matrix.
void AParticleEmitterMesh::Render()
{
    TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
    TNodeList<AParticle>::Iterator it = TNULL;
    TMatrix44 &rWorldView = pContext->m_oWorldViewMatrix;
    TFLOAT fAlpha = pContext->m_fAlphaBlend;
    TModelLOD &rLOD = m_pUnkC->m_pUnk4->m_pModel->GetModel()->m_LODs[0];

    m_pUnkC->m_pUnk4->m_pSkeleton->UpdateState();
    pContext->m_pCurrentSkeletonInstance = m_pUnkC->m_pUnk4->m_pSkeleton;
    pContext->m_uiClipFlags = 0x3F;

    for (it = m_oParticleList.Begin(); it != m_oParticleList.End(); it++) {
        TBOOL bDead;
        if (it->m_fLifeTime != -1.0f)
            bDead = it->m_fAge >= it->m_fLifeTime;
        else
            bDead = TFALSE;
        if (bDead)
            continue;

        TMatrix44 oMatrix = TMatrix44::IDENTITY;
        oMatrix.RotateX(it->m_vUnk40.x);
        oMatrix.RotateY(it->m_vUnk40.y);
        oMatrix.RotateZ(it->m_vUnk40.z);
        oMatrix.SetTranslation(it->m_vUnk10);
        TMatrix44 oModelView;
        oModelView.Multiply(rWorldView, oMatrix);
        pContext->SetModelViewMatrix(oModelView);
        pContext->m_fAlphaBlend = it->GetAlpha();

        for (TINT i = 0; i < rLOD.iNumMeshes; i++)
            rLOD.ppMeshes[i]->Render();
    }
    pContext->m_uiClipFlags = 0x3F;
    pContext->m_fAlphaBlend = fAlpha;
}

TINT AParticleEmitterMesh::GetParticleCorners(AParticle *a_pParticle, void *a_pUnused, TVector4 &a_rCorner0,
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

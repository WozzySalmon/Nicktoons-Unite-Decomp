// Unit 0x7F2A40E0-0x7F2A4778 (was part of toshi/TCameraObject.cpp):
// TModelSceneObject (include/toshi/TModelSceneObject.h), OpenBarnyard's TSceneObject.

#include <new>
#include "toshi/TModelSceneObject.h"
#include "toshi/TManagedModel.h"
#include "toshi/TModel.h"
#include "toshi/TCameraObject.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TMemory.h"
#include "toshi/TRenderName.h"

// The distances at which the render context's two distance fades start and
// end (OpenBarnyard's).
static TFLOAT s_fContextFade1Start __asm__("s_fContextFade1Start") = 17.0f;
static TFLOAT s_fContextFade1End __asm__("s_fContextFade1End") = 23.0f;
static TFLOAT s_fContextFade2Start __asm__("s_fContextFade2Start") = 19.5f;
static TFLOAT s_fContextFade2End __asm__("s_fContextFade2End") = 23.0f;

// TMath::Max: the code takes the values through references.
template <class T>
static inline const T &SceneMax(const T &a_rA, const T &a_rB)
{
    if (a_rA < a_rB)
        return a_rB;
    return a_rA;
}

// The flags are set to 0 before 3: the zero is kept in a saved register
// across the transform's constructor only in this form.
TModelSceneObject::TModelSceneObject() : m_pModelRef(TNULL), m_pModelInstance(TNULL), m_eFlags(0)
{
    m_fOpacity = 1.0f;
    m_eFlags = FLAGS_SKELETON_UPDATE | FLAGS_DISTANCE_CULLING;
    m_fShadeCoeff = 0.0f;
}

TModelSceneObject::~TModelSceneObject()
{
    DestroyModelInstance();
}

TBOOL TModelSceneObject::Create(TManagedModel *a_pModelRef)
{
    m_eFlags |= FLAGS_HAS_INSTANCE;
    m_pModelRef = a_pModelRef;
    m_pModelInstance = a_pModelRef->GetModel()->CreateInstance();
    m_aTextureStages[0] = 0;
    m_aTextureStages[1] = -1;
    m_aTextureStages[2] = -1;
    m_aTextureStages[3] = -1;
    m_aTextureAlphas[0] = 0x80;
    m_aTextureAlphas[1] = 0;
    m_aTextureAlphas[2] = 0;
    m_aTextureAlphas[3] = 0;
    m_fFadeStart = 0.0f;
    m_fFadeEnd = 0.0f;
    m_fFadeRangeInv = 1.0f;
    return TTRUE;
}

void TModelSceneObject::DestroyModelInstance()
{
    if (m_pModelInstance) {
        m_pModelInstance->Delete();
        m_pModelInstance = TNULL;
        m_eFlags &= ~FLAGS_HAS_INSTANCE;
    }
}

void TModelSceneObject::Update(TFLOAT a_fDeltaTime)
{
    m_pModelInstance->Update(a_fDeltaTime);
}

TSTRIPPED void TModelSceneObject::ResetShadeCoeff()
{
    m_fShadeCoeff = 0.0f;
}

// Turns one of the context's two fades off (the helpers' names are guesses).
static inline void ClearFade(TRenderContext *a_pContext, TUINT32 a_eFlag, TFLOAT &a_rfFade, TFLOAT a_fFade)
{
    a_pContext->m_eFlags &= ~a_eFlag;
    a_rfFade = a_fFade;
}

// Full up to a_fStart, then falling to nothing at a_fEnd.
static inline void SetFade(TRenderContext *a_pContext, TUINT32 a_eFlag, TFLOAT &a_rfFade, TFLOAT a_fDistance,
                           TFLOAT a_fStart, TFLOAT a_fEnd)
{
    if (a_fDistance < a_fEnd) {
        a_pContext->m_eFlags |= a_eFlag;
        if (a_fDistance > a_fStart)
            a_rfFade = 1.0f - (a_fDistance - a_fStart) / (a_fEnd - a_fStart);
        else
            a_rfFade = 1.0f;
    } else {
        ClearFade(a_pContext, a_eFlag, a_rfFade, 0.0f);
    }
}

static inline void TransformSphere(TSphere &a_rSphere, const TMatrix44 &a_rcMatrix)
{
    TMatrix44::TransformVector(a_rSphere.m_Origin, a_rcMatrix, a_rSphere.m_Origin);
}

TBOOL TModelSceneObject::RenderIfVisible()
{
    // CONSTLOCAL: reference FOV for the LOD distance adjustment. The name is a guess.
    const TFLOAT fReferenceFOV = 1.0f;

    if (!IsSkeletonUpdateEnabled())
        return TFALSE;

    TTransformObject *pTransform = &m_TransformObject;
    TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
    const TSphere &rcBounding = m_pModelInstance->GetModel()->m_LODs[0].m_BoundingSphere;
    TUINT32 uiOldClipFlags = pContext->m_uiClipFlags;
    TINT iClipFlags = uiOldClipFlags;

    const TVector3 &rScale = m_TransformObject.m_vScale;
    TVector3 vDiff;
    // DEADLOCAL: 64 bytes at 0x18 of the original's frame that no instruction
    // touches, between vDiff and the sphere; the type and name are guesses.
    TMatrix44 mUnused;
    TSphere oBounding(TVector3(rcBounding.m_Origin.x * rScale.x, rcBounding.m_Origin.y * rScale.y,
                               rcBounding.m_Origin.z * rScale.z),
                      rcBounding.m_fRadius);
    oBounding.m_fRadius *= SceneMax(SceneMax(rScale.x, rScale.y), rScale.z);

    TMatrix44 oMatrix;
    pTransform->GetLocalMatrixImp(oMatrix);
    TransformSphere(oBounding, oMatrix);

    if (oBounding.m_fRadius > 0.0f) {
        iClipFlags = TRenderContext::CullSphereToFrustum(oBounding, pContext->GetWorldPlanes(), uiOldClipFlags, -1);
        if (iClipFlags < 0)
            return TFALSE;
        if (iClipFlags != 0) {
            iClipFlags = TRenderContext::CullSphereToFrustum(oBounding, pContext->GetUnkPlanes(), iClipFlags,
                                                             pContext->m_iClipFlags);
            if (iClipFlags < 0)
                return TFALSE;
        }
    }

    TCameraObject *pCamera = pContext->m_pCamera;
    const TVector3 &rCameraPos = pCamera->GetTransformObject().GetTranslation();
    vDiff.Substract(oBounding.m_Origin, rCameraPos);
    TFLOAT fDistance = vDiff.Magnitude();

    if (m_eFlags & FLAGS_OPACITY) {
        if (m_fOpacity <= 0.0f)
            return TFALSE;
    } else if ((m_eFlags & FLAGS_DISTANCE_CULLING) && fDistance >= m_fFadeStart && m_fFadeStart < m_fFadeEnd &&
               fDistance > m_fFadeEnd) {
        return TFALSE;
    }

    if (m_fFadeStart == m_fFadeEnd) {
        TFLOAT fFar = pCamera->GetFar();
        TFLOAT fNear = pCamera->GetNear();
        TFLOAT fRange = fFar - fNear;
        m_fFadeStart = fRange * 0.2f + fNear;
        m_fFadeEnd = fRange * 0.25f + fNear;
        m_fFadeRangeInv = 1.0f / (m_fFadeEnd - m_fFadeStart);
    }

    TModel *pModel = m_pModelInstance->GetModel();
    TINT iLOD = 0;
    TFLOAT fLODDistance = fDistance;
    TFLOAT fFOV = pContext->m_pCamera->GetFOV();
    if (fFOV < fReferenceFOV)
        fLODDistance = fDistance - (fReferenceFOV - fFOV) * 16.0f;

    for (TINT i = pModel->m_iNumLODs - 1; i > 0; i--) {
        if (fLODDistance > pModel->m_aLODDistances[i - 1]) {
            iLOD = i;
            break;
        }
    }

    if (iLOD >= pModel->m_iNumLODs)
        iLOD = pModel->m_iNumLODs - 1;

    SetFade(pContext, 0x400, pContext->m_vFogParams.w, fDistance, s_fContextFade1Start, s_fContextFade1End);
    SetFade(pContext, 0x800, pContext->m_fDistanceFade, fDistance, s_fContextFade2Start, s_fContextFade2End);

    m_pModelInstance->SetLOD(iLOD);
    pTransform->Push();
    pContext->m_uiClipFlags = iClipFlags;

    TFLOAT fOldShadeCoeff = pContext->m_fShadeCoefficient;
    TFLOAT fOldAlphaBlend = pContext->m_fAlphaBlend;
    pContext->m_fShadeCoefficient = m_fShadeCoeff;

    TBOOL bAlphaBlend = TFALSE;
    if (m_eFlags & FLAGS_OPACITY) {
        pContext->m_fAlphaBlend = m_fOpacity;
        bAlphaBlend = TTRUE;
    }

    m_pModelInstance->Render();

    if (bAlphaBlend)
        pContext->m_fAlphaBlend = fOldAlphaBlend;

    pContext->m_uiClipFlags = uiOldClipFlags;
    pContext->m_fShadeCoefficient = fOldShadeCoeff;
    pTransform->Pop();
    return TTRUE;
}

void TModelSceneObject::Delete()
{
    if (this)
        delete this;
}

void TModelSceneObject::SetTextureStages(TINT8 a_iStage0, TINT8 a_iStage1, TINT8 a_iStage2, TINT8 a_iStage3)
{
    m_aTextureStages[0] = a_iStage0;
    m_aTextureStages[1] = a_iStage1;
    m_aTextureStages[2] = a_iStage2;
    m_aTextureStages[3] = a_iStage3;
}

void TModelSceneObject::SetTextureAlphas(TUINT8 a_uiAlpha0, TUINT8 a_uiAlpha1, TUINT8 a_uiAlpha2, TUINT8 a_uiAlpha3)
{
    m_aTextureAlphas[0] = a_uiAlpha0;
    m_aTextureAlphas[1] = a_uiAlpha1;
    m_aTextureAlphas[2] = a_uiAlpha2;
    m_aTextureAlphas[3] = a_uiAlpha3;
}

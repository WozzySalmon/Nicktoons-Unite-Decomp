// Unit 0x7F2A40E0-0x7F2A4778 (was part of game/Unk7F2A3C18.cpp):
// TUnk7F2A40E0 (include/toshi/Unk7F2A40E0.h), OpenBarnyard's TSceneObject.
// All but RenderIfVisible (fn_7F2A428C) match: the original's stack frame
// is 0x40 bytes bigger and the order of its loads differs.

#include <new>
#include "toshi/Unk7F2A40E0.h"
#include "toshi/TManagedModel.h"
#include "toshi/TModel.h"
#include "toshi/TCameraObject.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TMemory.h"
#include "toshi/TRenderName.h"

// The distances at which the render context's two distance fades start and
// end (OpenBarnyard's).
static TFLOAT s_fContextFade1Start __asm__("lbl_801960C4") = 17.0f;
static TFLOAT s_fContextFade1End __asm__("lbl_801960C8") = 23.0f;
static TFLOAT s_fContextFade2Start __asm__("lbl_801960CC") = 19.5f;
static TFLOAT s_fContextFade2End __asm__("lbl_801960D0") = 23.0f;

// TMath::Max: the code takes the values through references.
template <class T>
static inline const T &SceneMax(const T &a_rA, const T &a_rB)
{
    const T *p = &a_rA;
    if (!(a_rA >= a_rB))
        p = &a_rB;
    return *p;
}

// The flags are set to 0 before 3: the zero is kept in a saved register
// across the transform's constructor only in this form.
TUnk7F2A40E0::TUnk7F2A40E0() : m_pModelRef(TNULL), m_pModelInstance(TNULL), m_eFlags(0)
{
    m_fOpacity = 1.0f;
    m_eFlags = FLAGS_SKELETON_UPDATE | FLAGS_DISTANCE_CULLING;
    m_fShadeCoeff = 0.0f;
}

TUnk7F2A40E0::~TUnk7F2A40E0()
{
    DestroyModelInstance();
}

TBOOL TUnk7F2A40E0::Create(TManagedModel *a_pModelRef)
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

void TUnk7F2A40E0::DestroyModelInstance()
{
    if (m_pModelInstance) {
        m_pModelInstance->Delete();
        m_pModelInstance = TNULL;
        m_eFlags &= ~FLAGS_HAS_INSTANCE;
    }
}

void TUnk7F2A40E0::Update(TFLOAT a_fDeltaTime)
{
    m_pModelInstance->Update(a_fDeltaTime);
}

TSTRIPPED void TUnk7F2A40E0::ResetShadeCoeff()
{
    m_fShadeCoeff = 0.0f;
}

TBOOL TUnk7F2A40E0::RenderIfVisible()
{
    if (!IsSkeletonUpdateEnabled())
        return TFALSE;

    // FRAMEGAP: the original's frame is 64 bytes larger: 0x18..0x57 is never
    // touched (a 64-byte local, a matrix, optimised away), and the camera
    // offset at 0x8 has its own slot below the sphere at 0x58.
    TTransformObject *pTransform = &m_TransformObject;
    TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
    const TSphere &rcBounding = m_pModelInstance->GetModel()->m_LODs[0].m_BoundingSphere;
    TUINT32 uiOldClipFlags = pContext->m_uiClipFlags;
    TINT iClipFlags = uiOldClipFlags;

    TSphere oBounding;
    oBounding.m_Origin = TVector3(rcBounding.m_Origin.x * m_TransformObject.m_vScale.x,
                                  rcBounding.m_Origin.y * m_TransformObject.m_vScale.y,
                                  rcBounding.m_Origin.z * m_TransformObject.m_vScale.z);
    oBounding.m_fRadius = rcBounding.m_fRadius;
    oBounding.m_fRadius *= SceneMax(SceneMax(m_TransformObject.m_vScale.x, m_TransformObject.m_vScale.y),
                                    m_TransformObject.m_vScale.z);

    TMatrix44 oMatrix;
    pTransform->GetLocalMatrixImp(oMatrix);
    TMatrix44::TransformVector(oBounding.m_Origin, oMatrix, oBounding.m_Origin);

    if (!(oBounding.m_fRadius <= 0.0f)) {
        iClipFlags = TRenderContext::CullSphereToFrustum(oBounding, pContext->GetWorldPlanes(), uiOldClipFlags, -1);
        if (iClipFlags < 0)
            return TFALSE;
        if (iClipFlags != 0) {
            iClipFlags = TRenderContext::CullSphereToFrustum(oBounding, pContext->GetUnkPlanes(), iClipFlags,
                                                             pContext->m_iUnkClip);
            if (iClipFlags < 0)
                return TFALSE;
        }
    }

    TCameraObject *pCamera = pContext->m_pCamera;
    const TVector3 &rCameraPos = pCamera->GetTransformObject().GetTranslation();
    TVector3 vDiff;
    vDiff.x = oBounding.m_Origin.x - rCameraPos.x;
    vDiff.y = oBounding.m_Origin.y - rCameraPos.y;
    vDiff.z = oBounding.m_Origin.z - rCameraPos.z;
    TFLOAT fDistance = vDiff.Magnitude();

    if (m_eFlags & FLAGS_OPACITY) {
        if (!(m_fOpacity > 0.0f))
            return TFALSE;
    } else if ((m_eFlags & FLAGS_DISTANCE_CULLING) && !(fDistance < m_fFadeStart) && !(m_fFadeStart >= m_fFadeEnd) &&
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
    if (!(fFOV >= 1.0f))
        fLODDistance = fDistance - (1.0f - fFOV) * 16.0f;

    for (TINT i = pModel->m_iNumLODs - 1; i > 0; i--) {
        if (!(fLODDistance <= pModel->m_aLODDistances[i - 1])) {
            iLOD = i;
            break;
        }
    }

    if (iLOD >= pModel->m_iNumLODs)
        iLOD = pModel->m_iNumLODs - 1;

    if (!(fDistance >= s_fContextFade1End)) {
        pContext->m_eFlags |= 0x400;
        pContext->m_vUnk170.w = (fDistance <= s_fContextFade1Start)
                                  ? 1.0f
                                  : 1.0f - (fDistance - s_fContextFade1Start) /
                                               (s_fContextFade1End - s_fContextFade1Start);
    } else {
        pContext->m_eFlags &= ~0x400;
        pContext->m_vUnk170.w = 0.0f;
    }

    if (!(fDistance >= s_fContextFade2End)) {
        pContext->m_eFlags |= 0x800;
        pContext->m_fUnk3B4 = (fDistance <= s_fContextFade2Start)
                                  ? 1.0f
                                  : 1.0f - (fDistance - s_fContextFade2Start) /
                                               (s_fContextFade2End - s_fContextFade2Start);
    } else {
        pContext->m_eFlags &= ~0x800;
        pContext->m_fUnk3B4 = 0.0f;
    }

    m_pModelInstance->SetLOD(iLOD);
    pTransform->Push();
    pContext->m_uiClipFlags = iClipFlags;

    TFLOAT fOldShadeCoeff = pContext->m_fUnk3B8;
    TFLOAT fOldAlphaBlend = pContext->m_fUnk3B0;
    pContext->m_fUnk3B8 = m_fShadeCoeff;

    TBOOL bAlphaBlend = TFALSE;
    if (m_eFlags & FLAGS_OPACITY) {
        pContext->m_fUnk3B0 = m_fOpacity;
        bAlphaBlend = TTRUE;
    }

    m_pModelInstance->Render();

    if (bAlphaBlend)
        pContext->m_fUnk3B0 = fOldAlphaBlend;

    pContext->m_fUnk3B8 = fOldShadeCoeff;
    pContext->m_uiClipFlags = uiOldClipFlags;
    pTransform->Pop();
    return TTRUE;
}

void TUnk7F2A40E0::Delete()
{
    if (this)
        delete this;
}

void TUnk7F2A40E0::SetTextureStages(TINT8 a_iStage0, TINT8 a_iStage1, TINT8 a_iStage2, TINT8 a_iStage3)
{
    m_aTextureStages[0] = a_iStage0;
    m_aTextureStages[1] = a_iStage1;
    m_aTextureStages[2] = a_iStage2;
    m_aTextureStages[3] = a_iStage3;
}

void TUnk7F2A40E0::SetTextureAlphas(TUINT8 a_uiAlpha0, TUINT8 a_uiAlpha1, TUINT8 a_uiAlpha2, TUINT8 a_uiAlpha3)
{
    m_aTextureAlphas[0] = a_uiAlpha0;
    m_aTextureAlphas[1] = a_uiAlpha1;
    m_aTextureAlphas[2] = a_uiAlpha2;
    m_aTextureAlphas[3] = a_uiAlpha3;
}

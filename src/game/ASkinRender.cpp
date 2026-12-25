// Unit 0x7F054400-0x7F0550E4: RenderSkinInTwoPasses.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AMultiViewportManager.h"
#include "game/ATerrainInterface.h"
#include "game/AModelLighting.h"
#include "game/ASkinRenderData.h"
#include "game/AModelInstance.h"
#include "game/AModel.h"
#include "game/TModelSceneObjectView.h"
#include "game/AFXShaderHAL.h"
#include "game/AWorldShaderHAL.h"
#include "game/ASkinMeshHAL.h"
#include "game/ALightingData.h"
#include "game/AAmbientColour.h"
#include "game/AApplication.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AFreeCamera.h"
#include "toshi/TMath.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TTransformObject.h"
#include "toshi/TSkeleton.h"
#include "toshi/TVector4.h"
#include "toshi/TRenderContext.h"
#include "toshi/TMesh.h"
#include "toshi/TModel.h"

// Other units' functions and data, kept under the original's names.
extern const TFLOAT g_fMaxFloat __asm__("g_fMaxFloat");

extern const TFLOAT g_fEpsilon __asm__("g_fEpsilon");

extern TINT g_iSkinPassMatrixReady __asm__("g_iSkinPassMatrixReady");

extern TINT g_iSkinMatrixReady __asm__("g_iSkinMatrixReady");

extern ALightingData *g_pLightingData __asm__("g_pLightingData");

extern AModelManager *g_pModelManager __asm__("g_pModelManager");

extern AParticleManager *g_pParticleManager __asm__("g_pParticleManager");

extern TMatrix44 g_mSkinPassModelView __asm__("g_mSkinPassModelView");

extern TMatrix44 g_mSkinModelView __asm__("g_mSkinModelView");

extern TMatrix44 g_mSkinLightMatrix __asm__("g_mSkinLightMatrix");

extern TMaterial *g_pSkinMaterial __asm__("g_pSkinMaterial");

void ForEachModel(void *, void (*)(AModel *)) __asm__("ForEachModel__13AModelManagerPFP6AModel_v");

// Mixes two packed colours' channel (shifted right by a_iShift) 255/256 of
// the way from a_uiFrom to a_uiTo.
static inline TINT BlendChannel(TUINT32 a_uiFrom, TUINT32 a_uiTo, TINT a_iShift, TFLOAT a_fT)
{
    TINT iFrom = (a_uiFrom >> a_iShift) & 0xFF;
    TINT iTo = (a_uiTo >> a_iShift) & 0xFF;
    return iFrom + (((iTo - iFrom) * (TINT)(a_fT * 255.0f)) >> 8);
}

// Renders the instance's current LOD in two passes: first with every mesh's
// material set to g_pSkinMaterial, then with the model's (AModelInstance 0x98),
// each under the model-view matrix scaled by the instance's scale; then
// gives the meshes their materials back.
void RenderSkinInTwoPasses(TModelInstance *a_pInstance, ASkinRenderData *a_pData)
{
    TModel *pModel = a_pInstance->m_pModel;
    TSkeletonInstance *pSkeleton = a_pInstance->m_pSkeletonInstance;
    if (g_oTheApp.m_iPaused == 0)
        pSkeleton->UpdateState();
    a_pData->m_pModel->RunCallback();
    TRenderInterface::GetSingleton()->GetCurrentContext()->m_pCurrentSkeletonInstance = pSkeleton;

    TModelLOD &rLOD = pModel->m_LODs[a_pInstance->m_iCurrentLOD];
    if (rLOD.iNumMeshes <= 0)
        return;

    TMesh *pMesh;
    TMaterial *apMaterials[8];
    TMaterial *pFirstMaterial = g_pSkinMaterial;
    TMaterial *pSecondMaterial = (TMaterial *)a_pData->m_pModel->m_aiStages[0];
    for (TINT i = 0; i < rLOD.iNumMeshes; i++) {
        pMesh = rLOD.ppMeshes[i];
        apMaterials[i] = pMesh->m_pMaterial;
    }

    for (TINT iPass = 0; iPass < 2; iPass++) {
        switch (iPass) {
        case 0:
            for (TINT i = 0; i < rLOD.iNumMeshes; i++) {
                pMesh = rLOD.ppMeshes[i];
                pMesh->m_pMaterial = pFirstMaterial;
            }
            break;
        case 1:
            for (TINT i = 0; i < rLOD.iNumMeshes; i++) {
                pMesh = rLOD.ppMeshes[i];
                pMesh->m_pMaterial = pSecondMaterial;
            }
            break;
        }

        if (g_iSkinPassMatrixReady == 0)
            g_iSkinPassMatrixReady = 1;

        TBOOL bScale = a_pData != TNULL;
        if (bScale) {
            TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
            g_mSkinPassModelView = pContext->m_oModelViewMatrix;
            TMatrix44 mScaled = g_mSkinPassModelView;
            mScaled.Scale(*a_pData->m_pScale);
            pContext->SetModelViewMatrix(mScaled);
        }
        for (TINT i = 0; i < rLOD.iNumMeshes; i++)
            rLOD.ppMeshes[i]->Render();
        if (bScale)
            TRenderInterface::GetSingleton()->GetCurrentContext()->SetModelViewMatrix(g_mSkinPassModelView);
    }

    for (TINT i = 0; i < rLOD.iNumMeshes; i++)
        rLOD.ppMeshes[i]->m_pMaterial = apMaterials[i];
}

// The material a mesh uses in state a_riState (the name is a guess). The state is
// read through the reference, which gives the loop's two tests their registers.
template <class Mesh>
static inline TMaterial *GetMeshMaterial(const Mesh *a_pMesh, const TINT &a_riState)
{
    return a_pMesh->m_apMaterials[a_riState];
}

// The normal render callback: sets the lights from the instance's ambient
// (m_vUnk60), sun (m_vUnk70 direction, m_vUnk80 colour) and extra (m_vUnk50)
// colours, over the defaults in g_pLightingData, then renders the LOD under the
// model-view matrix scaled by the instance's scale. Skin meshes take the
// material the instance picks (0xA8); effects meshes too, blending into a
// second one's texture (0xAC) by m_fUnkB0.


void RenderWithSkin(TModelInstance *a_pInstance, ASkinRenderData *a_pData)
{
    TModel *pModel = a_pInstance->m_pModel;
    TSkeletonInstance *pSkeleton = a_pInstance->m_pSkeletonInstance;
    if (g_oTheApp.m_iPaused == 0)
        pSkeleton->UpdateState();
    a_pData->m_pModel->RunCallback();
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    TRenderContext *pContext = pRenderer->GetCurrentContext();
    pContext->m_pCurrentSkeletonInstance = pSkeleton;
    TModelLOD &rLOD = pModel->m_LODs[a_pInstance->m_iCurrentLOD];
    if (rLOD.iNumMeshes <= 0)
        return;

    {
        TMatrix44 mColour = g_mSkinLightMatrix;
        TVector4 vAmbient;
        ALightingData *pDefaults = g_pLightingData;
        TUINT32 uiAmbient = pDefaults->m_uiDest1;
        TUINT32 uiSun = pDefaults->m_uiDest2;
        TINT iAmbientR = BlendChannel(uiAmbient, pDefaults->m_uiSource0, 24, 1.0f);
        TINT iAmbientG = BlendChannel(uiAmbient, pDefaults->m_uiSource0, 16, 1.0f);
        TINT iAmbientB = BlendChannel(uiAmbient, pDefaults->m_uiSource0, 8, 1.0f);
        TINT iSunR = BlendChannel(uiSun, pDefaults->m_uiDest0, 24, 1.0f);
        TINT iSunG = BlendChannel(uiSun, pDefaults->m_uiDest0, 16, 1.0f);
        TINT iSunB = BlendChannel(uiSun, pDefaults->m_uiDest0, 8, 1.0f);

        const TVector4 &rAmbient = a_pData->m_pModel->m_vAmbientColour;
        if (rAmbient.MagnitudeSq() > g_fEpsilon) {
            iAmbientR = (TINT)(rAmbient.x * 255.0f);
            iAmbientG = (TINT)(rAmbient.y * 255.0f);
            iAmbientB = (TINT)(rAmbient.z * 255.0f);
        }

        TBOOL bSun = TTRUE;
        const TVector4 &rSun = a_pData->m_pModel->m_vSunColour;
        if (rSun.MagnitudeSq() > g_fEpsilon) {
            iSunR = (TINT)(rSun.x * 255.0f);
            iSunG = (TINT)(rSun.y * 255.0f);
            iSunB = (TINT)(rSun.z * 255.0f);
            TMatrix44 mDirection = g_mSkinLightMatrix;
            TVector4 vDirection = a_pData->m_pModel->m_vSunDirection;
            vDirection.w = 0.0f;
            vDirection.Normalise();
            mDirection.SetBasisVector4(BASISVECTOR_RIGHT, vDirection);
            pRenderer->SetLightDirectionMatrix(mDirection);
        } else {
            ARenderer::SetSunLight();
            bSun = TFALSE;
        }

        const TVector4 &rExtra = a_pData->m_pModel->m_vHitColour;
        if (rExtra.MagnitudeSq() > g_fEpsilon) {
            bSun = TTRUE;
            TINT iRed = TMath::Round(rExtra.x * 255.0f);
            TINT iGreen = TMath::Round(rExtra.y * 255.0f);
            TINT iBlue = TMath::Round(rExtra.z * 255.0f);
            iAmbientR += iRed;
            TMath::Clip(iAmbientR, 0, 255);
            iAmbientG += iGreen;
            TMath::Clip(iAmbientG, 0, 255);
            iAmbientB += iBlue;
            TMath::Clip(iAmbientB, 0, 255);
            iSunR += iRed;
            TMath::Clip(iSunR, 0, 255);
            iSunG += iGreen;
            TMath::Clip(iSunG, 0, 255);
            iSunB += iBlue;
            TMath::Clip(iSunB, 0, 255);
        }

        vAmbient.Set(iAmbientR, iAmbientG, iAmbientB, 0.0f);
        vAmbient.Multiply(1.0f / 255.0f);
        pContext->SetAmbientColour(vAmbient);
        if (bSun) {
            TVector4 &rColour = mColour.AsBasisVector4(BASISVECTOR_RIGHT);
            rColour.Set(iSunR, iSunG, iSunB, 0.0f);
            rColour.Multiply(1.0f / 255.0f);
            pRenderer->SetLightColourMatrix(mColour);
        }
    }

    if (g_iSkinMatrixReady == 0)
        g_iSkinMatrixReady = 1;

    if (a_pData) {
        TRenderContext *pCurrent = TRenderInterface::GetSingleton()->GetCurrentContext();
        g_mSkinModelView = pCurrent->m_oModelViewMatrix;
        TMatrix44 mScaled = g_mSkinModelView;
        mScaled.Scale(*a_pData->m_pScale);
        pCurrent->SetModelViewMatrix(mScaled);
    }

    TBOOL bWorld = TFALSE;
    TBOOL bSkin = TFALSE;
    TBOOL bEffects = rLOD.ppMeshes[0]->IsExactly(&AFXMeshHAL::ms_oClass);
    if (rLOD.iNumMeshes != 0)
        bWorld = rLOD.ppMeshes[0]->IsExactly(&AWorldMeshHAL::ms_oClass);
    if (bWorld) {
        ((AWorldMeshHAL *)rLOD.ppMeshes[0])->m_bNoCulling |= 1;
    } else if (rLOD.ppMeshes[0]->IsExactly(&ASkinMeshHAL::ms_oClass)) {
        bSkin = TTRUE;
    } else if (rLOD.ppMeshes[0]->IsExactly(&AFXMeshHAL::ms_oClass)) {
        bEffects = TTRUE;
    }

    TINT iMaterial = a_pData->m_pModel->m_aiStages[4];
    for (TINT i = 0; i < rLOD.iNumMeshes; i++) {
        if (bSkin) {
            ASkinMeshHAL *pMesh = (ASkinMeshHAL *)rLOD.ppMeshes[i];
            TMaterial *pMaterial = GetMeshMaterial(pMesh, iMaterial);
            if (pMaterial)
                pMesh->m_pMaterial = pMaterial;
        } else if (bEffects) {
            AModelInstance *pInstance = a_pData->m_pModel;
            AFXMeshHAL *pMesh = (AFXMeshHAL *)rLOD.ppMeshes[i];
            TBOOL bBlend = TTRUE;
            if (pInstance->m_aiStages[4] == pInstance->m_aiStages[5])
                bBlend = TFALSE;
            if (bBlend) {
                AFXMaterialHAL *pMaterial = (AFXMaterialHAL *)GetMeshMaterial(pMesh, iMaterial);
                TMaterial *pNext = GetMeshMaterial(pMesh, pInstance->m_aiStages[5]);
                if (pMaterial && pNext) {
                    pMaterial->m_pTextures[1] = pNext->m_pTextures[0];
                    pInstance = a_pData->m_pModel;
                    pMaterial->m_fFade = pInstance->m_fLightBlend;
                    pMesh->m_pMaterial = pMaterial;
                }
            } else {
                AFXMaterialHAL *pMaterial = (AFXMaterialHAL *)GetMeshMaterial(pMesh, iMaterial);
                if (pMaterial) {
                    pMaterial->m_fFade = 0.0f;
                    pMesh->m_pMaterial = pMaterial;
                }
            }
        }
        rLOD.ppMeshes[i]->Render();
    }

    if (a_pData)
        TRenderInterface::GetSingleton()->GetCurrentContext()->SetModelViewMatrix(g_mSkinModelView);
}

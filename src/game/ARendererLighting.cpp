// Unit 0x7F0574E4-0x7F057970: LoadLighting.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AApplication.h"
#include "game/ANTEntityManager.h"
#include "game/ASkyDome.h"
#include "game/AStaticMeshManager.h"
#include "game/ACamera.h"
#include "game/AFXMaterial.h"
#include "game/AFXMesh.h"
#include "game/AFXShaderHAL.h"
#include "game/ANTWorldMaterial.h"
#include "game/ASkinMaterial.h"
#include "game/ASkinMaterialHAL.h"
#include "game/AWorldMaterial.h"
#include "toshi/TModel.h"
#include "toshi/TSkeleton.h"
#include "game/ASkinRenderData.h"
#include "game/AModel.h"
#include "toshi/TManagedModel.h"
#include "toshi/TDebug.h"
#include "toshi/T2DList.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TStringManager.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/TModelSceneObject.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector2.h"
#include "game/ASysMesh.h"
#include "game/ALoadingScreenState.h"
#include "game/ASysMaterial.h"
#include "toshi/TMathFunctions.h"
#include "toshi/TMath.h"
#include "toshi/TResource.h"
#include "toshi/TShader.h"
#include "toshi/TTRB.h"
#include "game/ASSeqController.h"
#include "game/ATerrainInterface.h"
#include "game/AProjectileManager.h"
#include "game/AFXShader.h"
#include "game/ASkinShader.h"
#include "game/AStaticInstanceShader.h"
#include "game/ASysShader.h"
#include "game/AWorldShader.h"
#include "game/ALetterBoxHudElement.h"
#include "game/AMultiViewportManager.h"
#include "game/AModelManager.h"
#include "game/T2GUIElement.h"
#include "game/AKeyFrameLibraryManager.h"
#include "game/AModelLoader.h"
#include "game/ASkinShaderHAL.h"
#include "game/ASpriteShaderHAL.h"
#include "game/ASysShaderHAL.h"
#include "game/AWorldShaderHAL.h"
#include "game/AModelInstance.h"
#include "game/AStaticMesh.h"
#include "game/ALightingData.h"
#include "toshi/TCameraObject.h"
#include "toshi/TPlane.h"
#include "toshi/TViewport.h"
#include "toshi/TRenderContext.h"
#include "toshi/TOrderTable.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TVector4.h"
#include "game/ALevelArea.h"

// Interpolates two matrices row by row.
void BlendMatrices(TMatrix44 *a_pOut, const TMatrix44 *a_pStart, const TMatrix44 *a_pFinish, TFLOAT a_fT);

TTRB *g_pLightingTRB = TNULL;
// ALightingData's fields with plain types, so that the file needs no start-up code for it.
struct ADefaultLightingData {
    TFLOAT m_afNormal[4];
    TFLOAT m_fFogScale;
    TFLOAT m_fFogEndScale;
    TUINT32 m_auiColours[6]; // fog, first, background, second and two more
    TUINT8 m_ucFogEnabled;
    TUINT8 m_ucShowsSky;
};

ADefaultLightingData g_oDefaultLightingData = {
    { 1.0f, 0.0f, 0.0f, 1.0f },
    0.9f,
    1.0f,
    { 0x80FFFFFF, 0x646464FF, 0x80FFFFFF, 0xFF0000FF, 0x1E1E1EFF, 0x808080FF },
    1,
    1,
};
ALightingData *g_pLightingData = (ALightingData *)&g_oDefaultLightingData;

// Loads the level's lighting file (its "Main" symbol is the lighting
// object) and applies it; if the load fails the file is dropped again.
void ARenderer::LoadLighting(const TCHAR *a_szPath)
{
    UnloadLighting();
    g_pLightingTRB = new TTRB;
    if (g_pLightingTRB->Load(a_szPath, 0) != 0) {
        if (g_pLightingTRB)
            delete g_pLightingTRB;
        g_pLightingTRB = TNULL;
        SetAmbientColour();
        return;
    }
    g_pLightingData = (ALightingData *)g_pLightingTRB->GetSymbolAddress("Main");
    SetAmbientColour();
}

// Sets the context's ambient colour from the first packed colour.
void ARenderer::SetAmbientColour()
{
    SetSunLight();
    TINT iR = g_pLightingData->m_aucSource0[0];
    TINT iG = g_pLightingData->m_aucSource0[1];
    TINT iB = g_pLightingData->m_aucSource0[2];
    TVector4 &rColour = ms_pSingleton->m_pViewport->m_pRenderCtx->m_AmbientColor;
    rColour.x = (TFLOAT)iR * (1.0f / 255.0f);
    rColour.w = 0.0f;
    rColour.y = (TFLOAT)iG * (1.0f / 255.0f);
    rColour.z = (TFLOAT)iB * (1.0f / 255.0f);
}

// Hands the lighting object's sun direction and colour to the renderer.
void ARenderer::SetSunLight()
{
    TRenderInterface *pRenderer = TRenderInterface::ms_pSingleton;
    TMatrix44 mDirection = TMatrix44::ZERO;
    TMatrix44 mColour = TMatrix44::ZERO;
    TVector4 vDirection = g_pLightingData->m_vNormal;
    vDirection.w = 0.0f;
    vDirection.Normalise();
    mDirection.SetBasisVector4(BASISVECTOR_RIGHT, vDirection);
    pRenderer->SetLightDirectionMatrix(mDirection);
    const TUINT8 *pColour = g_pLightingData->m_aucDest0;
    TVector4 vColour((TFLOAT)(TINT)pColour[0] * (1.0f / 255.0f),
                     (TFLOAT)(TINT)pColour[1] * (1.0f / 255.0f),
                     (TFLOAT)(TINT)pColour[2] * (1.0f / 255.0f), 0.0f);
    mColour.SetBasisVector4(BASISVECTOR_RIGHT, vColour);
    pRenderer->SetLightColourMatrix(mColour);
}

// Drops the lighting file and points the lighting object at the defaults.
void ARenderer::UnloadLighting()
{
    if (g_pLightingTRB)
        delete g_pLightingTRB;
    g_pLightingTRB = TNULL;
    g_pLightingData = (ALightingData *)&g_oDefaultLightingData;
}

void BlendMatrices(TMatrix44 *a_pOut, const TMatrix44 *a_pStart, const TMatrix44 *a_pFinish, TFLOAT a_fT)
{
    TVector4 *pOut = (TVector4 *)a_pOut;
    const TVector4 *pStart = (const TVector4 *)a_pStart;
    const TVector4 *pFinish = (const TVector4 *)a_pFinish;
    pOut[0].Lerp4(pStart[0], pFinish[0], a_fT);
    pOut[1].Lerp4(pStart[1], pFinish[1], a_fT);
    pOut[2].Lerp4(pStart[2], pFinish[2], a_fT);
    pOut[3].Lerp4(pStart[3], pFinish[3], a_fT);
}

// Unit 0x7F057970-0x7F059C10: ASkyDome.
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
#include "game/TModelSceneObjectView.h"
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
#include "game/AParticleQuadBatch.h"
#include "game/ALoadingScreenState.h"
#include "game/ASysMaterial.h"
#include "game/TUnk7F311134.h"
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
#include "game/AGUITextureFactory.h"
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

TFLOAT Unk7F312390(TFLOAT a_fAngle) __asm__("fn_7F312390");

TFLOAT Unk7F312518(TFLOAT a_fAngle) __asm__("fn_7F312518");

extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");

void BlendMatrices(TMatrix44 *a_pOut, const TMatrix44 *a_pStart, const TMatrix44 *a_pFinish, TFLOAT a_fT) __asm__("BlendMatrices__FP9TMatrix44PC9TMatrix44T1f");

// The sky's constructor: the four sky texture names and its default state.
ASkyDome::ASkyDome() : m_iNumResources(0), m_iNumLayers(0), m_ppResources(TNULL)
{
    m_pVertices = TNULL;
    m_pTRB = TNULL;
    m_pSkyData = TNULL;
    m_iRows = 0;
    m_iColumns = 0;
    m_iMaterial = 0;
    m_iPreviousMaterial = 0;
    m_iBlending = 0;
    m_fRadius = 0.0f;
    m_fHeight = 0.0f;
    m_iBlendStarted = 1;
    // Row by row, through a TVector4 view of the matrix (AsBasisVector4
    // gives other registers).
    ((TVector4 *)&m_oTopFrom)[2].Set(1.0f, 1.0f, 1.0f, 1.0f);
    ((TVector4 *)&m_oTopFrom)[3].Set(1.0f, 1.0f, 1.0f, 1.0f);
    ((TVector4 *)&m_oTopFrom)[0].Set(1.0f, 1.0f, 1.0f, 1.0f);
    ((TVector4 *)&m_oTopFrom)[1].Set(1.0f, 1.0f, 1.0f, 1.0f);
    m_oBottomFrom = m_oTopFrom;
    m_oTopTo = m_oBottomFrom;
    m_oBottomTo = m_oTopTo;
    for (TINT i = 0; i < 4; i++) {
        m_apTextureLibraries[i] = TNULL;
        m_aiTextures[i] = 0;
        m_apMaterials[i] = TNULL;
    }
    m_astrSky[0] = "data/sky/skysunny.ppm";
    m_astrSky[1] = "data/sky/skylrain.ppm";
    m_astrSky[2] = "data/sky/skyhrain.ppm";
    m_astrSky[3] = "data/sky/skyheat.ppm";
}

// Frees the sky's resources.
ASkyDome::~ASkyDome()
{
    FreeResources();
    TResource *pResource = m_pMesh;
    pResource->Validate();
    pResource->OnDestroy();
    delete pResource;
    if (m_ppResources)
        TFree(m_ppResources);
    if (m_pVertices)
        TFree(m_pVertices);
    ASysMaterial *pShader = m_pMaterial;
    pShader->OnDestroy();
    delete pShader;
    for (TINT i = 0; i < 4; i++) {
        if (m_apTextureLibraries[i] != TNULL) {
            m_apTextureLibraries[i]->m_iUseCount--;
            m_apTextureLibraries[i] = TNULL;
        }
    }
    for (TINT i = 0; i < 4; i++) {
        ASysMaterial *pShader = m_apMaterials[i];
        if (pShader != TNULL) {
            pShader->OnDestroy();
            delete pShader;
        }
    }
    if (m_pTRB)
        delete m_pTRB;
    m_pTRB = TNULL;
    m_pSkyData = TNULL;
}

// Loads the sky file, builds the dome's vertices, makes the materials and
// looks up the two sky textures.
void ASkyDome::Init(const TCHAR *a_szPath)
{
    m_pTRB = new TTRB;
    if (m_pTRB->Load(a_szPath, 0) != 0) {
        if (m_pTRB)
            delete m_pTRB;
        m_pTRB = TNULL;
        return;
    }
    m_pSkyData = (TUnk7F057970File *)m_pTRB->GetSymbolAddress("Main");
    m_iRows = m_pSkyData->m_ucRows;
    m_iColumns = m_pSkyData->m_ucColumns;
    TINT iCount = m_iRows * m_iColumns;
    m_fHeight = m_pSkyData->m_fDomeHeight;
    m_fRadius = m_pSkyData->m_fDomeRadius;
    m_pVertices = new TVector3[iCount];
    // One counter for the vertex index and the material loops below (the
    // original keeps all three in one register).
    TINT i = 0;
    TFLOAT fStep = g_fTwoPi / (TFLOAT)(TUINT)m_iColumns;
    for (TINT iRow = 0; iRow < m_iRows; iRow++) {
        TFLOAT fRow = (TFLOAT)(iRow - 1) / (TFLOAT)(TUINT)(m_iRows - 2);
        TFLOAT fHeight = fRow * m_fHeight;
        if (iRow == 0)
            fHeight = -35.0f;
        TFLOAT fRadius = Unk7F312390(fRow * g_fHalfPi) * m_fRadius;
        TFLOAT fAngle = 0.0f;
        for (TINT iColumn = 0; iColumn < m_iColumns; iColumn++) {
            m_pVertices[i].x = Unk7F312518(fAngle) * fRadius;
            m_pVertices[i].y = Unk7F312390(fAngle) * fRadius;
            m_pVertices[i].z = fHeight;
            fAngle += fStep;
            i++;
        }
    }
    ASysShader *pShader = ASysShader::ms_pSingleton;
    m_pMaterial = pShader->CreateMaterial(TNULL);
    m_pMaterial->Create(6);
    m_pMaterial->SetFlags(1, 1);
    m_pMaterial->m_iNumTex = 0;
    m_iNumResources = 1;
    m_iNumLayers = 1;
    m_ppResources = (TResource **)TMalloc(4, TNULL, TNULL, -1);
    for (TUINT i = 0; i < (TUINT)m_iNumResources; i++)
        m_ppResources[i] = TNULL;
    for (i = 0; i < 4; i++) {
        m_apMaterials[i] = pShader->CreateMaterial(TNULL);
        m_apMaterials[i]->Create(5);
        m_apMaterials[i]->SetFlags(1, 1);
        m_apMaterials[i]->m_iNumTex = 0;
    }
    for (i = 0; i < m_iNumResources; i++)
        m_ppResources[i] = TNULL;
    CreateSecondMesh();
    CreateDomeMesh();
    m_iPreviousMaterial = 2;
    m_iMaterial = 0;
    ATextureLibraryManager *pTextures = ATextureLibraryManager::ms_pSingleton;
    {
        TString8 oName(m_pSkyData->m_szName0, TNULL);
        oName.Concat(".tga", -1);
        m_apTextureLibraries[2] = pTextures->FindTexture(oName);
        m_apTextureLibraries[2]->m_iUseCount++;
        m_aiTextures[2] = (TINT)m_apTextureLibraries[2]->m_pTexture;
    }
    {
        TString8 oName(m_pSkyData->m_szName1, TNULL);
        oName.Concat(".tga", -1);
        m_apTextureLibraries[0] = pTextures->FindTexture(oName);
        m_apTextureLibraries[0]->m_iUseCount++;
        m_aiTextures[0] = (TINT)m_apTextureLibraries[2]->m_pTexture;
    }
    m_apMaterials[2]->m_pTextures[0] = (TTexture *)m_aiTextures[2];
    m_apMaterials[0]->m_pTextures[0] = (TTexture *)m_aiTextures[0];
    m_apMaterials[2]->m_iNumTex = 1;
    m_apMaterials[0]->m_iNumTex = 1;
    TVector4 vColour0;
    TVector4 vColour1;
    TVector4 vColour2;
    TVector4 vColour3;
    TVector4 vColour4;
    TVector4 vColour5;
    TVector4 vColour6;
    TVector4 vColour7;
    vColour0.Set((TFLOAT)m_pSkyData->m_aucColours[0][0], (TFLOAT)m_pSkyData->m_aucColours[0][1], (TFLOAT)m_pSkyData->m_aucColours[0][2], (TFLOAT)m_pSkyData->m_aucColours[0][3]);
    vColour0.Divide(255.0f);
    vColour1.Set((TFLOAT)m_pSkyData->m_aucColours[1][0], (TFLOAT)m_pSkyData->m_aucColours[1][1], (TFLOAT)m_pSkyData->m_aucColours[1][2], (TFLOAT)m_pSkyData->m_aucColours[1][3]);
    vColour1.Divide(255.0f);
    vColour2.Set((TFLOAT)m_pSkyData->m_aucColours[2][0], (TFLOAT)m_pSkyData->m_aucColours[2][1], (TFLOAT)m_pSkyData->m_aucColours[2][2], (TFLOAT)m_pSkyData->m_aucColours[2][3]);
    vColour2.Divide(255.0f);
    vColour3.Set((TFLOAT)m_pSkyData->m_aucColours[3][0], (TFLOAT)m_pSkyData->m_aucColours[3][1], (TFLOAT)m_pSkyData->m_aucColours[3][2], (TFLOAT)m_pSkyData->m_aucColours[3][3]);
    vColour3.Divide(255.0f);
    vColour4.Set((TFLOAT)m_pSkyData->m_aucColours[4][0], (TFLOAT)m_pSkyData->m_aucColours[4][1], (TFLOAT)m_pSkyData->m_aucColours[4][2], (TFLOAT)m_pSkyData->m_aucColours[4][3]);
    vColour4.Divide(255.0f);
    vColour5.Set((TFLOAT)m_pSkyData->m_aucColours[5][0], (TFLOAT)m_pSkyData->m_aucColours[5][1], (TFLOAT)m_pSkyData->m_aucColours[5][2], (TFLOAT)m_pSkyData->m_aucColours[5][3]);
    vColour5.Divide(255.0f);
    vColour6.Set((TFLOAT)m_pSkyData->m_aucColours[6][0], (TFLOAT)m_pSkyData->m_aucColours[6][1], (TFLOAT)m_pSkyData->m_aucColours[6][2], (TFLOAT)m_pSkyData->m_aucColours[6][3]);
    vColour6.Divide(255.0f);
    vColour7.Set((TFLOAT)m_pSkyData->m_aucColours[7][0], (TFLOAT)m_pSkyData->m_aucColours[7][1], (TFLOAT)m_pSkyData->m_aucColours[7][2], (TFLOAT)m_pSkyData->m_aucColours[7][3]);
    vColour7.Divide(255.0f);
    StartBlend(0.0f, (const TMatrix44 *)&vColour0, (const TMatrix44 *)&vColour4, 0);
}

// Draws the sky around the camera: the model-view matrix without its
// translation, turned to the sky's axes.
void ASkyDome::Render()
{
    TRenderContext *pContext = TRenderInterface::ms_pSingleton->GetCurrentContext();
    TMatrix44 mSaved = pContext->m_oModelViewMatrix;
    TBOOL bFog = TTRUE;
    if (!(pContext->m_eFlags & TRenderContext::FLAG_FOG))
        bFog = TFALSE;
    TMatrix44 mTurn;
    mTurn.Set(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 10.0f, 0.0f, 1.0f);
    TMatrix44 mView;
    mView = mSaved;
    mView.GetTranslation().Set(0.0f, 0.0f, 0.0f, 1.0f);
    mView.Multiply(mTurn);
    pContext->SetModelViewMatrix(mView);
    pContext->m_eFlags &= ~TRenderContext::FLAG_FOG;
    // DEADLOCAL: a 16-byte gap in the original's frame between mView and mA;
    // the type and name are guesses.
    TVector4 vUnused;
    if (m_iBlending != 0) {
        TFLOAT fT = m_fBlendTime / m_fBlendDuration;
        TMatrix44 mA, mB;
        BlendMatrices(&mA, &m_oTopFrom, &m_oTopTo, fT);
        BlendMatrices(&mB, &m_oBottomFrom, &m_oBottomTo, fT);
        // CONSTLOCAL: the function matches only with this constant in a local; the
        // name is a guess (the parameter is never read).
        TFLOAT fUnk = 1.0f;
        FillDome(&mA.AsBasisVector4(BASISVECTOR_RIGHT), &mA.AsBasisVector4(BASISVECTOR_UP),
                    &mA.AsBasisVector4(BASISVECTOR_FORWARD), &mA.AsBasisVector4(BASISVECTOR_TRANSLATION), fUnk,
                    m_iPreviousMaterial);
    } else {
        if (m_iBlendStarted != 0) {
            SetSkyMaterial(m_iMaterial);
            m_iBlendStarted = 0;
        }
        for (TUINT i = 0; i < (TUINT)m_iNumLayers; i++) {
            if (m_ppResources[i] != TNULL) {
                ((ASysMesh *)m_ppResources[i])->m_pMaterial = m_pMaterial;
                ((ASysMesh *)m_ppResources[i])->Render();
            }
        }
        FillDome(&m_oBottomFrom.AsBasisVector4(BASISVECTOR_RIGHT), &m_oBottomFrom.AsBasisVector4(BASISVECTOR_UP),
                    &m_oBottomFrom.AsBasisVector4(BASISVECTOR_FORWARD), &m_oBottomFrom.AsBasisVector4(BASISVECTOR_TRANSLATION),
                    1.0f, m_iMaterial);
    }
    pContext->SetModelViewMatrix(mSaved);
    if (bFog)
        pContext->m_eFlags |= TRenderContext::FLAG_FOG;
    else
        pContext->m_eFlags &= ~TRenderContext::FLAG_FOG;
}

// Fills the dome's mesh: positions from the vertex table, a colour per
// vertex blended from the four colour rows (by the vertex's height and its
// column), texture coordinates and the triangle strip's indices. Every index
// record holds the same vertex number three times.
// Rebuilds the dome with colours from the given rows and a material.
void ASkyDome::FillDome(const TVector4 *a_pRow0, const TVector4 *a_pRow1, const TVector4 *a_pRow2,
                               const TVector4 *a_pRow3, TFLOAT a_fUnk, TINT a_iMaterial)
{
    TUINT uiColumns = m_iColumns;
    TINT iRows = m_iRows;
    TUINT16 uiVertices = iRows * uiColumns;
    TINT iPerRow = (iRows - 1) * 2;
    TUINT16 uiIndices = iRows * 4 + uiColumns * iPerRow - 4;
    TFLOAT fColumnScale = 1.0f / (TFLOAT)uiColumns;
    TFLOAT fHeightScale = 1.0f / m_fHeight;
    if (a_iMaterial < 0)
        ((ASysMesh *)m_pMesh)->m_pMaterial = m_pMaterial;
    else
        ((ASysMesh *)m_pMesh)->m_pMaterial = m_apMaterials[a_iMaterial];
    ASysMesh::LockBuffer oLock;
    ((ASysMesh *)m_pMesh)->Lock(oLock);
    TVertexPoolResourceInterface::LockBuffer &rVertex = oLock.VertexLock;
    TIndexPoolResourceInterface::LockBuffer &rIndex = oLock.IndexLock;
    TUINT8 **apStreams = rVertex.apStreams;
    AParticleQuadIndex *pIndices = (AParticleQuadIndex *)rIndex.pBuffer;
    TVector3 *pPositions = (TVector3 *)apStreams[0];
    TUINT32 *pColours = (TUINT32 *)apStreams[1];
    TVector2 *pUVs = (TVector2 *)apStreams[2];
    TVector4 vColour, vLow, vHigh;
    TINT i;
    for (i = 0; i < uiVertices; i++) {
        pPositions[i] = m_pVertices[i];
        TFLOAT fBlend = TMath::Max(0.0f, m_pVertices[i].z) / m_fHeight;
        TUINT uiColumnCount = m_iColumns;
        TUINT uiHalf = uiColumnCount >> 1;
        TUINT uiColumn = i % uiColumnCount;
        if (uiColumn > uiHalf)
            uiColumn = uiHalf - (i % uiHalf);
        TFLOAT fColumnBlend = (TFLOAT)uiColumn / (TFLOAT)uiHalf;
        vLow.Lerp4(*a_pRow0, *a_pRow2, fColumnBlend);
        vHigh.Lerp4(*a_pRow1, *a_pRow3, fColumnBlend);
        vColour.Lerp4(vLow, vHigh, fBlend);
        pColours[i] = ((TINT)(vColour.x * 255.0f) << 24) | ((TINT)(vColour.y * 255.0f) << 16) |
                      ((TINT)(vColour.z * 255.0f) << 8) | 0xFF;
        TFLOAT fV = 1.0f - m_pVertices[i].z * fHeightScale;
        TFLOAT fU = (TFLOAT)(uiColumn % (m_iColumns + 1)) * fColumnScale - 0.00390625f;
        TMath::Clip(fV, 0.005859375f, 0.994140625f);
        pUVs[i].Set(fU, fV);
    }
    TUINT16 uiVertex;
    TINT iIndex = 0;
    TINT iLastRow = m_iRows - 1;
    for (i = 0; i < iLastRow; i++) {
        uiVertex = m_iColumns * i;
        pIndices[iIndex].SetPosition(uiVertex);
        pIndices[iIndex].SetColour(uiVertex);
        pIndices[iIndex].SetUV(uiVertex);
        iIndex++;
        TINT iColumns = m_iColumns;
        for (TINT iColumn = 0; iColumn < iColumns; iColumn++) {
            uiVertex = iColumn + m_iColumns * i;
            pIndices[iIndex].SetPosition(uiVertex);
            pIndices[iIndex].SetColour(uiVertex);
            pIndices[iIndex].SetUV(uiVertex);
            iIndex++;
            uiVertex = iColumn + m_iColumns * (i + 1);
            pIndices[iIndex].SetPosition(uiVertex);
            pIndices[iIndex].SetColour(uiVertex);
            pIndices[iIndex].SetUV(uiVertex);
            iIndex++;
        }
        uiVertex = m_iColumns * i;
        pIndices[iIndex].SetPosition(uiVertex);
        pIndices[iIndex].SetColour(uiVertex);
        pIndices[iIndex].SetUV(uiVertex);
        iIndex++;
        uiVertex = m_iColumns * (i + 1);
        pIndices[iIndex].SetPosition(uiVertex);
        pIndices[iIndex].SetColour(uiVertex);
        pIndices[iIndex].SetUV(uiVertex);
        iIndex++;
        pIndices[iIndex].SetPosition(uiVertex);
        pIndices[iIndex].SetColour(uiVertex);
        pIndices[iIndex].SetUV(uiVertex);
        iIndex++;
    }
    ((ASysMesh *)m_pMesh)->Unlock(uiVertices, uiIndices);
    ((ASysMesh *)m_pMesh)->Validate();
    ((ASysMesh *)m_pMesh)->Render();
}

// Starts a blend to two new colour matrices over a_fTime seconds.
void ASkyDome::StartBlend(TFLOAT a_fTime, const TMatrix44 *a_pTarget0, const TMatrix44 *a_pTarget1, TINT a_iState)
{
    if (m_iBlending != 0) {
        TFLOAT fT = m_fBlendTime / m_fBlendDuration;
        BlendMatrices(&m_oTopFrom, &m_oTopFrom, &m_oTopTo, fT);
        BlendMatrices(&m_oBottomFrom, &m_oBottomFrom, &m_oBottomTo, fT);
    }
    m_fBlendDuration = a_fTime;
    m_fBlendTime = 0.0f;
    m_oTopTo = *a_pTarget0;
    m_oBottomTo = *a_pTarget1;
    m_iBlending = 1;
    m_iPreviousMaterial = m_iMaterial;
    m_iMaterial = a_iState;
    m_iBlendStarted = 1;
    if (m_fBlendTime >= m_fBlendDuration) {
        m_iBlending = 0;
        m_oTopFrom = m_oTopTo;
        m_oBottomFrom = m_oBottomTo;
    }
}

// Advances the sky's blend between two states; when it is done the
// current state becomes the target.
TBOOL ASkyDome::Update(TFLOAT a_fDeltaTime)
{
    if (m_iBlending != 0) {
        m_fBlendTime = m_fBlendTime + a_fDeltaTime;
        if (m_fBlendTime >= m_fBlendDuration) {
            m_iBlending = 0;
            m_oTopFrom = m_oTopTo;
            m_oBottomFrom = m_oBottomTo;
        }
    }
    return TTRUE;
}

// Frees the resources listed at 0x120.
void ASkyDome::FreeResources()
{
    for (TUINT i = 0; i < (TUINT)m_iNumResources; i++) {
        TResource *pResource = m_ppResources[i];
        if (pResource != TNULL) {
            pResource->Validate();
            pResource->OnDestroy();
            delete pResource;
            m_ppResources[i] = TNULL;
        }
    }
}

// Makes the dome's mesh (the first resource).
void ASkyDome::CreateDomeMesh()
{
    TUINT16 uiVertices = m_iRows * m_iColumns;
    // Each row but the last adds two indices per column.
    TINT iPerRow = (m_iRows - 1) * 2;
    TUINT16 uiIndices = m_iRows * 4 + m_iColumns * iPerRow - 4;
    ASysMesh *pMesh = ASysShader::ms_pSingleton->CreateMesh(TNULL);
    m_ppResources[0] = (TResource *)pMesh;
    pMesh = (ASysMesh *)m_ppResources[0];
    if (pMesh != TNULL)
        pMesh->CreatePools((ASysMesh::FLAGS)0x52, uiVertices, uiIndices);
}

// Sets one of the sky's materials up and rebuilds the dome with the
// current colours (0xA0).
void ASkyDome::SetSkyMaterial(TINT a_iMaterial)
{
    TUINT uiColumns = m_iColumns;
    TINT iRows = m_iRows;
    TFLOAT fColumnScale = 1.0f / (TFLOAT)uiColumns;
    TFLOAT fHeightScale = 1.0f / m_fHeight;
    TUINT16 uiVertices = iRows * uiColumns;
    TINT iPerRow = (iRows - 1) * 2;
    TUINT16 uiIndices = iRows * 4 + uiColumns * iPerRow - 4;
    ASysMaterial *pMaterial = m_apMaterials[a_iMaterial];
    pMaterial->SetBlendMode(5);
    pMaterial->m_pTextures[0] = (TTexture *)m_aiTextures[a_iMaterial];
    pMaterial->m_iNumTex = 1;
    ((ASysMesh *)m_ppResources[0])->m_pMaterial = pMaterial;
    ASysMesh::LockBuffer oLock;
    ((ASysMesh *)m_ppResources[0])->Lock(oLock);
    TVertexPoolResourceInterface::LockBuffer &rVertex = oLock.VertexLock;
    TIndexPoolResourceInterface::LockBuffer &rIndex = oLock.IndexLock;
    TUINT8 **apStreams = rVertex.apStreams;
    AParticleQuadIndex *pIndices = (AParticleQuadIndex *)rIndex.pBuffer;
    TVector3 *pPositions = (TVector3 *)apStreams[0];
    TUINT32 *pColours = (TUINT32 *)apStreams[1];
    TVector2 *pUVs = (TVector2 *)apStreams[2];
    TVector4 vColour, vLow, vHigh;
    TINT i;
    for (i = 0; i < uiVertices; i++) {
        pPositions[i] = m_pVertices[i];
        TFLOAT fBlend = TMath::Max(0.0f, m_pVertices[i].z) / m_fHeight;
        TUINT uiColumnCount = m_iColumns;
        TUINT uiHalf = uiColumnCount >> 1;
        TUINT uiColumn = i % uiColumnCount;
        if (uiColumn > uiHalf)
            uiColumn = uiHalf - (i % uiHalf);
        TFLOAT fColumnBlend = (TFLOAT)uiColumn / (TFLOAT)uiHalf;
        vLow.Lerp4(m_oTopTo.AsBasisVector4(BASISVECTOR_RIGHT), m_oTopTo.AsBasisVector4(BASISVECTOR_FORWARD), fColumnBlend);
        vHigh.Lerp4(m_oTopTo.AsBasisVector4(BASISVECTOR_UP), m_oTopTo.AsBasisVector4(BASISVECTOR_TRANSLATION), fColumnBlend);
        vColour.Lerp4(vLow, vHigh, fBlend);
        pColours[i] = ((TINT)(vColour.x * 255.0f) << 24) | ((TINT)(vColour.y * 255.0f) << 16) |
                      ((TINT)(vColour.z * 255.0f) << 8) | 0xFF;
        TFLOAT fV = 1.0f - m_pVertices[i].z * fHeightScale;
        TFLOAT fU = (TFLOAT)((TUINT)i % m_iColumns % (m_iColumns + 1)) * fColumnScale - 0.00390625f;
        TMath::Clip(fV, 0.005859375f, 0.994140625f);
        pUVs[i].Set(fU, fV);
    }
    TUINT16 uiVertex;
    TINT iIndex = 0;
    TINT iLastRow = m_iRows - 1;
    for (i = 0; i < iLastRow; i++) {
        uiVertex = m_iColumns * i;
        pIndices[iIndex].SetPosition(uiVertex);
        pIndices[iIndex].SetColour(uiVertex);
        pIndices[iIndex].SetUV(uiVertex);
        iIndex++;
        TINT iColumns = m_iColumns;
        for (TINT iColumn = 0; iColumn < iColumns; iColumn++) {
            uiVertex = iColumn + m_iColumns * i;
            pIndices[iIndex].SetPosition(uiVertex);
            pIndices[iIndex].SetColour(uiVertex);
            pIndices[iIndex].SetUV(uiVertex);
            iIndex++;
            uiVertex = iColumn + m_iColumns * (i + 1);
            pIndices[iIndex].SetPosition(uiVertex);
            pIndices[iIndex].SetColour(uiVertex);
            pIndices[iIndex].SetUV(uiVertex);
            iIndex++;
        }
        uiVertex = m_iColumns * i;
        pIndices[iIndex].SetPosition(uiVertex);
        pIndices[iIndex].SetColour(uiVertex);
        pIndices[iIndex].SetUV(uiVertex);
        iIndex++;
        uiVertex = m_iColumns * (i + 1);
        pIndices[iIndex].SetPosition(uiVertex);
        pIndices[iIndex].SetColour(uiVertex);
        pIndices[iIndex].SetUV(uiVertex);
        iIndex++;
        pIndices[iIndex].SetPosition(uiVertex);
        pIndices[iIndex].SetColour(uiVertex);
        pIndices[iIndex].SetUV(uiVertex);
        iIndex++;
    }
    ((ASysMesh *)m_ppResources[0])->Unlock(uiVertices, uiIndices);
    ((ASysMesh *)m_ppResources[0])->Validate();
}

// Makes the second mesh, which uses the first material.
void ASkyDome::CreateSecondMesh()
{
    TUINT16 uiVertices = m_iRows * m_iColumns;
    TINT iPerRow = (m_iRows - 1) * 2;
    TUINT16 uiIndices = m_iRows * 4 + m_iColumns * iPerRow - 4;
    ASysMesh *pMesh = ASysShader::ms_pSingleton->CreateMesh(TNULL);
    m_pMesh = (TResource *)pMesh;
    if (pMesh != TNULL) {
        if (pMesh->CreatePools((ASysMesh::FLAGS)0x64, uiVertices, uiIndices) == 1)
            ((ASysMesh *)m_pMesh)->m_pMaterial = m_apMaterials[0];
    }
}

// A model manager list item for a model with the given matrix.
AStaticMeshItem::AStaticMeshItem(const TCHAR *a_szName, const TMatrix44 &a_rMatrix)
{
    m_oMatrix = a_rMatrix;
    AStaticMeshManager *pManager = AStaticMeshManager::ms_pSingleton;
    m_iVisible = 0;
    AStaticMeshEntry *pEntry = pManager->FindOrLoadModel(TString8(a_szName, TNULL));
    pEntry->m_sUsers++;
    pManager->m_oList328.PushBack(this);
    m_iKey = pEntry->m_iKey;
}

AStaticMeshItem::~AStaticMeshItem()
{
}

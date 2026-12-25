// Unit 0x7F0603E0-0x7F060754: AModelLoader's model file reading.
#include <new>
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TRenderInterface.h"
#include "game/AModelManager.h"
#include "game/AModelLighting.h"
#include "game/AStaticMeshManager.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TTRB.h"
#include "toshi/TModel.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "game/AModelLoader.h"
#include "game/ASkinShader.h"
#include "game/ASkinMesh.h"
#include "game/ASkinMaterialHAL.h"
#include "game/AWorldShader.h"
#include "game/AWorldMesh.h"
#include "game/AWorldShaderHAL.h"
#include "game/AFXShader.h"
#include "game/AFXMesh.h"
#include "game/AFXShaderHAL.h"
#include "game/AGUITextureFactory.h"
#include "game/AMaterialLibraryManagerList.h"
#include "game/ACollisionHitPool.h"
#include "game/ALoadingScreenViewport.h"
#include "toshi/TVertexFactoryResourceInterface.h"
#include "toshi/TIndexFactoryResourceInterface.h"
#include "toshi/TScene.h"
#include "dolphin/gx.h"
#include "toshi/TFile.h"
#include "game/ASkinMaterial.h"
#include "toshi/TRenderGCInterface.h"
#include "toshi/TTextureResourceHAL.h"

// The tables the model's "Materials" symbol is copied to.
extern TUINT8 g_aMaterialTable[] __asm__("g_aMaterialTable");

extern AMaterialTableHeader g_oMaterialTableHeader __asm__("g_oMaterialTableHeader");

void AModelLoader::CreateMaterials()
{
    CreateSkinMaterial();
}

void AModelManager::DestroyMaterials()
{
    AModelLoader::DestroyTextures();
}

// --- The model loader's file reader and its default material.

TBOOL AModelLoader::LoadFromFile(TFile *a_pFile, TModel *a_pModel, void *a_pUser)
{
    TUINT uiLOD = 0;
    TUINT uiPosition = a_pFile->Tell();
    a_pFile->Read(&g_oMaterialTableHeader, 0x10);
    a_pFile->Read(g_aMaterialTable, g_oMaterialTableHeader.m_uiSize);
    struct AModelLODHeader {
        TUINT32 m_uiNumLODs;
        TFLOAT m_fUnk04;
    } oHeader;
    a_pFile->Read(&oHeader, 8);
    a_pModel->m_iNumLODs = oHeader.m_uiNumLODs;
    a_pModel->m_fUnk0C = oHeader.m_fUnk04;
    for (; uiLOD < oHeader.m_uiNumLODs; uiLOD++) {
        AModelFileHeader oInfo;
        TModelLOD *pLOD = &a_pModel->m_LODs[uiLOD];
        a_pFile->Read(&oInfo, 0x20);
        TINT iNumMeshes = oInfo.m_uiNumMeshes + oInfo.m_uiNumMeshes2;
        pLOD->iNumMeshes = iNumMeshes;
        pLOD->ppMeshes = static_cast<TMesh **>(TMalloc(iNumMeshes * 4, TNULL, TNULL, -1));
        pLOD->m_BoundingSphere = oInfo.m_oSphere;
        if (oInfo.m_uiType != 0) {
            a_pFile->Seek(uiPosition, TSEEK_SET);
            return TFALSE;
        }
        Unk7F060958(a_pFile, a_pModel, pLOD, &oInfo, a_pUser);
    }
    return TTRUE;
}

TBOOL AModelLoader::LoadFromTRB(TTRB *a_pTRB, TModel *a_pModel)
{
    TUINT32 uiLOD = 0;
    AModelTRBHeader *pHeader = static_cast<AModelTRBHeader *>(a_pTRB->GetSymbolAddress("Header"));
    AMaterialTableHeader *pMaterials = static_cast<AMaterialTableHeader *>(a_pTRB->GetSymbolAddress("Materials"));
    TUtil::MemCopy(g_aMaterialTable, pMaterials + 1, pMaterials->m_uiSize);
    g_oMaterialTableHeader = *pMaterials;
    a_pModel->m_iNumLODs = pHeader->m_uiNumLODs;
    a_pModel->m_fUnk0C = pHeader->m_fUnk04;
    AModelFileHeader *pInfo = pHeader->m_pLODs;
    for (; uiLOD < pHeader->m_uiNumLODs; uiLOD++, pInfo++) {
        TModelLOD *pLOD = &a_pModel->m_LODs[uiLOD];
        pLOD->iNumMeshes = pInfo->m_uiNumMeshes;
        pLOD->ppMeshes = static_cast<TMesh **>(TMalloc(pLOD->iNumMeshes * 4, TNULL, TNULL, -1));
        pLOD->m_BoundingSphere.m_Origin.Set(pInfo->m_oSphere.m_Origin.x, pInfo->m_oSphere.m_Origin.y,
                                            pInfo->m_oSphere.m_Origin.z);
        pLOD->m_BoundingSphere.m_fRadius = pInfo->m_oSphere.m_fRadius;
        if (pInfo->m_uiType == 2) {
            LoadWorldMeshes(a_pTRB, a_pModel, uiLOD, pLOD, pInfo);
        } else if (pInfo->m_uiType == 0) {
            LoadSkinMeshes(a_pTRB, a_pModel, uiLOD, pLOD, pInfo);
        } else {
            if (pInfo->m_uiType != 7)
                return TFALSE;
            LoadFXMeshes(a_pTRB, a_pModel, uiLOD, pLOD, pInfo);
        }
    }
    return TTRUE;
}

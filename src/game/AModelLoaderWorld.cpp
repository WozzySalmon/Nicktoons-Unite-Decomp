// Unit 0x7F060AB4-0x7F060BF0.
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
#include "toshi/TTextureResource.h"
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

struct AWorldMeshFileView {
    TUINT8 m_aUnk00[0x28];
    const TCHAR *m_szMaterial; // 0x28
};

void AModelLoader::LoadWorldMeshes(TTRB *a_pTRB, TModel *a_pModel, TINT a_iLOD, TModelLOD *a_pLOD, AModelFileHeader *a_pInfo)
{
    TINT iMesh = 0;
    AWorldShader *pShader = AWorldShader::ms_pSingleton;
    TINT iNumMeshes = a_pInfo->m_uiNumMeshes + a_pInfo->m_uiNumMeshes2;
    TTextureFactoryHAL *pDefault = TTextureFactoryHAL::ms_pSingleton;
    for (; iMesh < iNumMeshes; iMesh++) {
        TCHAR szName[0x80];
        TStringManager::String8Format(szName, 0x80, "W%dC%dM%d", 0, 0, iMesh);
        AWorldMeshFileView *pData = static_cast<AWorldMeshFileView *>(a_pTRB->GetSymbolAddress(szName));
        AWorldMesh *pMesh = pShader->CreateMesh(0);
        static_cast<AWorldMeshHAL *>(pMesh)->Create(reinterpret_cast<AWorldMeshData *>(pData));
        TMaterial *pMaterial = GetMaterialWithVariants(pShader, pData->m_szMaterial, TNULL);
        if (pMaterial == TNULL) {
            pMaterial = pShader->CreateMaterial(0);
            static_cast<AWorldMaterial *>(pMaterial)->Create(0);
            pMaterial->SetFlags(1, 0);
            pMaterial->m_pTextures[0] = reinterpret_cast<TTexture *>(pDefault->m_pDefaultTexture);
            pMaterial->m_iNumTex = 1;
        }
        pMesh->m_pMaterial = pMaterial;
        a_pLOD->ppMeshes[iMesh] = pMesh;
    }
}

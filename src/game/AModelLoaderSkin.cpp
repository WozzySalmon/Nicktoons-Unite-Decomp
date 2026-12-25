// Unit 0x7F06095C-0x7F060AB4.
#include <new>
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TRenderInterface.h"
#include "game/AModelManager.h"
#include "game/AModelLighting.h"
#include "game/ASkinMeshHAL.h"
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

// The data a mesh is made from: the name of its material is at one offset in
// each kind.
struct ASkinMeshFileView {
    TUINT8 m_aUnk00[0x14];
    const TCHAR *m_szMaterial; // 0x14
};

void AModelLoader::LoadSkinMeshes(TTRB *a_pTRB, TModel *a_pModel, TINT a_iLOD, TModelLOD *a_pLOD, AModelFileHeader *a_pInfo)
{
    TINT iNumMeshes = a_pInfo->m_uiNumMeshes + a_pInfo->m_uiNumMeshes2;
    ASkinShader *pShader = ASkinShader::ms_pSingleton;
    TTextureFactoryHAL *pDefault = TTextureFactoryHAL::ms_pSingleton;
    for (TINT iMesh = 0; iMesh < iNumMeshes; iMesh++) {
        TCHAR szName[0x80];
        TMaterial *apVariants[2];
        // The null start is a dead store until flow deletes it, but
        // the loop pass counts it: the loop is then big enough (72 RTL
        // insns) that the format string's lis stays inside it, as in
        // the original. See docs/prodg/loops_branches_sched.md.
        TMaterial *pMaterial = TNULL;
        TStringManager::String8Format(szName, 0x80, "LOD%d_Mesh_%d", a_iLOD, iMesh);
        ASkinMeshFileView *pData = static_cast<ASkinMeshFileView *>(a_pTRB->GetSymbolAddress(szName));
        ASkinMesh *pMesh = pShader->CreateMesh(0);
        static_cast<ASkinMeshHAL *>(pMesh)->Create(reinterpret_cast<ASkinMeshData *>(pData));
        pMaterial = GetMaterialWithVariants(pShader, pData->m_szMaterial, apVariants);
        if (pMaterial == TNULL) {
            pMaterial = pShader->CreateMaterial(0);
            static_cast<ASkinMaterial *>(pMaterial)->Create(0);
            pMaterial->SetFlags(1, 0);
            pMaterial->SetTexture(0, reinterpret_cast<TTexture *>(pDefault->m_pDefaultTexture));
            pMaterial->SetTextureNum(1);
        }
        pMesh->m_pMaterial = pMaterial;
        TMaterial **ppMaterials = &pMesh->m_apMaterials[0];
        ppMaterials[0] = pMaterial;
        ppMaterials[1] = apVariants[0];
        ppMaterials[2] = apVariants[1];
        a_pLOD->ppMeshes[iMesh] = pMesh;
    }
}

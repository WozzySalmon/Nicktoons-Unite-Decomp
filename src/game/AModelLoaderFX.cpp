// Unit 0x7F060754-0x7F06095C: AModelLoader's LOD reading.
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

extern ASkinMaterial *g_pSkinMaterial __asm__("g_pSkinMaterial");

extern TTextureResourceHAL *g_pFXTexture1 __asm__("g_pFXTexture1");

extern TTextureResourceHAL *g_pFXTexture2 __asm__("g_pFXTexture2");

struct AFXMeshFileView {
    TUINT8 m_aUnk00[0x18];
    const TCHAR *m_szMaterial; // 0x18
};

void AModelLoader::LoadFXMeshes(TTRB *a_pTRB, TModel *a_pModel, TINT a_iLOD, TModelLOD *a_pLOD, AModelFileHeader *a_pInfo)
{
    TINT iNumMeshes = a_pInfo->m_uiNumMeshes + a_pInfo->m_uiNumMeshes2;
    AFXShader *pShader = AFXShader::ms_pSingleton;
    TTextureFactoryHALView *pDefault = TTextureFactoryHALView::ms_pSingleton;
    for (TINT iMesh = 0; iMesh < iNumMeshes; iMesh++) {
        TCHAR szName[0x80];
        TMaterial *apVariants[2];
        // The null start is a dead store until flow deletes it, but
        // the loop pass counts it: the loop is then big enough (72 RTL
        // insns) that the format string's lis stays inside it, as in
        // the original. See docs/prodg/loops_branches_sched.md.
        TMaterial *pMaterial = TNULL;
        TStringManager::String8Format(szName, 0x80, "LOD%d_Mesh_%d", a_iLOD, iMesh);
        AFXMeshFileView *pData = static_cast<AFXMeshFileView *>(a_pTRB->GetSymbolAddress(szName));
        AFXMesh *pMesh = pShader->CreateMesh(0);
        static_cast<AFXMeshHAL *>(pMesh)->Create(pData);
        pMaterial = GetMaterialWithVariants(pShader, pData->m_szMaterial, apVariants);
        if (pMaterial == TNULL) {
            pMaterial = pShader->CreateMaterial(0);
            static_cast<AFXMaterial *>(pMaterial)->Create(0);
            pMaterial->SetFlags(1, 0);
            pMaterial->SetTexture(0, reinterpret_cast<TTexture *>(pDefault->m_iDefaultTexture));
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

void AModelLoader::CreateSkinMaterial()
{
    g_pSkinMaterial = ASkinShader::ms_pSingleton->CreateMaterial(0);
    g_pSkinMaterial->Create(9);
}

void AModelLoader::DestroyTextures()
{
    g_pFXTexture1->DestroySelf();
    g_pFXTexture1 = TNULL;
    g_pFXTexture2->DestroySelf();
    g_pFXTexture2 = TNULL;
}

ASpriteTexture *AModelLoader::Unk7F060948()
{
    return TNULL;
}

ASpriteTexture *AModelLoader::Unk7F060950()
{
    return TNULL;
}

void AModelLoader::Unk7F060958(TFile *a_pFile, TModel *a_pModel, TModelLOD *a_pLOD, AModelFileHeader *a_pInfo, void *a_pUser)
{
}

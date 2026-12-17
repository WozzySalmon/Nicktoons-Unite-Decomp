// Unit 0x7F060754-0x7F06095C: AModelLoader's LOD reading.
#include <new>
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TRenderInterface.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk7F053798.h"
#include "game/TUnk80195870.h"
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
#include "game/TUnk7F060BF0.h"
#include "game/TUnk7F062634.h"
#include "game/TUnk7F0613D4.h"
#include "toshi/TVertexFactoryResourceInterface.h"
#include "toshi/TIndexFactoryResourceInterface.h"
#include "toshi/TScene.h"
#include "dolphin/gx.h"
#include "toshi/TFile.h"
#include "game/ASkinMaterial.h"
#include "toshi/TRenderGCInterface.h"
#include "toshi/TUnk7F2B45F4.h"

extern ASkinMaterial *lbl_801958B4 __asm__("lbl_801958B4");

extern TUnk7F2B45F4 *lbl_801958A8 __asm__("lbl_801958A8");

extern TUnk7F2B45F4 *lbl_801958AC __asm__("lbl_801958AC");

struct TUnkFXMeshData {
    TUINT8 m_aUnk00[0x18];
    const TCHAR *m_szMaterial; // 0x18
};

void AModelLoader::Unk7F060754(TTRB *a_pTRB, TModel *a_pModel, TINT a_iLOD, TModelLOD *a_pLOD, TUnk7F0605D0Lod *a_pInfo)
{
    TINT iNumMeshes = a_pInfo->m_uiNumMeshes + a_pInfo->m_uiNumMeshes2;
    AFXShader *pShader = AFXShader::ms_pSingleton;
    TUnk80196130 *pDefault = TUnk80196130::ms_pSingleton;
    for (TINT iMesh = 0; iMesh < iNumMeshes; iMesh++) {
        TCHAR szName[0x80];
        TMaterial *apVariants[2];
        TStringManager::String8Format(szName, 0x80, "LOD%d_Mesh_%d", a_iLOD, iMesh);
        TUnkFXMeshData *pData = static_cast<TUnkFXMeshData *>(a_pTRB->GetSymbolAddress(szName));
        AFXMesh *pMesh = pShader->CreateMesh(0);
        static_cast<AFXMeshHAL *>(pMesh)->Unk7F050EBC(pData);
        TMaterial *pMaterial = Unk7F05DEEC(pShader, pData->m_szMaterial, apVariants);
        // No material of that name: make one with the default texture. The
        // stage and count are locals set before the test: with constants in
        // the block, the loop pass also moves the format string's address
        // out of the loop, which the original doesn't.
        TINT iStage = 0;
        TINT iNumTextures = 1;
        if (pMaterial == TNULL) {
            pMaterial = pShader->CreateMaterial(0);
            static_cast<AFXMaterial *>(pMaterial)->Create(0);
            pMaterial->SetFlags(1, 0);
            pMaterial->SetTexture(iStage, reinterpret_cast<TTexture *>(pDefault->m_iUnk8));
            pMaterial->SetTextureNum(iNumTextures);
        }
        pMesh->m_pMaterial = pMaterial;
        TMaterial **ppMaterials = &pMesh->m_apMaterials[0];
        ppMaterials[0] = pMaterial;
        ppMaterials[1] = apVariants[0];
        ppMaterials[2] = apVariants[1];
        a_pLOD->ppMeshes[iMesh] = pMesh;
    }
}

void AModelLoader::Unk7F0608AC()
{
    lbl_801958B4 = ASkinShader::ms_pSingleton->CreateMaterial(0);
    lbl_801958B4->Create(9);
}

void AModelLoader::Unk7F060908()
{
    lbl_801958A8->Unk7F2B4570();
    lbl_801958A8 = TNULL;
    lbl_801958AC->Unk7F2B4570();
    lbl_801958AC = TNULL;
}

ASpriteTexture *AModelLoader::Unk7F060948()
{
    return TNULL;
}

ASpriteTexture *AModelLoader::Unk7F060950()
{
    return TNULL;
}

void AModelLoader::Unk7F060958(TFile *a_pFile, TModel *a_pModel, TModelLOD *a_pLOD, TUnk7F0605D0Lod *a_pInfo, void *a_pUser)
{
}

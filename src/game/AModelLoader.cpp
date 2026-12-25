// Unit 0x7F05DBBC-0x7F05EF50: AModelLoader (src/game/AModelLoader.cpp).
#include <new>
// The two strings of these inline functions and TRenderName's error message
// are in this unit's .rodata, although nothing here calls the functions.
#include "toshi/TTextureFactory.h"
#include "toshi/TStringManager.h"
#include "toshi/TShader.h"
#include "toshi/TMaterial.h"
#include "toshi/TMutex.h"
#include "toshi/TTexture.h"
#include "toshi/TRef.h"
#include "game/AMaterialTableEntry.h"
#include "game/AModelLoaderStripped.h"
#include "game/AGUITextureFactory.h"
#include "game/AModelLoader.h"
#include "game/ASkinShader.h"
#include "game/ASkinMaterial.h"
#include "game/ASkinMaterialHAL.h"
#include "game/AStaticInstanceShader.h"
#include "game/AWorldShader.h"
#include "game/ANTWorldShader.h"
#include "game/AFXShader.h"
#include "game/AStaticInstanceMaterial.h"
#include "game/AWorldMaterial.h"
#include "game/ANTWorldMaterial.h"
#include "game/AFXMaterial.h"
#include "game/ALoadingScreenState.h"

// Data outside this unit.
// The used entries of the TRB material table (the second word is unused here).
extern TINT g_aiNumUsedMaterials[] __asm__("g_aiNumUsedMaterials");
extern TMutex *g_pModelLoaderMutex __asm__("g_pModelLoaderMutex");
extern void (*g_pfnMaterialCallback)(void *, void *, void *) __asm__("g_pfnMaterialCallback");
extern TBOOL (*g_pfnTextureCallback)(void *, void *) __asm__("_6TModel.ms_cbModelLoaderTRB");

// This unit's statics.

TClass AModelLoader::ms_oClass("AModelLoader", &TObject::ms_oClass, AModelLoader::CreateTObject,
                               AModelLoader::CreateTObjectInPlace, AModelLoader::InitialiseClass,
                               AModelLoader::DeinitialiseClass, 0x10000, sizeof(AModelLoader), 4);
// The TRB material table of 100 entries and the 512 material records.
AMaterialTableEntry s_aMaterialEntries[100] __asm__("g_aMaterialTable");
TUnk7F05EDC4 g_iModelMatricesReady __asm__("g_iModelMatricesReady");
AModelLoader::AMaterialNode s_aNodes[0x200] __asm__("s_aNodes");
// The 0x20-byte .bss object that follows the material node array (its end).
TUINT8 s_aFrameTextures[0x20] __asm__("s_aFrameTextures");
static T2DList<AModelLoader::AMaterialNode> s_oFreeMaterials __asm__("s_oFreeMaterials");
static T2DList<AModelLoader::AMaterialNode> s_oMaterialList __asm__("s_oMaterialList");
static T2DList<AModelLoader::AMaterialNodeRef> s_oRefList __asm__("s_oRefList");

// The first global symbol of the unit names its two static initialiser
// wrappers (_GLOBAL_.I/.D.GetClass), as in the original.
TClass *AModelLoader::GetClass() const { return &ms_oClass; }

// After GetClass: as the first global definition, the specialisation would
// name the static initialiser wrappers instead of GetClass.
template <> AModelLoader *TSingleton<AModelLoader>::ms_pSingleton = TNULL;
TINT s_iNumRefNodes __asm__("s_iNumRefNodes") = 10;
TMaterial *s_pDefaultMaterial __asm__("s_pDefaultMaterial") = TNULL;
// The materials made with blend mode 5/4/3 when their texture has alpha.
const TCHAR *s_apNames[2] __asm__("s_apNames") = { "SB_VolLight", "SB_Caustics" };
// A zero word after the names that no code reads.
TINT s_iUnusedWord __asm__("s_iUnusedWord") = 0;

TObject *AModelLoader::CreateTObject() { return new AModelLoader(); }
TObject *AModelLoader::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AModelLoader(); }

void AModelLoader::InitialiseClass()
{
    g_pModelLoaderMutex = (TMutex *)TMalloc(0x18, TNULL, TNULL, -1);
    g_pModelLoaderMutex->Create();
}

void AModelLoader::DeinitialiseClass()
{
    g_pModelLoaderMutex->Destroy();
    TFree(g_pModelLoaderMutex);
}

void AModelLoader::AModelLoaderLoadTRBCallback2(void *a_pFile, void *a_pModel, void *a_pUser)
{
    AModelLoader::ms_pSingleton->LoadFromFile((TFile *)a_pFile, (TModel *)a_pModel, a_pUser);
}

TBOOL AModelLoader::AModelLoaderLoadTRBCallback(void *a_pTRB, void *a_pModel)
{
    return AModelLoader::ms_pSingleton->LoadFromTRB((TTRB *)a_pTRB, (TModel *)a_pModel);
}

AModelLoader::AModelLoader()
{
    g_pfnMaterialCallback = AModelLoader::AModelLoaderLoadTRBCallback2;
    g_pfnTextureCallback = AModelLoader::AModelLoaderLoadTRBCallback;

    for (TINT i = 0; i <= 0x1FF; i++)
        s_oFreeMaterials.PushBack(&s_aNodes[i]);

    for (TINT i = 0; i < s_iNumRefNodes; i++) {
        AModelLoader::AMaterialNodeRef *pNode = (AModelLoader::AMaterialNodeRef *)TMalloc(0xC, TNULL, TNULL, -1);
        pNode->m_pNext = pNode;
        pNode->m_pPrev = pNode;
        pNode->m_pMaterial = TNULL;
        s_oRefList.PushBack(pNode);
    }

    g_aiNumUsedMaterials[0] = 0;
    TMaterial *pDefault = s_pDefaultMaterial;

    if (pDefault == TNULL) {
        ASkinMaterial *pMaterial = ASkinShader::ms_pSingleton->CreateMaterial(0);
        pMaterial->Create(9);
        pMaterial->SetFlags(1, 0);
        pMaterial->m_pTextures[0] = (TTexture *)(TUINT)TTextureFactoryHALView::ms_pSingleton->m_iDefaultTexture;
        pMaterial->m_iNumTex = 1;
        s_pDefaultMaterial = pMaterial;
    }
}

AModelLoader::~AModelLoader()
{
    s_oFreeMaterials.ClearList();
    TMaterial *pDefault = s_pDefaultMaterial;
    if (pDefault) {
        pDefault->OnDestroy();
        delete pDefault;
        s_pDefaultMaterial = TNULL;
    }
    s_oRefList.DeleteAll();
    AModelLoader::ms_pSingleton = TNULL;
}

TMaterial *AModelLoader::GetMaterialWithVariants(TShader *a_pShader, const TCHAR *a_szName, TMaterial **a_ppOut)
{
    if (TStringManager::String8Length(a_szName) == 0)
        return TNULL;

    TMaterial *pMaterial = GetMaterial(a_pShader, a_szName, TNULL, 1);
    if (a_ppOut) {
        a_ppOut[0] = GetMaterial(a_pShader, a_szName, "_Var2", 5);
        a_ppOut[1] = GetMaterial(a_pShader, a_szName, "_Var3", 6);
    }
    return pMaterial;
}

TMaterial *AModelLoader::GetMaterial(TShader *a_pShader, const TCHAR *a_szName, const TCHAR *a_szSuffix, TINT a_iType)
{
    TMutexLock oLock(g_pModelLoaderMutex);
    TCHAR szPrefix[0x20];

    if (a_pShader->IsA(&ASkinShader::ms_oClass))
        TStringManager::String8Copy(szPrefix, "ss_", -1);
    else if (a_pShader->IsA(&AStaticInstanceShader::ms_oClass))
        TStringManager::String8Copy(szPrefix, "si_", -1);
    else if (a_pShader->IsA(&AWorldShader::ms_oClass))
        TStringManager::String8Copy(szPrefix, "ws_", -1);
    else if (a_pShader->IsA(&ANTWorldShader::ms_oClass))
        TStringManager::String8Copy(szPrefix, "ws_", -1);
    else if (a_pShader->IsA(&AFXShader::ms_oClass))
        TStringManager::String8Copy(szPrefix, "fx_", -1);
    else
        return TNULL;

    TString8 oFullName(szPrefix);
    oFullName.Concat(a_szName, -1);
    if (a_szSuffix)
        oFullName += a_szSuffix;

    // A material already handed out under this name: move its reference to
    // the front and count the use.
    T2DList<AModelLoader::AMaterialNodeRef>::Iterator itRef, itRefEnd;
    for (itRef = s_oRefList.Begin(), itRefEnd = s_oRefList.End(); itRef != itRefEnd; ++itRef) {
        if (itRef->m_pMaterial && oFullName.Compare(itRef->m_pMaterial->m_szName, -1) == 0) {
            itRef->Remove();
            s_oRefList.InsertAfter(itRef);
            itRef->m_pMaterial->AddUse();
            return itRef->m_pMaterial->m_pMaterial;
        }
    }

    // A material made before: give it a reference again.
    T2DList<AModelLoader::AMaterialNode>::Iterator itMat = s_oMaterialList.Begin();
    TMaterial *pResult = TNULL;
    T2DList<AModelLoader::AMaterialNode>::Iterator itMatEnd = s_oMaterialList.End();
    while (itMat != itMatEnd) {
        if (oFullName.Compare(itMat->m_szName, -1) == 0) {
            AModelLoader::AMaterialNodeRef *pRef = s_oRefList.PopBack();
            pRef->m_pMaterial = itMat;
            s_oRefList.InsertAfter(pRef);
            pResult = itMat->m_pMaterial;
            itMat->AddUse();
            break;
        }
        ++itMat;
    }
    if (pResult == TNULL) {
        // A new material from the table's record.
        AMaterialTableEntry *pEntry = TNULL;
        for (TINT i = 0; i < g_aiNumUsedMaterials[0]; i++) {
            AMaterialTableEntry *pTest = &s_aMaterialEntries[i];
            if (TStringManager::String8Compare(pTest->m_szName, a_szName, -1) == 0) {
                pEntry = pTest;
                break;
            }
        }
        if (pEntry != TNULL) {
            const TCHAR *szTexName = pEntry->m_aNames[a_iType];
            if (a_iType != 1 && (szTexName == TNULL || TStringManager::String8Length(szTexName) == 0))
                return TNULL;

            AModelLoader::AMaterialNode *pNode = s_oFreeMaterials.PopFront();
            TINT iNumTextures = 1;
            ATextureLibraryManager *pTextures = ATextureLibraryManager::ms_pSingleton;
            const TCHAR *szTex2 = pEntry->m_aNames[2];
            const TCHAR *szTex3 = pEntry->m_aNames[3];
            ASpriteTexture *pTex2 = TNULL, *pTex3 = TNULL;
            ATextureLibrary *pMain = pTextures->FindTexture(szTexName);
            TTexture *pTex = TNULL;
            ATextureLibrary *pRef3 = TNULL;
            ATextureLibrary *pRef2 = TNULL;
            if (pMain) {
                pMain->m_iUseCount++;
                pTex = (TTexture *)pMain->m_pTexture;
            }
            if (TStringManager::String8Length(szTex2) != 0) {
                pRef2 = pTextures->FindTexture(szTex2);
                iNumTextures = 2;
                pRef2->m_iUseCount++;
                pTex2 = pRef2->m_pTexture;
            }
            if (TStringManager::String8Length(szTex3) != 0) {
                pRef3 = pTextures->FindTexture(szTex3);
                iNumTextures++;
                pRef3->m_iUseCount++;
                pTex3 = pRef3->m_pTexture;
            }
            if (pTex == TNULL)
                pTex = (TTexture *)TTextureFactoryHALView::ms_pSingleton->m_iDefaultTexture;

            TBOOL bAlpha = TFALSE;
            if (pTex->GetGXFormat() == 5 || pTex->GetGXFormat() == 6 ||
                ((pTex->GetGXFormat() == 8 || pTex->GetGXFormat() == 9 || pTex->GetGXFormat() == 10) &&
                 (pTex->GetGXTlutFormat() == 2 || pTex->GetGXTlutFormat() == 0)))
                bAlpha = TTRUE;

            TBOOL bSpecial = TFALSE;
            if (bAlpha) {
                for (TUINT i = 0; i < 2; i++) {
                    if (TStringManager::String8Compare(s_apNames[i], a_szName, -1) == 0) {
                        bSpecial = TTRUE;
                        break;
                    }
                }
            }

                    if (a_pShader->IsA(&ASkinShader::ms_oClass)) {
                ASkinMaterialHAL *pSkin = static_cast<ASkinMaterialHAL *>(static_cast<ASkinShader *>(a_pShader)->CreateMaterial(TNULL));
                if (TStringManager::String8CompareNoCase(a_szName, "Crab_Glass", -1) == 0)
                    pSkin->Create(2);
                else if (bSpecial)
                    pSkin->Create(5);
                else if (bAlpha)
                    pSkin->Create(1);
                else
                    pSkin->Create(0);

                if (pTex2 == TNULL)
                    pTex2 = Unk7F060948();
                if (pTex3 == TNULL)
                    pTex3 = Unk7F060950();

                pSkin->SetTexture(0, pTex);
                pSkin->SetTextureNum(3);
                pSkin->SetTexture(1, (TTexture *)pTex3);
                pSkin->SetTexture(2, (TTexture *)pTex2);
                if (iNumTextures > 1)
                    pSkin->m_iMultiTexture = 1;
                pResult = pSkin;
            } else if (a_pShader->IsA(&AStaticInstanceShader::ms_oClass)) {
                AStaticInstanceMaterial *pInst = static_cast<AStaticInstanceShader *>(a_pShader)->CreateMaterial(TNULL);
                if (bSpecial)
                    pInst->Create(3);
                else if (bAlpha)
                    pInst->Create(1);
                else
                    pInst->Create(0);
                pInst->SetTexture(0, pTex);
                pInst->SetTextureNum(1);
                pResult = pInst;
            } else if (a_pShader->IsA(&AWorldShader::ms_oClass)) {
                AWorldMaterial *pWorld = static_cast<AWorldShader *>(a_pShader)->CreateMaterial(TNULL);
                if (TStringManager::String8CompareNoCase(a_szName, "D_floor2", -1) == 0)
                    pWorld->Create(6);
                else if (bSpecial)
                    pWorld->Create(4);
                else if (bAlpha)
                    pWorld->Create(1);
                else
                    pWorld->Create(0);
                pWorld->SetTexture(0, pTex);
                pWorld->SetTextureNum(1);
                pResult = pWorld;
            } else if (a_pShader->IsA(&ANTWorldShader::ms_oClass)) {
                ANTWorldMaterial *pWorld = static_cast<ANTWorldShader *>(a_pShader)->CreateMaterial(TNULL);
                if (bSpecial)
                    pWorld->Create(3);
                else if (bAlpha)
                    pWorld->Create(1);
                else
                    pWorld->Create(0);
                pWorld->SetTexture(0, pTex);
                pWorld->SetTextureNum(1);
                pResult = pWorld;
            } else if (a_pShader->IsA(&AFXShader::ms_oClass)) {
                AFXMaterial *pFX = static_cast<AFXShader *>(a_pShader)->CreateMaterial(TNULL);
                if (TStringManager::String8CompareNoCase(a_szName, "Material_50", -1) == 0 ||
                    TStringManager::String8CompareNoCase(a_szName, "Fanray", -1) == 0 || bAlpha)
                    pFX->Create(1);
                else
                    pFX->Create(0);
                pFX->SetTexture(0, pTex);
                pFX->SetTextureNum(1);
                pResult = pFX;
            }

            pNode->m_aRefs[0] = pMain;
            pNode->m_aRefs[3] = pRef3;
            pNode->m_aRefs[4] = pRef2;
            pNode->m_pMaterial = pResult;
            pNode->m_aRefs[1] = TNULL;
            pNode->m_aRefs[2] = TNULL;
            pNode->m_iUseCount = 1;
            TStringManager::String8Copy(pNode->m_szName2, szTexName, 0x20);
            TStringManager::String8Copy(pNode->m_szName, oFullName, 0x40);
            if (oFullName.Length() <= 0x1E)
                pResult->SetName(oFullName.m_pBuffer);
            else {
                oFullName[0x1F] = 0;
                pResult->SetName(oFullName.m_pBuffer);
            }

            s_oMaterialList.InsertAfter(pNode);
            AModelLoader::AMaterialNodeRef *pRef = s_oRefList.PopBack();
            pRef->m_pMaterial = pNode;
            s_oRefList.InsertAfter(pRef);
        }
    }
    return pResult;
}

void AModelLoader::DestroyMaterial(TMaterial *a_pMaterial)
{
    TMutexLock oLock(g_pModelLoaderMutex);
    T2DList<AModelLoader::AMaterialNode>::Iterator it = s_oMaterialList.Begin();
    T2DList<AModelLoader::AMaterialNode>::Iterator itEnd = s_oMaterialList.End();
    while (it != itEnd) {
        if (a_pMaterial == it->m_pMaterial) {
            it->ReleaseUse();
            AModelLoader::AMaterialNode *pNode = it;
            if (pNode->m_iUseCount <= 0) {
                if (it->m_aRefs[0])
                    it->m_aRefs[0]->m_iUseCount--;
                if (it->m_aRefs[3])
                    it->m_aRefs[3]->m_iUseCount--;
                if (it->m_aRefs[4])
                    it->m_aRefs[4]->m_iUseCount--;
                if (it->m_aRefs[1])
                    it->m_aRefs[1]->m_iUseCount--;
                if (it->m_aRefs[2])
                    it->m_aRefs[2]->m_iUseCount--;
                it->m_aRefs[0] = TNULL;
                it->m_aRefs[3] = TNULL;
                it->m_aRefs[4] = TNULL;
                it->m_aRefs[1] = TNULL;
                it->m_aRefs[2] = TNULL;
                it->Remove();
                TMaterial *pMaterial = it->m_pMaterial;
                pMaterial->OnDestroy();
                delete pMaterial;
                it->m_pMaterial = TNULL;
                s_oFreeMaterials.InsertAfter(it);
                T2DList<AModelLoader::AMaterialNodeRef>::Iterator itRef, itRefEnd;
                itRef = s_oRefList.Begin();
                itRefEnd = s_oRefList.End();
                while (itRef != itRefEnd) {
                    if (itRef->m_pMaterial == pNode) {
                        itRef->m_pMaterial = TNULL;
                        break;
                    }
                    ++itRef;
                }
            }
            return;
        }
        ++it;
    }
}

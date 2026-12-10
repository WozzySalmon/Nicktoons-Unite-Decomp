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
#include "game/TUnk8010DBA0.h"
#include "game/TUnk7F05DBBC.h"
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
extern TINT lbl_8017FE18[] __asm__("lbl_8017FE18");
extern TMutex *lbl_80197BF4 __asm__("lbl_80197BF4");
extern void (*lbl_801960D4)(void *, void *, void *) __asm__("lbl_801960D4");
extern TBOOL (*lbl_801960D8)(void *, void *) __asm__("lbl_801960D8");

// This unit's statics.

TClass AModelLoader::ms_oClass("AModelLoader", &TObject::ms_oClass, AModelLoader::CreateTObject,
                               AModelLoader::CreateTObjectInPlace, AModelLoader::InitialiseClass,
                               AModelLoader::DeinitialiseClass, 0x10000, sizeof(AModelLoader), 4);
static TUnk7F05EDC4 s_oDelay __asm__("lbl_80197338");
// The 0x20-byte .bss object that follows the material node array (its end).
TUINT8 s_aUnk80125740[0x20] __asm__("lbl_80125740");
// The 512 material records and the TRB material table of 100 entries.
AModelLoader::TUnk7F05EBC4 s_aNodes[0x200] __asm__("lbl_80114F40");
TUnk8010DBA0 s_aMaterialEntries[100] __asm__("lbl_8010DBA0");
static T2DList<AModelLoader::TUnk7F05EBC4> s_oFreeMaterials __asm__("lbl_8019733C");
static T2DList<AModelLoader::TUnk7F05EBC4> s_oMaterialList __asm__("lbl_80197344");
static T2DList<AModelLoader::TUnk7F05EBF0> s_oRefList __asm__("lbl_8019734C");
extern const TCHAR *s_apNames[2] __asm__("lbl_80195894");
extern TINT s_iNumRefNodes __asm__("lbl_8019588C");
extern TMaterial *s_pDefaultMaterial __asm__("lbl_80195890");

// The first global symbol of the unit names its two static initialiser
// wrappers (_GLOBAL_.I/.D.GetClass), as in the original.
TClass *AModelLoader::GetClass() const { return &ms_oClass; }

// The T2DList copies ProDG emitted for these node types.

// The out-of-line copy of T2DList<AModelLoader::TUnk7F05EBC4>::Clear (its
// name is unknown) that the destructor below calls.
static void Unk7F05EC1C(T2DList<AModelLoader::TUnk7F05EBC4> *a_pList)
    __asm__("Unk7F05EC1C__t7T2DList1ZQ212AModelLoader12TUnk7F05EBC4");

static void Unk7F05EC1C(T2DList<AModelLoader::TUnk7F05EBC4> *a_pList)
{
    a_pList->Clear();
}

// The out-of-line DeleteAll of the reference list.
template <> void T2DList<AModelLoader::TUnk7F05EBF0>::DeleteAll()
{
    while (!IsEmpty()) {
        AModelLoader::TUnk7F05EBF0 *pNode = PopFront();
        if (pNode)
            TFree(pNode);
    }
}

TObject *AModelLoader::CreateTObject() { return new AModelLoader(); }
TObject *AModelLoader::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AModelLoader(); }

void AModelLoader::InitialiseClass()
{
    lbl_80197BF4 = (TMutex *)TMalloc(0x18, TNULL, TNULL, -1);
    lbl_80197BF4->Create();
}

void AModelLoader::DeinitialiseClass()
{
    lbl_80197BF4->Destroy();
    TFree(lbl_80197BF4);
}

void AModelLoader::AModelLoaderLoadTRBCallback2(void *a_pFile, void *a_pModel, void *a_pUser)
{
    AModelLoader::ms_pSingleton->Unk7F060420((TFile *)a_pFile, (TModel *)a_pModel, a_pUser);
}

TBOOL AModelLoader::AModelLoaderLoadTRBCallback(void *a_pTRB, void *a_pModel)
{
    return AModelLoader::ms_pSingleton->Unk7F0605D0((TTRB *)a_pTRB, (TModel *)a_pModel);
}

AModelLoader::AModelLoader()
{
    lbl_801960D4 = AModelLoader::AModelLoaderLoadTRBCallback2;
    lbl_801960D8 = AModelLoader::AModelLoaderLoadTRBCallback;

    for (TINT i = 0; i <= 0x1FF; i++)
        s_oFreeMaterials.PushBack(&s_aNodes[i]);

    for (TINT i = 0; i < s_iNumRefNodes; i++) {
        AModelLoader::TUnk7F05EBF0 *pNode = (AModelLoader::TUnk7F05EBF0 *)TMalloc(0xC, TNULL, TNULL, -1);
        pNode->m_pNext = pNode;
        pNode->m_pPrev = pNode;
        pNode->m_pMaterial = TNULL;
        s_oRefList.PushBack(pNode);
    }

    lbl_8017FE18[0] = 0;
    TMaterial *pDefault = s_pDefaultMaterial;

    if (pDefault == TNULL) {
        ASkinMaterial *pMaterial = ASkinShader::ms_pSingleton->CreateMaterial(0);
        pMaterial->Create(9);
        pMaterial->SetFlags(1, 0);
        pMaterial->m_pTextures[0] = (TTexture *)(TUINT)TUnk80196130::ms_pSingleton->m_iUnk8;
        pMaterial->m_iNumTex = 1;
        s_pDefaultMaterial = pMaterial;
    }
}

AModelLoader::~AModelLoader()
{
    Unk7F05EC1C(&s_oFreeMaterials);
    TMaterial *pDefault = s_pDefaultMaterial;
    if (pDefault) {
        pDefault->OnDestroy();
        delete pDefault;
        s_pDefaultMaterial = TNULL;
    }
    s_oRefList.DeleteAll();
    AModelLoader::ms_pSingleton = TNULL;
}

TMaterial *AModelLoader::Unk7F05DEEC(TShader *a_pShader, const TCHAR *a_szName, TMaterial **a_ppOut)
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
    TMutexLock oLock(lbl_80197BF4);
    TCHAR szPrefix[0x20];
    TMaterial *pResult = TNULL;
    TINT iNum = 1;
    T2DList<AModelLoader::TUnk7F05EBC4>::Iterator itMat, itMatEnd;
    T2DList<AModelLoader::TUnk7F05EBF0>::Iterator itRef, itRefEnd;
    const TCHAR *szName1, *szName2;

    const TCHAR *szPrefixSrc;
    if (a_pShader->GetClass()->IsA(&ASkinShader::ms_oClass))
        szPrefixSrc = "ss_";
    else if (a_pShader->GetClass()->IsA(&AStaticInstanceShader::ms_oClass))
        szPrefixSrc = "si_";
    else if (a_pShader->GetClass()->IsA(&AWorldShader::ms_oClass))
        szPrefixSrc = "ws_";
    else if (a_pShader->GetClass()->IsA(&ANTWorldShader::ms_oClass))
        szPrefixSrc = "ws_";
    else if (a_pShader->GetClass()->IsA(&AFXShader::ms_oClass))
        szPrefixSrc = "fx_";
    else
        return TNULL;

    TStringManager::String8Copy(szPrefix, szPrefixSrc, -1);
    TString8 oFullName(szPrefix);
    oFullName.Concat(a_szName, -1);
    if (a_szSuffix)
        oFullName += a_szSuffix;

    itRef = s_oRefList.Begin();
    itRefEnd = s_oRefList.End();
    while (itRef != itRefEnd) {
        if (oFullName.Compare(itRef->m_pMaterial->m_szName, -1) == 0) {
            AModelLoader::TUnk7F05EBF0 *pFound = s_oRefList.PopBack();
            pFound->m_pMaterial = itRef->m_pMaterial;
            s_oRefList.InsertAfter(pFound);
            pResult = itRef->m_pMaterial->m_pMaterial;
            itRef->m_pMaterial->AddUse();
            return pResult;
        }
        ++itRef;
    }

    TUnk8010DBA0 *pEntry = TNULL;
    for (TINT i = 0; i < lbl_8017FE18[0]; i++) {
        TUnk8010DBA0 *pTest = &s_aMaterialEntries[i];
        if (TStringManager::String8Compare(pTest->m_aNames[0], a_szName, -1) == 0) {
            pEntry = pTest;
            break;
        }
    }
    if (pEntry == TNULL)
        return TNULL;

    szName1 = pEntry->m_aNames[a_iType];
    if (a_iType != 1 && (szName1 == TNULL || TStringManager::String8Length(szName1) == 0))
        return TNULL;

    TUnk7F05A510 *pMain = TUnk7F05A498::ms_pSingleton->Unk7F05A510(szName1);
    TUnk7F05A510 *pCount1 = TNULL, *pCount2 = TNULL;
    ASpriteTexture *iAlt1 = TNULL, *iAlt2 = TNULL;
    if (pMain) {
        pMain->m_iUnk18++;
        iAlt1 = pMain->m_pTexture;
    }
    if (TStringManager::String8Length(pEntry->m_aNames[2]) != 0) {
        iNum = 2;
        pCount1 = TUnk7F05A498::ms_pSingleton->Unk7F05A510(pEntry->m_aNames[2]);
        pCount1->m_iUnk18++;
        iAlt1 = pCount1->m_pTexture;
    }
    if (TStringManager::String8Length(pEntry->m_aNames[3]) != 0) {
        iNum++;
        pCount2 = TUnk7F05A498::ms_pSingleton->Unk7F05A510(pEntry->m_aNames[3]);
        pCount2->m_iUnk18++;
        iAlt2 = pCount2->m_pTexture;
    }

    ASpriteTexture *pTex = pMain ? pMain->m_pTexture : TNULL;
    if (pTex == TNULL)
        pTex = (ASpriteTexture *)TUnk80196130::ms_pSingleton->m_iUnk8;

    TBOOL bAlpha = TFALSE;
    TINT iFormat = pTex->m_iUnk70;
    if (iFormat == 5 || iFormat == 6 || ((iFormat == 8 || iFormat == 9 || iFormat == 10) &&
        (pTex->m_iUnk74 == 2 || pTex->m_iUnk74 == 0)))
        bAlpha = TTRUE;

    TBOOL bSpecial = TFALSE;
    if (bAlpha) {
        for (TINT i = 0; i < 2; i++) {
            if (TStringManager::String8Compare(s_apNames[i], a_szName, -1) == 0)
                bSpecial = TTRUE;
        }
    }

    szName1 = pEntry->m_aNames[2];
    szName2 = pEntry->m_aNames[3];
    if (a_pShader->GetClass()->IsA(&ASkinShader::ms_oClass)) {
        ASkinMaterialHAL *pSkin = static_cast<ASkinMaterialHAL *>(ASkinShader::ms_pSingleton->CreateMaterial(0));
        if (TStringManager::String8CompareNoCase(a_szName, "Crab_Glass", -1) == 0)
            pSkin->Create(2);
        else if (bSpecial)
            pSkin->Create(5);
        else if (bAlpha)
            pSkin->Create(1);
        else
            pSkin->Create(0);

        if (iAlt1 == 0)
            iAlt1 = AModelLoader::ms_pSingleton->Unk7F060948();
        if (iAlt2 == 0)
            iAlt2 = AModelLoader::ms_pSingleton->Unk7F060950();

        pSkin->m_pTextures[0] = (TTexture *)pTex;
        pSkin->m_Flags = 3;
        pSkin->m_pTextures[2] = (TTexture *)iAlt1;
        pSkin->m_pTextures[1] = (TTexture *)iAlt2;
        if (iNum > 1)
            pSkin->m_iUnk60 = 1;
        pResult = pSkin;
    } else if (a_pShader->GetClass()->IsA(&AStaticInstanceShader::ms_oClass)) {
        AStaticInstanceMaterial *pInst = AStaticInstanceShader::ms_pSingleton->CreateMaterial(0);
        pInst->Create(bSpecial ? 3 : (bAlpha ? 1 : 0));
        pInst->m_pTextures[0] = (TTexture *)pTex;
        pInst->m_Flags = 1;
        pResult = pInst;
    } else if (a_pShader->GetClass()->IsA(&AWorldShader::ms_oClass)) {
        AWorldMaterial *pWorld = AWorldShader::ms_pSingleton->CreateMaterial(0);
        if (TStringManager::String8CompareNoCase(a_szName, "D_floor2", -1) == 0)
            pWorld->Create(6);
        else if (bSpecial)
            pWorld->Create(4);
        else
            pWorld->Create(bAlpha ? 1 : 0);
        pWorld->m_pTextures[0] = (TTexture *)pTex;
        pWorld->m_Flags = 1;
        pResult = pWorld;
    } else if (a_pShader->GetClass()->IsA(&ANTWorldShader::ms_oClass)) {
        ANTWorldMaterial *pWorld = ANTWorldShader::ms_pSingleton->CreateMaterial(0);
        pWorld->Create(bSpecial ? 3 : (bAlpha ? 1 : 0));
        pWorld->m_pTextures[0] = (TTexture *)pTex;
        pWorld->m_Flags = 1;
        pResult = pWorld;
    } else if (a_pShader->GetClass()->IsA(&AFXShader::ms_oClass)) {
        AFXMaterial *pFX = AFXShader::ms_pSingleton->CreateMaterial(0);
        if (TStringManager::String8CompareNoCase(a_szName, "Material_50", -1) == 0 ||
            TStringManager::String8CompareNoCase(a_szName, "Fanray", -1) == 0 || bAlpha)
            pFX->Create(1);
        else
            pFX->Create(0);
        pFX->m_pTextures[0] = (TTexture *)pTex;
        pFX->m_Flags = 1;
        pResult = pFX;
    }

    AModelLoader::TUnk7F05EBC4 *pNode = s_oFreeMaterials.PopFront();
    pNode->m_aRefs[0] = pMain;
    pNode->m_aRefs[3] = pCount2;
    pNode->m_aRefs[4] = pCount1;
    pNode->m_pMaterial = pResult;
    pNode->m_aRefs[1] = TNULL;
    pNode->m_aRefs[2] = TNULL;
    pNode->m_iUseCount = 1;
    TStringManager::String8Copy(pNode->m_szName2, szName1, 0x20);
    TStringManager::String8Copy(pNode->m_szName, oFullName, 0x40);
    if (oFullName.Length() <= 0x1E)
        pResult->SetName(oFullName);
    else {
        oFullName[0x1F] = 0;
        pResult->SetName(oFullName);
    }

    s_oMaterialList.InsertAfter(pNode);
    AModelLoader::TUnk7F05EBF0 *pRef = s_oRefList.PopBack();
    pRef->m_pMaterial = pNode;
    s_oRefList.InsertAfter(pRef);
    return pResult;
}

void AModelLoader::DestroyMaterial(TMaterial *a_pMaterial)
{
    TMutexLock oLock(lbl_80197BF4);
    T2DList<AModelLoader::TUnk7F05EBC4>::Iterator it = s_oMaterialList.Begin();
    T2DList<AModelLoader::TUnk7F05EBC4>::Iterator itEnd = s_oMaterialList.End();
    while (it != itEnd) {
        if (a_pMaterial == it->m_pMaterial) {
            it->ReleaseUse();
            AModelLoader::TUnk7F05EBC4 *pNode = it;
            if (pNode->m_iUseCount <= 0) {
                if (it->m_aRefs[0])
                    it->m_aRefs[0]->m_iUnk18--;
                if (it->m_aRefs[3])
                    it->m_aRefs[3]->m_iUnk18--;
                if (it->m_aRefs[4])
                    it->m_aRefs[4]->m_iUnk18--;
                if (it->m_aRefs[1])
                    it->m_aRefs[1]->m_iUnk18--;
                if (it->m_aRefs[2])
                    it->m_aRefs[2]->m_iUnk18--;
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
                T2DList<AModelLoader::TUnk7F05EBF0>::Iterator itRef, itRefEnd;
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

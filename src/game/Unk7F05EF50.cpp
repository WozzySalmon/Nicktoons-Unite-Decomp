// Unit 0x7F05EF50-0x7F062D44: the model manager (TUnk7F05EF50, at
// AApplication+0x40): a map from lower-cased names to model entries and two
// lists of model loader jobs. The unit also holds the model loader's TRB
// callbacks (AModelLoader) and the scene loader.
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
#include "toshi/TRenderGCInterface.h"
#include "toshi/TUnk7F2B45F4.h"

extern T2GlobalAllocator lbl_80197624;
extern TUnk7F053798 *lbl_80195844 __asm__("lbl_80195844");

typedef TUnk7F05EF50::ModelMap ModelMap;
typedef ModelMap::Tree TreeUnk;
typedef ModelMap::Pair PairUnk;

// GCC writes the map's members out of line in this unit, as in the original.
template<> TreeUnk::T2RedBlackTree(T2Allocator *a_pAllocator)
    : T2GenericRedBlackTree(a_pAllocator)
{
}

template<> TreeUnk::~T2RedBlackTree()
{
}

template<> ModelMap::T2Map(T2Allocator *a_pAllocator)
    : TreeUnk(a_pAllocator)
{
}

template<> ModelMap::~T2Map()
{
}

template<> ModelMap::Iterator ModelMap::End()
{
    return TreeUnk::End();
}

template<> ModelMap::Iterator ModelMap::Begin()
{
    return TreeUnk::Begin();
}

template<>
void TreeUnk::Erase(Node *&a_rpFirst, Node *&a_rpLast)
{
    Node *pNode = a_rpFirst;
    TBOOL bContinue = pNode != a_rpLast;
    while (bContinue) {
        Node *pDeleted = pNode;
        pNode = static_cast<Node *>(GetSuccessorOf(pDeleted));
        DeleteNode(pDeleted);
        m_pAllocator->Delete(pDeleted);
        bContinue = pNode != a_rpLast;
    }
}

template<>
void ModelMap::Clear()
{
    Iterator oFirst = Begin();
    Iterator oLast = End();
    Tree::Erase(oFirst.m_pNode, oLast.m_pNode);
}

template<> TreeUnk::Iterator TreeUnk::Insert(const PairUnk &a_rValue)
{
    Node *pNode = m_pAllocator->New<Node>(a_rValue);
    pNode->m_pRight = &ms_oNil;
    pNode->m_pLeft = &ms_oNil;

    Node *pCurrent = static_cast<Node *>(m_oRoot.m_pLeft);
    Node *pInsertTo = static_cast<Node *>(&m_oRoot);
    while (pCurrent != &ms_oNil) {
        pInsertTo = pCurrent;
        pCurrent = static_cast<Node *>(PairUnk::Compare(pCurrent->m_Value, a_rValue) > 0 ? pCurrent->m_pLeft : pCurrent->m_pRight);
    }
    pNode->m_pParent = pInsertTo;
    if (pInsertTo == &m_oRoot || PairUnk::Compare(pInsertTo->m_Value, a_rValue) > 0)
        pInsertTo->m_pLeft = pNode;
    else
        pInsertTo->m_pRight = pNode;
    T2GenericRedBlackTree::Insert(pNode);
    return pNode;
}

template<>
ModelMap::Iterator ModelMap::Insert(const TString8 &a_rKey, TUnk7F05ABDC *const &a_rValue)
{
    Pair oPair(a_rKey);
    Pair *pPair = &oPair;
    pPair->m_Second = a_rValue;
    return Tree::Insert(oPair);
}

template<> void ModelMap::Remove(Iterator a_oIterator)
{
    Node *pDeleted = static_cast<Node *>(DeleteNode(a_oIterator.m_pNode));
    m_pAllocator->Delete(pDeleted);
}

TUnk7F05EF50::TUnk7F05EF50()
    : m_oModels(&lbl_80197624)
{
    new TUnk80195870;
    new TUnk7F053798(0x100, 0x100);
}

TUnk7F05EF50::~TUnk7F05EF50()
{
    if (TUnk80195870::ms_pSingleton)
        TUnk80195870::ms_pSingleton->Unk7F059E14(3);
    if (lbl_80195844)
        lbl_80195844->Unk7F053870(3);
    Unk7F05F45C();
    TRenderInterface *pRender = TRenderInterface::ms_pSingleton;
    pRender->FlushDyingResources();
    pRender->FlushDyingResources();
    pRender->FlushDyingResources();
    Unk7F060400();
}

TUnk7F021D50Model *TUnk7F05EF50::Unk7F05F088(TString8 &a_rName)
{
    ModelMap::Iterator it;
    ModelMap::Iterator oFound = m_oModels.Find(a_rName);
    it = oFound;
    ModelMap::Iterator oEnd = m_oModels.End();
    if (it.m_pNode == oEnd.m_pNode)
        return TNULL;
    return reinterpret_cast<TUnk7F021D50Model *>(it->m_Second);
}

TBOOL TUnk7F05EF50::Unk7F05F15C(const TString8 &a_rName)
{
    TString8 oName(a_rName, TNULL);
    ModelMap::Iterator it;
    oName = oName.MakeLower();
    ModelMap::Iterator oFound = m_oModels.Find(oName);
    it = oFound;
    ModelMap::Iterator oEnd = m_oModels.End();
    return it != oEnd;
}

AModelInstance *TUnk7F05EF50::Unk7F05F25C(const TString8 &a_rName)
{
    TString8 oName(a_rName, TNULL);
    ModelMap::Iterator it;
    TUnk7F05ABDC *pEntry = TNULL;
    oName = oName.MakeLower();
    ModelMap::Iterator oFound = m_oModels.Find(oName);
    it = oFound;
    ModelMap::Iterator oEnd = m_oModels.End();
    if (it != oEnd)
        pEntry = it->m_Second;
    return Unk7F05F37C(pEntry);
}

AModelInstance *TUnk7F05EF50::Unk7F05F37C(TUnk7F05ABDC *a_pEntry)
{
    TRef<AModelInstance> oModel = a_pEntry->Unk7F05B10C();
    return oModel;
}

void TUnk7F05EF50::Unk7F05F410(AModelInstance *a_pModel)
{
    ModelMap::Iterator it = Unk7F05F680(&m_oModels, reinterpret_cast<TUnk7F05ABDC *>(a_pModel->m_pUnk18));
    it->m_Second->Unk7F05B290(a_pModel);
}

void TUnk7F05EF50::Unk7F05F45C()
{
    while (m_oActive.Begin() != m_oActive.End()) {
        JobNode *pNode = static_cast<JobNode *>(m_oActive.PopBack());
        AModelLoaderJob *pJob = &pNode->m_oJob;
        while (pJob->m_bIsFinished == 0)
            ;
        delete pNode;
    }
    while (m_oFree.Begin() != m_oFree.End()) {
        JobNode *pNode = static_cast<JobNode *>(m_oFree.PopFront());
        delete pNode;
    }
    ModelMap::Iterator it = m_oModels.Begin();
    ModelMap::Iterator oCurrent;
    while (it != m_oModels.End()) {
        oCurrent = it;
        ++it;
        while (oCurrent->m_Second->m_iUnk4C != 0)
            ;
        Unk7F05F640(oCurrent->m_Second);
    }
    m_oModels.Clear();
}

TUnk7F05ABDC *TUnk7F05EF50::Unk7F05F5A4(const TString8 &a_rFirst, const TString8 &a_rSecond)
{
    return new TUnk7F05ABDC(TFALSE, a_rFirst, a_rSecond);
}

TUnk7F05ABDC *TUnk7F05EF50::Unk7F05F5F4(TFile *a_pFile, const TString8 &a_rName)
{
    return new TUnk7F05ABDC(a_pFile, a_rName);
}

void TUnk7F05EF50::Unk7F05F640(TUnk7F05ABDC *a_pEntry)
{
    delete a_pEntry;
}

TUnk7F05EF50::ModelMap::Iterator TUnk7F05EF50::Unk7F05F680(ModelMap *a_pMap, TUnk7F05ABDC *a_pEntry)
{
    ModelMap::Iterator it = a_pMap->Begin();
    ModelMap::Iterator oEnd = a_pMap->End();
    while (it != oEnd) {
        if (it->m_Second == a_pEntry)
            return it;
        ++it;
    }
    return oEnd;
}

TBOOL TUnk7F05EF50::Unk7F05F710(TFile *a_pFile, const TString8 &a_rName)
{
    TString8 oName(a_rName, TNULL);
    oName = oName.MakeLower();
    ModelMap::Iterator it = m_oModels.Find(oName);
    if (it != m_oModels.End())
        return TTRUE;
    it = ModelMap::Iterator();
    TUnk7F05ABDC *pEntry = TNULL;
    pEntry = Unk7F05F5F4(a_pFile, oName);
    ModelMap::Iterator oNew = m_oModels.Insert(oName, pEntry);
    return TFALSE;
}

TBOOL TUnk7F05EF50::Unk7F05F858(const TString8 &a_rName, const TString8 &a_rFile)
{
    TString8 oName(a_rName, TNULL);
    oName = oName.MakeLower();
    TString8 oFile(a_rFile, TNULL);
    oFile = oFile.MakeLower();
    ModelMap::Iterator it = m_oModels.Find(oFile);
    if (it != m_oModels.End())
        return TTRUE;
    it = ModelMap::Iterator();
    TUnk7F05ABDC *pEntry = TNULL;
    pEntry = Unk7F05F5A4(oName, oFile);
    ModelMap::Iterator oNew = m_oModels.Insert(oFile, pEntry);
    return TFALSE;
}

TBOOL TUnk7F05EF50::Unk7F05F9DC()
{
    T2SList<JobNode>::Iterator it = m_oActive.Begin();
    JobNode *pNode = TNULL;
    JobNode *pUnused = TNULL;
    T2GenericSList::Node *pEnd = m_oActive.End();
    while (it.m_pNode != pEnd) {
        pNode = it;
        it++;
        if (pNode->m_oJob.m_bIsFinished != 0) {
            pNode->m_pEntry->Unk7F05AF0C();
            pNode->m_pEntry = TNULL;
            m_oActive.Erase(pNode);
            m_oFree.PushBack(pNode);
        }
    }
    return m_oActive.Begin() != m_oActive.End();
}

TUnk7F05ABDC *TUnk7F05EF50::Unk7F05FAA0(const TString8 &a_rName, const TString8 &a_rFile, TTRB::t_MemoryFuncAlloc a_fnAlloc, TTRB::t_MemoryFuncDealloc a_fnDealloc)
{
    TString8 oName(a_rName, TNULL);
    oName = oName.MakeLower();
    TString8 oFile(a_rFile, TNULL);
    oFile = oFile.MakeLower();
    TUnk7F05ABDC *pEntry = new TUnk7F05ABDC(TTRUE, oName, oFile);
    m_oModels.Insert(oFile, pEntry);
    if (m_oFree.Begin() == m_oFree.End())
        m_oFree.PushBack(new JobNode);
    JobNode *pNode = static_cast<JobNode *>(m_oFree.PopBack());
    TTRB *pTRB = new TTRB;
    if (a_fnAlloc != TNULL)
        pTRB->SetMemoryFunctions(a_fnAlloc, a_fnDealloc, TNULL);
    pNode->m_oJob.InitJob(pEntry->m_pUnk04, pTRB, a_rName.m_pBuffer);
    TUnk80195F10::ms_pSingleton->Unk7F23F19C(&pNode->m_oJob);
    pNode->m_pEntry = pEntry;
    m_oActive.PushBack(pNode);
    return pEntry;
}

void TUnk7F05EF50::Unk7F05FC38(const TString8 &a_rName)
{
    TString8 oName(a_rName, TNULL);
    oName = oName.MakeLower();
    ModelMap::Iterator it;
    ModelMap::Iterator oFound = m_oModels.Find(oName);
    it = oFound;
    ModelMap::Iterator oEnd = m_oModels.End();
    if (it != oEnd) {
        TUnk7F05ABDC *pEntry = it->m_Second;
        if (pEntry->m_oUnk14.Unk7F00625C() == 0) {
            while (pEntry->m_iUnk4C != 0)
                ;
            Unk7F05F640(pEntry);
            m_oModels.Remove(it);
        }
    }
}

void TUnk7F05EF50::Unk7F05FD70(TFLOAT a_fUnk)
{
    ModelMap::Iterator it;
    ModelMap::Iterator oEnd;
    it = m_oModels.Begin();
    oEnd = m_oModels.End();
    while (it != oEnd) {
        if (it->m_Second->m_iUnk4C == 0)
            it->m_Second->Unk7F05B5C0(a_fUnk);
        ++it;
    }
    lbl_80195844->Unk7F05393C();
}

void TUnk7F05EF50::Unk7F05FE2C()
{
    ModelMap::Iterator it;
    ModelMap::Iterator oEnd;
    it = m_oModels.Begin();
    oEnd = m_oModels.End();
    while (it != oEnd) {
        TUnk7F05ABDC *pEntry = it->m_Second;
        if (pEntry->m_iUnk4C == 0 && pEntry->m_iUnk48 == 1)
            pEntry->Unk7F05B68C();
        ++it;
    }
    it = m_oModels.Begin();
    while (it != oEnd) {
        TUnk7F05ABDC *pEntry = it->m_Second;
        if (pEntry->m_iUnk4C == 0 && pEntry->m_iUnk48 == 0)
            pEntry->Unk7F05B68C();
        ++it;
    }
}

void TUnk7F05EF50::Unk7F05FF4C(void (*a_pFunc)(TUnk7F05ABDC *))
{
    ModelMap::Iterator it = m_oModels.Begin();
    ModelMap::Iterator oEnd = m_oModels.End();
    while (it != oEnd) {
        a_pFunc(it->m_Second);
        ++it;
    }
}

// The tables the model's "Materials" symbol is copied to.
extern TUINT8 lbl_8010DBA0[] __asm__("lbl_8010DBA0");
extern TUnk7F0605D0Materials lbl_8017FE10 __asm__("lbl_8017FE10");

TBOOL AModelLoader::Unk7F0605D0(TTRB *a_pTRB, TModel *a_pModel)
{
    TUINT32 uiLOD = 0;
    TUnk7F0605D0Header *pHeader = static_cast<TUnk7F0605D0Header *>(a_pTRB->GetSymbolAddress("Header"));
    TUnk7F0605D0Materials *pMaterials = static_cast<TUnk7F0605D0Materials *>(a_pTRB->GetSymbolAddress("Materials"));
    TUtil::MemCopy(lbl_8010DBA0, pMaterials + 1, pMaterials->m_uiSize);
    lbl_8017FE10 = *pMaterials;
    a_pModel->m_iNumLODs = pHeader->m_uiNumLODs;
    a_pModel->m_fUnk0C = pHeader->m_fUnk04;
    TModelLOD *pLOD = &a_pModel->m_LODs[0];
    TUnk7F0605D0Lod *pInfo = pHeader->m_pLODs;
    while (uiLOD < pHeader->m_uiNumLODs) {
        pLOD->iNumMeshes = pInfo->m_uiNumMeshes;
        pLOD->ppMeshes = static_cast<TMesh **>(TMalloc(pInfo->m_uiNumMeshes * 4, TNULL, TNULL, -1));
        pLOD->m_aBoundingSphere[0] = pInfo->m_aSphere[0];
        pLOD->m_aBoundingSphere[1] = pInfo->m_aSphere[1];
        pLOD->m_aBoundingSphere[2] = pInfo->m_aSphere[2];
        pLOD->m_aBoundingSphere[3] = pInfo->m_aSphere[3];
        if (pInfo->m_uiType == 2) {
            Unk7F060AB4(a_pTRB, a_pModel, uiLOD, pLOD, pInfo);
        } else if (pInfo->m_uiType == 0) {
            Unk7F06095C(a_pTRB, a_pModel, uiLOD, pLOD, pInfo);
        } else {
            if (pInfo->m_uiType != 7)
                return TFALSE;
            Unk7F060754(a_pTRB, a_pModel, uiLOD, pLOD, pInfo);
        }
        uiLOD++;
        pLOD++;
        pInfo++;
    }
    return TTRUE;
}

// The data a mesh is made from: the name of its material is at one offset in
// each kind.
struct TUnkSkinMeshData {
    TUINT8 m_aUnk00[0x14];
    const TCHAR *m_szMaterial; // 0x14
};

struct TUnkFXMeshData {
    TUINT8 m_aUnk00[0x18];
    const TCHAR *m_szMaterial; // 0x18
};

struct TUnkWorldMeshData {
    TUINT8 m_aUnk00[0x28];
    const TCHAR *m_szMaterial; // 0x28
};

void AModelLoader::Unk7F06095C(TTRB *a_pTRB, TModel *a_pModel, TINT a_iLOD, TModelLOD *a_pLOD, TUnk7F0605D0Lod *a_pInfo)
{
    TINT iMesh = 0;
    TINT iNumMeshes = a_pInfo->m_uiNumMeshes + a_pInfo->m_uiNumMeshes2;
    ASkinShader *pShader = ASkinShader::ms_pSingleton;
    TUnk80196130 *pDefault = TUnk80196130::ms_pSingleton;
    if (iMesh < iNumMeshes) {
        TINT iOffset = 0;
        do {
            TCHAR szName[0x80];
            TMaterial *apVariants[2];
            TStringManager::String8Format(szName, 0x80, "LOD%d_Mesh_%d", a_iLOD, iMesh);
            TUnkSkinMeshData *pData = static_cast<TUnkSkinMeshData *>(a_pTRB->GetSymbolAddress(szName));
            ASkinMesh *pMesh = pShader->CreateMesh(0);
            static_cast<ASkinMaterialHAL *>(reinterpret_cast<TMaterial *>(pMesh))->Unk7F04A264(reinterpret_cast<TTexture *>(pData));
            TMaterial *pMaterial = Unk7F05DEEC(pShader, pData->m_szMaterial, apVariants);
            if (pMaterial == TNULL) {
                pMaterial = pShader->CreateMaterial(0);
                static_cast<ASkinMaterial *>(pMaterial)->Create(0);
                pMaterial->SetFlags(1, 0);
                pMaterial->m_iNumTex = 1;
                pMaterial->m_pTextures[0] = reinterpret_cast<TTexture *>(pDefault->m_iUnk8);
            }
            pMesh->m_apMaterials[0] = pMaterial;
            TMaterial **ppMaterials = &pMesh->m_apMaterials[0];
            pMesh->m_pMaterial = pMaterial;
            iMesh++;
            ppMaterials[1] = apVariants[0];
            ppMaterials[2] = apVariants[1];
            *reinterpret_cast<TMesh **>(iOffset + reinterpret_cast<TUINT>(a_pLOD->ppMeshes)) = pMesh;
            iOffset += 4;
        } while (iMesh < iNumMeshes);
    }
}

void AModelLoader::Unk7F060754(TTRB *a_pTRB, TModel *a_pModel, TINT a_iLOD, TModelLOD *a_pLOD, TUnk7F0605D0Lod *a_pInfo)
{
    TINT iMesh = 0;
    TINT iNumMeshes = a_pInfo->m_uiNumMeshes + a_pInfo->m_uiNumMeshes2;
    AFXShader *pShader = AFXShader::ms_pSingleton;
    TUnk80196130 *pDefault = TUnk80196130::ms_pSingleton;
    if (iMesh < iNumMeshes) {
        TINT iOffset = 0;
        do {
            TCHAR szName[0x80];
            TMaterial *apVariants[2];
            TStringManager::String8Format(szName, 0x80, "LOD%d_Mesh_%d", a_iLOD, iMesh);
            TUnkFXMeshData *pData = static_cast<TUnkFXMeshData *>(a_pTRB->GetSymbolAddress(szName));
            AFXMesh *pMesh = pShader->CreateMesh(0);
            static_cast<AFXMeshHAL *>(pMesh)->Unk7F050EBC(pData);
            TMaterial *pMaterial = Unk7F05DEEC(pShader, pData->m_szMaterial, apVariants);
            if (pMaterial == TNULL) {
                pMaterial = pShader->CreateMaterial(0);
                static_cast<AFXMaterial *>(pMaterial)->Create(0);
                pMaterial->SetFlags(1, 0);
                pMaterial->m_iNumTex = 1;
                pMaterial->m_pTextures[0] = reinterpret_cast<TTexture *>(pDefault->m_iUnk8);
            }
            pMesh->m_apMaterials[0] = pMaterial;
            TMaterial **ppMaterials = &pMesh->m_apMaterials[0];
            pMesh->m_pMaterial = pMaterial;
            iMesh++;
            ppMaterials[1] = apVariants[0];
            ppMaterials[2] = apVariants[1];
            *reinterpret_cast<TMesh **>(iOffset + reinterpret_cast<TUINT>(a_pLOD->ppMeshes)) = pMesh;
            iOffset += 4;
        } while (iMesh < iNumMeshes);
    }
}

void AModelLoader::Unk7F060AB4(TTRB *a_pTRB, TModel *a_pModel, TINT a_iLOD, TModelLOD *a_pLOD, TUnk7F0605D0Lod *a_pInfo)
{
    TINT iMesh = 0;
    AWorldShader *pShader = AWorldShader::ms_pSingleton;
    TINT iNumMeshes = a_pInfo->m_uiNumMeshes + a_pInfo->m_uiNumMeshes2;
    TUnk80196130 *pDefault = TUnk80196130::ms_pSingleton;
    if (iMesh < iNumMeshes) {
        TINT iOffset = 0;
        do {
            TCHAR szName[0x80];
            TStringManager::String8Format(szName, 0x80, "W%dC%dM%d", 0, 0, iMesh);
            TUnkWorldMeshData *pData = static_cast<TUnkWorldMeshData *>(a_pTRB->GetSymbolAddress(szName));
            AWorldMesh *pMesh = pShader->CreateMesh(0);
            static_cast<AWorldMeshHAL *>(pMesh)->Unk7F04E78C(reinterpret_cast<TUnk7F04E78C *>(pData));
            TMaterial *pMaterial = Unk7F05DEEC(pShader, pData->m_szMaterial, TNULL);
            if (pMaterial == TNULL) {
                pMaterial = pShader->CreateMaterial(0);
                static_cast<AWorldMaterial *>(pMaterial)->Create(0);
                pMaterial->SetFlags(1, 0);
                pMaterial->m_iNumTex = 1;
                pMaterial->m_pTextures[0] = reinterpret_cast<TTexture *>(pDefault->m_iUnk8);
            }
            pMesh->m_pMaterial = pMaterial;
            iMesh++;
            *reinterpret_cast<TMesh **>(iOffset + reinterpret_cast<TUINT>(a_pLOD->ppMeshes)) = pMesh;
            iOffset += 4;
        } while (iMesh < iNumMeshes);
    }
}

// --- The scene loader: the graphics files and their textures.

TUnk7F060BF0 *TUnk7F060BF0::ms_pSingleton;
TINT TUnk7F060BF0::ms_iUnk801958BC;

template<> void T2DList<TUnk7F060FA4>::PushBack(TUnk7F060FA4 *a_pItem)
{
    T2DList<TUnk7F060FA4>::Node *pRoot = static_cast<T2DList<TUnk7F060FA4>::Node *>(&m_oRoot);
    a_pItem->InsertBefore(pRoot);
}

template<> T2DList<TUnk7F060FA4>::Iterator T2DList<TUnk7F060FA4>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

template<> T2DList<TUnk7F060FA4>::Iterator T2DList<TUnk7F060FA4>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

TUnk7F060FA4 *TUnk7F060BF0::Unk7F060BF0(TTRB *a_pTRB, const TCHAR *a_szName)
{
    TUnk7F060FA4 *pFile = new TUnk7F060FA4;
    pFile->m_oName = a_szName;
    if (pFile->Unk7F061130(a_pTRB) == TFALSE) {
        delete pFile;
        pFile = TNULL;
    }
    m_oFiles.PushBack(pFile);
    return pFile;
}

TUnk7F060FA4Texture *TUnk7F060BF0::Unk7F060C84(const TCHAR *a_szName, TUnk7F060FA4 **a_ppFile, TINT *a_piIndex)
{
    T2DList<TUnk7F060FA4>::Iterator it = m_oFiles.Begin();
    while (it != m_oFiles.End()) {
        TINT iIndex = static_cast<TUnk7F060FA4 *>(it)->Unk7F061310(a_szName);
        if (iIndex != -1) {
            TUnk7F060FA4Texture *pTexture = static_cast<TUnk7F060FA4 *>(it)->Unk7F061300(iIndex);
            if (a_ppFile != TNULL)
                *a_ppFile = it;
            if (a_piIndex != TNULL)
                *a_piIndex = iIndex;
            return pTexture;
        }
        it++;
    }
    return TNULL;
}

TUnk7F060D94::TUnk7F060D94()
{
    m_iUnk00 = 0;
    m_pTexture = TNULL;
}

TUnk7F060D94::~TUnk7F060D94()
{
}

void TUnk7F060D94::Unk7F060F64()
{
    if (m_pTexture != TNULL) {
        m_pTexture->Unk7F2B4570();
        m_pTexture = TNULL;
    }
}

TBOOL TUnk7F060D94::Unk7F060DD0(void *a_pDescription)
{
    struct TDescription {
        TINT m_iFormat;     // 0x0
        TINT m_iUnk04;
        TUINT m_uiWidth;    // 0x8
        TUINT m_uiHeight;   // 0xC
        TINT m_iUnk10;
        void *m_pData;      // 0x14
        TINT m_iUnk18;
        void *m_pUnk1C;     // 0x1C
        void *m_pUnk20;     // 0x20
    };
    TDescription *pDesc = static_cast<TDescription *>(a_pDescription);
    Unk7F060F64();
    TINT iFlags = 0;
    TUINT uiFormat = 6;
    TUINT uiType = 1;
    switch (pDesc->m_iFormat) {
    case 0x301: uiFormat = 0; break;
    case 0x302: uiFormat = 2; break;
    case 0x303: uiFormat = 1; break;
    case 0x304: uiFormat = 3; break;
    case 0x305: uiFormat = 4; break;
    case 0x306: uiFormat = 5; break;
    case 0x308: uiFormat = 0xE; break;
    case 0x309: uiFormat = 0x11; break;
    case 0x30A: uiFormat = 0x13; break;
    case 0x30B: uiFormat = 0x16; break;
    case 0x30C: uiFormat = 8; break;
    case 0x30D: uiFormat = 8; uiType = 2; break;
    case 0x30E: uiFormat = 9; break;
    case 0x30F: uiFormat = 9; uiType = 2; break;
    case 0x310: iFlags = 0x10; uiFormat = 9; uiType = 0; break;
    }
    m_pTexture = static_cast<TRenderGCInterface *>(TRenderInterface::ms_pSingleton)->m_p6B4->Unk7F2B57C0(uiFormat, uiType, pDesc->m_uiWidth, pDesc->m_uiHeight, iFlags | 4, 0, pDesc->m_pData, pDesc->m_pUnk1C);
    return TTRUE;
}

TUnk7F060FA4::TUnk7F060FA4()
    : m_oName(), m_pBlock(TNULL)
{
    m_oTextures.Init();
}

TUnk7F060FA4::~TUnk7F060FA4()
{
}

void TUnk7F060FA4::Unk7F061054()
{
    TINT i = 0;
    if (m_oTextures.m_iCount > 0) {
        TINT iOffset = 0;
        do {
            i++;
            (*reinterpret_cast<TUnk7F060FA4Texture *>(reinterpret_cast<TUINT8 *>(m_oTextures.m_pData) + iOffset)).Unk7F060F64();
            TUnk7F060FA4Texture *pTexture = reinterpret_cast<TUnk7F060FA4Texture *>(reinterpret_cast<TUINT8 *>(m_oTextures.m_pData) + iOffset);
            iOffset += 0x14;
            pTexture->m_oName = "";
        } while (i < m_oTextures.m_iCount);
    }
    TUnk7F060FA4Texture *pBlock = m_pBlock;
    m_oTextures.m_iCount = 0;
    m_oTextures.m_pData = TNULL;
    if (pBlock != TNULL)
        delete[] pBlock;
}

TBOOL TUnk7F060FA4::Unk7F061130(TTRB *a_pTRB)
{
    Unk7F061178(a_pTRB->GetSymbolAddress("TTL"));
    return TTRUE;
}

TUnk7F060FA4Texture *TUnk7F060FA4::Unk7F061300(TINT a_iIndex)
{
    return m_oTextures.m_pData + a_iIndex;
}

TINT TUnk7F060FA4::Unk7F061310(const TCHAR *a_szName)
{
    TINT i = 0;
    if (m_oTextures.Size() > 0) {
        TINT iOffset = 0;
        do {
            const TCHAR *szName = *reinterpret_cast<TString8 *>(reinterpret_cast<TUINT8 *>(m_oTextures.m_pData) + iOffset + 8);
            if (TStringManager::String8CompareNoCase(szName, a_szName, -1) == 0)
                return i;
            i++;
            iOffset += 0x14;
        } while (i < m_oTextures.Size());
    }
    return -1;
}

// --- The pool of 0x50-byte blocks and its owners.

typedef TStack<TUnk7F062634Block *, 0x80> BlockStack;
typedef TStack<TUnk7F062758 *, 5> OwnerStack;

extern TUnk7F062634Pool lbl_80125800 __asm__("lbl_80125800");

template<> void TUnk7F062634Pool::Push(TUnk7F062634Block *const &a_rItem)
{
    m_iTop++;
    if (m_iTop <= 0x3FF)
        m_aItems[m_iTop] = a_rItem;
}

template<> TUnk7F062634Block *&TUnk7F062634Pool::Pop()
{
    return m_aItems[m_iTop--];
}

template<> TBOOL TUnk7F062634Pool::IsEmpty() const
{
    return m_iTop < 0;
}

template<> TUnk7F062634Block *&TUnk7F062634Pool::Top()
{
    return m_aItems[m_iTop];
}

template<> TBOOL TUnk7F062634Pool::IsFull() const
{
    return m_iTop == 0x3FE;
}

template<> void BlockStack::Push(TUnk7F062634Block *const &a_rItem)
{
    m_iTop++;
    if (m_iTop <= 0x7F)
        m_aItems[m_iTop] = a_rItem;
}

template<> TUnk7F062634Block *&BlockStack::Pop()
{
    return m_aItems[m_iTop--];
}

template<> TBOOL BlockStack::IsEmpty() const
{
    return m_iTop < 0;
}

template<> TUnk7F062634Block *&BlockStack::Top()
{
    return m_aItems[m_iTop];
}

template<> TBOOL BlockStack::IsFull() const
{
    return m_iTop == 0x7E;
}

template<> void OwnerStack::Push(TUnk7F062758 *const &a_rItem)
{
    m_iTop++;
    if (m_iTop <= 4)
        m_aItems[m_iTop] = a_rItem;
}

template<> TUnk7F062758 *&OwnerStack::Pop()
{
    return m_aItems[m_iTop--];
}

template<> TBOOL OwnerStack::IsEmpty() const
{
    return m_iTop < 0;
}

template<> TUnk7F062758 *&OwnerStack::Top()
{
    return m_aItems[m_iTop];
}

template<> TBOOL OwnerStack::IsFull() const
{
    return m_iTop == 3;
}

void Unk7F062634()
{
    TINT i = 0x400;
    do {
        TINT *piBlock = static_cast<TINT *>(TMalloc(0x50, TNULL, TNULL, -1));
        *piBlock = 2;
        TUnk7F062634Block *pBlock = reinterpret_cast<TUnk7F062634Block *>(piBlock);
        lbl_80125800.Push(pBlock);
        i--;
    } while (i != 0);
}

void Unk7F06269C()
{
    while (!lbl_80125800.IsEmpty()) {
        TFree(lbl_80125800.Top());
        lbl_80125800.Pop();
    }
}

struct TUnk7F0626F4Entry {
    const TCHAR *m_szName; // 0x0
    TINT m_iValue;         // 0x4
};
extern TUnk7F0626F4Entry lbl_8004FAB4[] __asm__("lbl_8004FAB4");

TINT Unk7F0626F4(const TCHAR *a_szName)
{
    TUnk7F0626F4Entry *pEntry = lbl_8004FAB4;
    for (;;) {
        if (TStringManager::String8CompareNoCase(a_szName, pEntry->m_szName, -1) == 0)
            return pEntry->m_iValue;
        pEntry++;
        if (pEntry > lbl_8004FAB4 + 4)
            return 0;
    }
}

TUnk7F062758::TUnk7F062758(TINT a_iUnk00)
{
    m_iUnk00 = a_iUnk00;
    m_oFree.m_iTop = -1;
}

TUnk7F062758::~TUnk7F062758()
{
    Unk7F062898();
}

TUnk7F062634Block *TUnk7F062758::Unk7F0627AC(TINT a_iValue)
{
    TUnk7F062634Block *pBlock;
    if (lbl_80125800.IsEmpty() || m_oFree.IsFull())
        return TNULL;
    pBlock = lbl_80125800.Top();
    lbl_80125800.Pop();
    pBlock->m_iUnk00 = a_iValue;
    m_oFree.Push(pBlock);
    return pBlock;
}

BlockStack *TUnk7F062758::Unk7F06283C()
{
    BlockStack *pStack = &m_oFree;
    while (!pStack->IsEmpty()) {
        lbl_80125800.Push(pStack->Top());
        pStack->Pop();
    }
    return pStack;
}

BlockStack *TUnk7F062758::Unk7F062898()
{
    BlockStack *pStack = &m_oFree;
    while (!pStack->IsEmpty()) {
        lbl_80125800.Push(pStack->Top());
        pStack->Pop();
    }
    return pStack;
}

TUnk7F0628F4::TUnk7F0628F4()
{
    m_oInUse.m_iTop = -1;
    m_oFree.m_iTop = -1;
    TINT i = 5;
    do {
        TUnk7F062758 *pOwner = new TUnk7F062758(0);
        m_oFree.Push(pOwner);
        i--;
    } while (i != 0);
}

TUnk7F0628F4::~TUnk7F0628F4()
{
    Unk7F062B1C();
    while (!m_oInUse.IsEmpty()) {
        if (m_oInUse.Top() != TNULL)
            delete m_oInUse.Top();
        m_oInUse.Pop();
    }
}

TUnk7F062758 *TUnk7F0628F4::Unk7F0629E0(TINT a_iUnk)
{
    TUnk7F062758 *pOwner;
    if (m_oInUse.IsEmpty() || m_oFree.IsFull())
        return TNULL;
    pOwner = m_oInUse.Top();
    m_oInUse.Pop();
    pOwner->m_iUnk00 = a_iUnk;
    m_oFree.Push(pOwner);
    return pOwner;
}

void TUnk7F0628F4::Unk7F062A68(TUnk7F062758 *a_pOwner)
{
    m_oInUse.Pop();
    a_pOwner->Unk7F06283C();
    m_oFree.Push(a_pOwner);
}

OwnerStack *TUnk7F0628F4::Unk7F062AB0()
{
    OwnerStack *pStack = &m_oInUse;
    while (!pStack->IsEmpty()) {
        TUnk7F062758 *pOwner = pStack->Top();
        pStack->Pop();
        pOwner->Unk7F06283C();
        m_oFree.Push(pOwner);
    }
    return pStack;
}

OwnerStack *TUnk7F0628F4::Unk7F062B1C()
{
    OwnerStack *pStack = &m_oInUse;
    while (!pStack->IsEmpty()) {
        TUnk7F062758 *pOwner = pStack->Top();
        pStack->Pop();
        pOwner->Unk7F06283C();
        pOwner->Unk7F062898();
        m_oFree.Push(pOwner);
    }
    return pStack;
}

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
#include "game/TUnk7F0613D4.h"
#include "toshi/TVertexFactoryResourceInterface.h"
#include "toshi/TIndexFactoryResourceInterface.h"
#include "toshi/TScene.h"
#include "dolphin/gx.h"
#include "toshi/TFile.h"
#include "game/ASkinMaterial.h"
#include "toshi/TRenderGCInterface.h"
#include "toshi/TUnk7F2B45F4.h"

extern T2GlobalAllocator lbl_80197624;
extern TUnk7F053798 *lbl_80195844 __asm__("_t10TSingleton1Z12TUnk7F053798.ms_pSingleton");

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
void TreeUnk::DeleteNodes(Iterator *a_pIt, Iterator *a_pEnd)
{
    Iterator it = *a_pIt;
    while (it != *a_pEnd) {
        Node *pNode = it.GetNode();
        ++it;
        Delete(pNode);
    }
}

template<>
void ModelMap::Clear()
{
    Iterator it = Begin();
    Iterator end = End();
    this->DeleteNodes(&it, &end);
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
    delete TUnk80195870::ms_pSingleton;
    if (lbl_80195844)
        lbl_80195844->Unk7F053870(3);
    Unk7F05F45C();
    TRenderInterface *pRender = TRenderInterface::ms_pSingleton;
    pRender->FlushDyingResources();
    pRender->FlushDyingResources();
    pRender->FlushDyingResources();
    Unk7F060400();
}

TUnk7F05ABDC *TUnk7F05EF50::Unk7F05F088(const TString8 &a_rName)
{
    ModelMap::Iterator it;
    ModelMap::Iterator oFound = m_oModels.Find(a_rName);
    it = oFound;
    ModelMap::Iterator oEnd = m_oModels.End();
    if (it.m_pNode == oEnd.m_pNode)
        return TNULL;
    return it->m_Second;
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
    ModelMap::Iterator it = Unk7F05F680(&m_oModels, a_pModel->m_pUnk18);
    it->m_Second->Unk7F05B290(a_pModel);
}

void TUnk7F05EF50::Unk7F05F45C()
{
    while (m_oActive.Begin() != m_oActive.End()) {
        JobNode *pNode = static_cast<JobNode *>(m_oActive.PopBack());
        AModelLoaderJob *pJob = &pNode->m_oJob;
        while (!pJob->IsFinished())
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
    if (m_oModels.Find(oName) != m_oModels.End())
        return TTRUE;
    // Never read: the original stores its 0 (a stripped assert's?).
    ModelMap::Iterator oNew;
    TUnk7F05ABDC *pEntry = TNULL;
    pEntry = Unk7F05F5F4(a_pFile, oName);
    m_oModels.Insert(oName, pEntry);
    return TFALSE;
}

TBOOL TUnk7F05EF50::Unk7F05F858(const TString8 &a_rName, const TString8 &a_rFile)
{
    TString8 oName(a_rName, TNULL);
    oName = oName.MakeLower();
    TString8 oFile(a_rFile, TNULL);
    oFile = oFile.MakeLower();
    if (m_oModels.Find(oFile) != m_oModels.End())
        return TTRUE;
    ModelMap::Iterator oNew;
    TUnk7F05ABDC *pEntry = TNULL;
    pEntry = Unk7F05F5A4(oName, oFile);
    m_oModels.Insert(oFile, pEntry);
    return TFALSE;
}

TBOOL TUnk7F05EF50::Unk7F05F9DC()
{
    T2SList<JobNode>::Iterator it = m_oActive.Begin();
    JobNode *pUnused = TNULL;
    T2SList<JobNode>::Iterator pNode;
    while (it != m_oActive.End()) {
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
    pNode->m_oJob.InitJob(pEntry->m_pModel, pTRB, a_rName.m_pBuffer);
    TUnk80195F10::ms_pSingleton->Unk7F23F19C(&pNode->m_oJob);
    pNode->m_pEntry = pEntry;
    m_oActive.PushBack(pNode);
    return pEntry;
}

void TUnk7F05EF50::Unk7F05FC38(const TString8 &a_rName)
{
    TString8 oName(a_rName, TNULL);
    oName = oName.MakeLower();
    ModelMap::Iterator it = m_oModels.Find(oName);
    ModelMap::Iterator oEnd = m_oModels.End();
    if (it != oEnd) {
        TUnk7F05ABDC *pEntry = it->m_Second;
        if (pEntry->m_oRefs.Size() == 0) {
            // Spin until the entry's load is done (the original's do-while:
            // an empty while puts a redundant test in front of the loop).
            do {
            } while (pEntry->m_iUnk4C != 0);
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
    TUnk7F0605D0Lod *pInfo = pHeader->m_pLODs;
    for (; uiLOD < pHeader->m_uiNumLODs; uiLOD++, pInfo++) {
        TModelLOD *pLOD = &a_pModel->m_LODs[uiLOD];
        pLOD->iNumMeshes = pInfo->m_uiNumMeshes;
        pLOD->ppMeshes = static_cast<TMesh **>(TMalloc(pLOD->iNumMeshes * 4, TNULL, TNULL, -1));
        pLOD->m_BoundingSphere.m_Origin.Set(pInfo->m_oSphere.m_Origin.x, pInfo->m_oSphere.m_Origin.y,
                                            pInfo->m_oSphere.m_Origin.z);
        pLOD->m_BoundingSphere.m_fRadius = pInfo->m_oSphere.m_fRadius;
        if (pInfo->m_uiType == 2) {
            Unk7F060AB4(a_pTRB, a_pModel, uiLOD, pLOD, pInfo);
        } else if (pInfo->m_uiType == 0) {
            Unk7F06095C(a_pTRB, a_pModel, uiLOD, pLOD, pInfo);
        } else {
            if (pInfo->m_uiType != 7)
                return TFALSE;
            Unk7F060754(a_pTRB, a_pModel, uiLOD, pLOD, pInfo);
        }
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
                pMaterial->m_pTextures[0] = reinterpret_cast<TTexture *>(pDefault->m_iUnk8);
                pMaterial->m_iNumTex = 1;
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
        TUnk7F060FA4 *pFile = it;
        TINT iIndex = pFile->Unk7F061310(a_szName);
        if (iIndex != -1) {
            TUnk7F060FA4Texture *pTexture = pFile->Unk7F061300(iIndex);
            if (a_ppFile != TNULL)
                *a_ppFile = pFile;
            if (a_piIndex != TNULL)
                *a_piIndex = iIndex;
            return pTexture;
        }
        ++it;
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
        TUINT m_uiFormat;    // 0x0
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
    TUnk7F2B5658 *pFactory = static_cast<TRenderGCInterface *>(TRenderInterface::ms_pSingleton)->m_p6B4;
    switch (pDesc->m_uiFormat) {
    case 0x301: uiFormat = 0; break;
    case 0x302: uiFormat = 2; break;
    case 0x303: uiFormat = 1; break;
    case 0x304: uiFormat = 3; break;
    case 0x305: uiFormat = 4; break;
    case 0x306: uiFormat = 5; break;
    case 0x307: break;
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
    m_pTexture = pFactory->Unk7F2B57C0(uiFormat, uiType, pDesc->m_uiWidth, pDesc->m_uiHeight, iFlags | 4, 0, pDesc->m_pData, pDesc->m_pUnk1C, pDesc->m_pUnk20);
    return TTRUE;
}

TUnk7F060FA4::TUnk7F060FA4()
    : m_oName(), m_pBlock(TNULL)
{
}

TUnk7F060FA4::~TUnk7F060FA4()
{
}

void TUnk7F060FA4::Unk7F061054()
{
    TINT i = 0;
    if (i < m_oTextures.Size()) {
        TINT iOffset = 0;
        do {
            i++;
            (*reinterpret_cast<TUnk7F060FA4Texture *>(reinterpret_cast<TUINT8 *>(m_oTextures.m_pData) + iOffset)).m_oUnk00.Unk7F060F64();
            TUnk7F060FA4Texture *pTexture = reinterpret_cast<TUnk7F060FA4Texture *>(reinterpret_cast<TUINT8 *>(m_oTextures.m_pData) + iOffset);
            iOffset += 0x14;
            pTexture->m_oName = "";
        } while (i < m_oTextures.Size());
    }
    m_oTextures.m_pData = TNULL;
    m_oTextures.m_iCount = 0;
    delete[] m_pBlock;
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
    if (i < m_oTextures.Size()) {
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

TUnk7F062634Pool lbl_80125800(-1);

// The instances in the original's order.
template<> void TUnk7F062634Pool::Push(TUnk7F062634Block *const &a_rItem)
{
    m_iTop++;
    if (m_iTop <= 0x3FF)
        m_aItems[m_iTop] = a_rItem;
}

template<> TBOOL TUnk7F062634Pool::IsEmpty() const
{
    return m_iTop < 0;
}

template<> TUnk7F062634Block *&TUnk7F062634Pool::Top()
{
    return m_aItems[m_iTop];
}

template<> TUnk7F062634Block *&TUnk7F062634Pool::Pop()
{
    return m_aItems[m_iTop--];
}

template<> TBOOL BlockStack::IsFull() const
{
    return m_iTop >= 0x7F;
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

template<> void OwnerStack::Push(TUnk7F062758 *const &a_rItem)
{
    m_iTop++;
    if (m_iTop <= 4)
        m_aItems[m_iTop] = a_rItem;
}

template<> TBOOL OwnerStack::IsEmpty() const
{
    return m_iTop < 0;
}

template<> TUnk7F062758 *&OwnerStack::Top()
{
    return m_aItems[m_iTop];
}

template<> TUnk7F062758 *&OwnerStack::Pop()
{
    return m_aItems[m_iTop--];
}

template<> TBOOL OwnerStack::IsFull() const
{
    return m_iTop >= 4;
}

void Unk7F062634()
{
    for (TINT i = 0; i < 0x400; i++) {
        TINT *piBlock = static_cast<TINT *>(TMalloc(0x50, TNULL, TNULL, -1));
        *piBlock = 2;
        TUnk7F062634Block *pBlock = reinterpret_cast<TUnk7F062634Block *>(piBlock);
        lbl_80125800.Push(pBlock);
    }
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
    for (TINT i = 0; i <= 4; i++) {
        if (TStringManager::String8CompareNoCase(a_szName, lbl_8004FAB4[i].m_szName, -1) == 0)
            return lbl_8004FAB4[i].m_iValue;
    }
    return 0;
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
    if (lbl_80125800.IsEmpty() || m_oFree.IsFull())
        return TNULL;
    TUnk7F062634Block *pBlock = TNULL;
    pBlock = lbl_80125800.Top();
    lbl_80125800.Pop();
    pBlock->m_iUnk00 = a_iValue;
    m_oFree.Push(pBlock);
    return pBlock;
}

void TUnk7F062758::Unk7F06283C()
{
    while (!m_oFree.IsEmpty()) {
        lbl_80125800.Push(m_oFree.Top());
        m_oFree.Pop();
    }
}

void TUnk7F062758::Unk7F062898()
{
    while (!m_oFree.IsEmpty()) {
        lbl_80125800.Push(m_oFree.Top());
        m_oFree.Pop();
    }
}

TUnk7F0628F4::TUnk7F0628F4()
    : m_oFree(-1), m_oInUse(-1)
{
    for (TINT i = 0; i < 5; i++) {
        TUnk7F062758 *pOwner = new TUnk7F062758(0);
        m_oFree.Push(pOwner);
    }
}

TUnk7F0628F4::~TUnk7F0628F4()
{
    Unk7F062B1C();
    while (!m_oFree.IsEmpty()) {
        delete m_oFree.Top();
        m_oFree.Pop();
    }
}

TUnk7F062758 *TUnk7F0628F4::Unk7F0629E0(TINT a_iUnk)
{
    if (m_oFree.IsEmpty() || m_oInUse.IsFull())
        return TNULL;
    TUnk7F062758 *pOwner = TNULL;
    pOwner = m_oFree.Top();
    m_oFree.Pop();
    pOwner->m_iUnk00 = a_iUnk;
    m_oInUse.Push(pOwner);
    return pOwner;
}

void TUnk7F0628F4::Unk7F062A68(TUnk7F062758 *a_pOwner)
{
    m_oInUse.Pop();
    a_pOwner->Unk7F06283C();
    m_oFree.Push(a_pOwner);
}

void TUnk7F0628F4::Unk7F062AB0()
{
    while (!m_oInUse.IsEmpty()) {
        TUnk7F062758 *pOwner = m_oInUse.Top();
        m_oInUse.Pop();
        pOwner->Unk7F06283C();
        m_oFree.Push(pOwner);
    }
}

void TUnk7F0628F4::Unk7F062B1C()
{
    while (!m_oInUse.IsEmpty()) {
        TUnk7F062758 *pOwner = m_oInUse.Top();
        m_oInUse.Pop();
        pOwner->Unk7F06283C();
        pOwner->Unk7F062898();
        m_oFree.Push(pOwner);
    }
}

// --- The copy-out viewport (the loading screen's) and the renderer's resources.

// More of Nintendo's GX library; no names are known.
void Unk8003C9A0(TUINT8 *a_pRegion, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4) __asm__("fn_8003C9A0");
void Unk8003E728(TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4, TFLOAT a_f5, TFLOAT a_f6) __asm__("fn_8003E728");
void Unk8001FBC0(void *a_pMatrix, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4, TFLOAT a_f5, TFLOAT a_f6) __asm__("fn_8001FBC0");
void Unk8003E340(void *a_pMatrix, TINT a_iType) __asm__("fn_8003E340");
void Unk8001FA40(void *a_pMatrix) __asm__("fn_8001FA40");
void Unk8003E508(void *a_pMatrix, TINT a_iUnk) __asm__("fn_8003E508");
void Unk8003D93C(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_8003D93C");
void Unk8003A6FC() __asm__("fn_8003A6FC");
void Unk8003A720() __asm__("fn_8003A720");
void Unk8003AF68(TUINT16 a_uiLeft, TUINT16 a_uiTop, TUINT16 a_uiWidth, TUINT16 a_uiHeight) __asm__("fn_8003AF68");
void Unk8003B018(TUINT16 a_i0, TUINT16 a_i1, TINT a_i2, TINT a_i3) __asm__("fn_8003B018");
void Unk8003B8C4(TINT a_i0, TINT a_i1) __asm__("fn_8003B8C4");
void Unk8003C1F4(void *a_p0, TINT a_i1, TUINT16 a_i2, TUINT16 a_i3, TINT a_i4, TINT a_i5, TINT a_i6, TINT a_i7) __asm__("fn_8003C1F4");
void Unk8003C488(void *a_p0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3) __asm__("fn_8003C488");
void Unk8003C788(void *a_p0, TINT a_i1) __asm__("fn_8003C788");
void Unk8003DFD0(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3);
extern "C" void GXInitTexCacheRegion(TUINT8 *a_pRegion, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5);

extern TUINT8 lbl_80125780[] __asm__("lbl_80125780");
extern TUINT8 lbl_801257E0[] __asm__("lbl_801257E0");
extern TUINT8 lbl_801257F0[] __asm__("lbl_801257F0");

TUnk7F0613D4::TUnk7F0613D4()
    : TViewport(TTRUE)
{
    TINT iOffset = 0;
    TINT iSize = 0x80000;
    TUINT8 *pRegion = lbl_80125780;
    do {
        GXInitTexCacheRegion(pRegion, 0, iOffset, 0, iSize, 0);
        pRegion += 0x10;
        iSize += 0x8000;
        iOffset += 0x8000;
    } while (pRegion <= lbl_80125780 + 0x50);
    m_iWidth = 0x280;
    m_iHeight = 0x1C0;
    Unk8003C9A0(lbl_801257E0, 0x4B800, 0x1A400, 0xCB800, 0x1A400);
    Unk8003C9A0(lbl_801257F0, 0x65C00, 0x1A400, 0xE5C00, 0x1A400);
    TINT iWidth = m_iWidth;
    TINT iHeight = m_iHeight;
    TINT iHalfWidth = static_cast<TINT>(static_cast<TFLOAT>(iWidth) * 0.5f);
    m_aiWidth[1] = iHalfWidth;
    m_aiWidth[0] = iHalfWidth;
    m_aiX[0] = 0;
    m_aiX[1] = 0;
    m_aiY[0] = 0;
    m_aiWidth[4] = iWidth;
    m_aiHeight[0] = iHeight;
    m_aiX[1] = 0;
    TINT iHalfHeight = static_cast<TINT>(static_cast<TFLOAT>(iHeight) * 0.5f);
    m_aiY[1] = 0;
    m_aiHeight[1] = iHalfHeight;
    TINT iQuarterWidth = static_cast<TINT>(static_cast<TFLOAT>(iHalfWidth) * 0.5f);
    m_aiWidth[2] = iQuarterWidth;
    TINT iQuarterHeight = static_cast<TINT>(static_cast<TFLOAT>(iHalfHeight) * 0.5f);
    m_aiHeight[2] = iQuarterHeight;
    m_aiHeight[3] = iQuarterHeight;
    m_aiHeight[4] = iQuarterHeight;
    TINT iEighthWidth = static_cast<TINT>(static_cast<TFLOAT>(iQuarterWidth) * 0.5f);
    m_aiX[2] = iHalfWidth + iEighthWidth;
    m_aiY[3] = iEighthWidth;
    TINT iEighthHeight = static_cast<TINT>(static_cast<TFLOAT>(iQuarterHeight) * 0.5f);
    m_aiX[3] = iEighthHeight;
    m_aiY[4] = static_cast<TINT>(static_cast<TFLOAT>(iEighthWidth) * 0.5f);
    m_aiHeight[4] = static_cast<TINT>(static_cast<TFLOAT>(iEighthHeight) * 0.5f);
}

void TUnk7F0613D4::BeginSKU()
{
}

void TUnk7F0613D4::ChangeSKU(ChangeEvent *a_pEvent)
{
}

void TUnk7F0613D4::Unk05()
{
}

void TUnk7F0613D4::Unk06()
{
}

// The settings of the screen copy (the loading screen turns it on): the four
// optional blur passes and their offsets.
extern TINT lbl_801958C0 __asm__("lbl_801958C0");
extern TINT lbl_801958C4 __asm__("lbl_801958C4");
extern TINT lbl_801958C8 __asm__("lbl_801958C8");
extern TFLOAT lbl_801958CC __asm__("lbl_801958CC");
extern TINT lbl_801958D0 __asm__("lbl_801958D0");
extern TFLOAT lbl_801958D4 __asm__("lbl_801958D4");
extern TINT lbl_801958D8 __asm__("lbl_801958D8");
extern TFLOAT lbl_801958DC __asm__("lbl_801958DC");
extern TINT lbl_801958E0 __asm__("lbl_801958E0");
extern TFLOAT lbl_801958E4 __asm__("lbl_801958E4");
// The texture region callback EndSKU replaces while it draws.
extern void *lbl_80197354 __asm__("lbl_80197354");
// The two texture objects of the screen's halves and their cache regions.
extern TUINT8 lbl_80125740[2][0x20] __asm__("lbl_80125740");
extern TUINT8 lbl_80125760[] __asm__("lbl_80125760");
void *Unk8003CBD0(void *a_pCallback) __asm__("fn_8003CBD0");
void Unk8003E050(TINT a_iUnk) __asm__("fn_8003E050");
void Unk8003CBF8(void *a_pTexture, void *a_pRegion) __asm__("fn_8003CBF8");
void Unk8003C60C(void *a_pTexture, void *a_pRegion, TINT a_iUnk) __asm__("fn_8003C60C");

// Slot 3: copies the screen out in two halves, blurs it in up to four
// smaller passes and draws it back.
void TUnk7F0613D4::EndSKU()
{
    if (lbl_801958C0 != 0) {
        m_iUnk530 = ((TINT)TOrderTable::Unk7F2B30A4(0x3C020) + 0x1F) & ~0x1F;
        lbl_80197354 = Unk8003CBD0((void *)Unk7F06139C);
        Unk8003A720();
        Unk8003E050(1);
        for (TINT i = 0; i < 2; i++) {
            Unk8003AF68((TUINT16)i * 0xF0, 0, 0xF0, (TINT)(m_iHeight * 0.5f));
            Unk8003B018(0xF0, (TINT)(m_iHeight * 0.5f), 6, 0);
            Unk8003B8C4(m_iUnk530, 0);
            Unk8003A6FC();
            Unk8003C1F4(lbl_80125740[i], m_iUnk530, 0xF0, (TINT)(m_iHeight * 0.5f), 6, 0, 0, 0);
            Unk8003C488(lbl_80125740[i], 1, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
            Unk8003CBF8(lbl_80125740[i], lbl_801257E0 + i * 0x10);
        }
        Unk7F061CC8();
        Unk7F0620B0(0, 0, 1);
        Unk8003DFD0(1, 4, 0, 0xF);
        if (lbl_801958C4 != 0) {
            Unk7F061F18(1, 0xFF, 0.0f, 0.0f);
            Unk8003CBD0(lbl_80197354);
            Unk8003A67C();
            TOrderTable::Unk7F2B30F8();
            return;
        }
        for (TINT j = 0; j < 4; j++)
            Unk7F061F18(j + 1, 0xFF, 0.0f, 0.0f);
        Unk8003DFD0(1, 4, 1, 0xF);
        if (lbl_801958C8 != 0) {
            Unk7F0620B0(4, 1, 0);
            Unk7F061F18(4, 0x7F, lbl_801958CC, 0.0f);
            Unk7F061F18(4, 0x55, -lbl_801958CC, -lbl_801958CC);
            Unk7F061F18(5, 0x3F, -lbl_801958CC, lbl_801958CC);
        }
        if (lbl_801958D0 != 0) {
            Unk7F0620B0(4, 0, 0);
            Unk7F061F18(3, 0x7F, lbl_801958D4, 0.0f);
            Unk7F061F18(3, 0x55, -lbl_801958D4, -lbl_801958D4);
            Unk7F061F18(3, 0x3F, -lbl_801958D4, lbl_801958D4);
        }
        if (lbl_801958D8 != 0) {
            Unk7F0620B0(3, 0, 0);
            Unk7F061F18(2, 0x7F, lbl_801958DC, 0.0f);
            Unk7F061F18(2, 0x55, -lbl_801958DC, -lbl_801958DC);
            Unk7F061F18(2, 0x3F, -lbl_801958DC, lbl_801958DC);
        }
        if (lbl_801958E0 != 0) {
            Unk7F0620B0(2, 0, 0);
            Unk7F061F18(1, 0x7F, lbl_801958E4, 0.0f);
            Unk7F061F18(1, 0x55, -lbl_801958E4, -lbl_801958E4);
            Unk7F061F18(1, 0x3F, -lbl_801958E4, lbl_801958E4);
        }
        Unk7F0620B0(1, 1, 0);
        Unk8003DFD0(1, 1, 0, 0xF);
        Unk8003C60C(lbl_80125740, lbl_801257E0, 0);
        Unk7F061F68(0, 0, 0xF0, (TINT)(m_iHeight * 0.5f), 0xFF, 0.0f, 0.0f);
        Unk8003C60C(lbl_80125760, lbl_801257F0, 0);
        Unk7F061F68(0xF0, 0, 0xF0, (TINT)(m_iHeight * 0.5f), 0xFF, 0.0f, 0.0f);
        Unk8003C788(m_aObjects[1], 0);
        Unk8003DFD0(1, 1, 1, 0xF);
        Unk7F061F68(0, 0, 0x280, m_iHeight, 0xFF, 0.0f, 0.0f);
        Unk8003CBD0(lbl_80197354);
        TOrderTable::Unk7F2B30F8();
    }
}

void TUnk7F0613D4::Unk7F061CC8()
{
    Unk8003AD0C(0);
    Unk8003DA04(7, 0x80, 1, 0, 0);
    Unk8003D93C(0, 0, 0);
    Unk8003D93C(1, 0, 0);
    TINT iHeight = m_iHeight;
    Unk8003BEBC(0, 0, 0, 1, 1, 0, 2);
    Unk8003BEBC(2, 0, 1, 1, 0, 0, 2);
    TFLOAT fWidth = 640.0f;
    TFLOAT fHeight = static_cast<TFLOAT>(iHeight);
    Unk8003E728(1.0f, 1.0f, fWidth, fHeight, 0.0f, 1.0f);
    TUINT8 aProjection[0x30];
    TUINT8 aIdentity[0x30];
    Unk8001FBC0(aProjection, 0.0f, fHeight, 0.0f, fWidth, 0.0f, -16777215.0f);
    Unk8003E340(aProjection, 1);
    Unk8001FA40(aIdentity);
    Unk8003E508(aIdentity, 0);
    Unk8003E4B8(reinterpret_cast<TUnk30 *>(aIdentity), 0);
    Unk80039764(1, 9, 1, 3, 0);
    Unk80039764(1, 0xD, 1, 4, 0);
    Unk80039764(1, 0xB, 1, 5, 0);
    Unk8003A21C(1);
    Unk80039F9C(0, 1, 4, 0x3C, 0, 0x7D);
    Unk8003BE80(1);
    Unk8003DC70(1);
    Unk8003D640(0, 0);
    Unk8003DAD4(0, 0, 0, 4);
    Unk8003DFD0(1, 4, 5, 0xF);
    Unk8003972C();
    Unk80038EA4(9, 1);
    Unk80038EA4(0xB, 1);
    Unk80038EA4(0xD, 1);
}

void TUnk7F0613D4::Unk7F061F18(TINT a_iIndex, TUINT8 a_ucAlpha, TFLOAT a_fU, TFLOAT a_fV)
{
    Unk7F061F68(m_aiX[a_iIndex], m_aiY[a_iIndex], m_aiWidth[a_iIndex], m_aiHeight[a_iIndex], a_ucAlpha, a_fU, a_fV);
}

void TUnk7F0613D4::Unk7F061F68(TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight, TINT a_iAlpha, TFLOAT a_fU, TFLOAT a_fV)
{
    TINT16 iLeft = a_iX - 1;
    TINT16 iRight = (a_iX + a_iWidth) - 1;
    TINT16 iTop = a_iY - 1;
    TINT16 iBottom = (a_iY + a_iHeight) - 1;
    TUINT8 uiAlpha = a_iAlpha;
    TFLOAT fU2 = a_fU + 1.0f;
    TFLOAT fV2 = a_fV + 1.0f;

    Unk8003A6FC();
    Unk8003A720();
    Unk8003AAEC(0x80, 1, 4);
    GXFIFO *pFIFO = reinterpret_cast<GXFIFO *>(0xCC000000);
#define GX_VERTEX(X, Y, U, V) \
    *reinterpret_cast<volatile TINT16 *>(&pFIFO->m_oData) = X; \
    *reinterpret_cast<volatile TINT16 *>(&pFIFO->m_oData) = Y; \
    *reinterpret_cast<volatile TINT16 *>(&pFIFO->m_oData) = 0; \
    *reinterpret_cast<volatile signed char *>(&pFIFO->m_oData) = -1; \
    *reinterpret_cast<volatile signed char *>(&pFIFO->m_oData) = -1; \
    *reinterpret_cast<volatile signed char *>(&pFIFO->m_oData) = -1; \
    *reinterpret_cast<volatile TUINT8 *>(&pFIFO->m_oData) = uiAlpha; \
    pFIFO->m_oData.m_fValue = U; \
    pFIFO->m_oData.m_fValue = V;
    GX_VERTEX(iLeft, iTop, a_fU, a_fV)
    GX_VERTEX(iRight, iTop, fU2, a_fV)
    GX_VERTEX(iRight, iBottom, fU2, fV2)
    GX_VERTEX(iLeft, iBottom, a_fU, fV2)
#undef GX_VERTEX
}

void TUnk7F0613D4::Unk7F0620B0(TINT a_iIndex, TINT a_iObject, TINT a_iMode)
{
    TINT iFormat = 5;
    TINT iWidth;
    TINT iHeight;
    TINT iFlag;
    if (a_iIndex != 0)
        iFormat = 4;
    if (a_iMode == 1) {
        iFlag = 1;
        iWidth = static_cast<TINT>(static_cast<TFLOAT>(m_aiWidth[a_iIndex]) * 0.5f);
        iHeight = static_cast<TINT>(static_cast<TFLOAT>(m_aiHeight[a_iIndex]) * 0.5f);
    } else {
        iWidth = m_aiWidth[a_iIndex];
        iHeight = m_aiHeight[a_iIndex];
        iFlag = 0;
    }
    Unk8003AF68(m_aiX[a_iIndex], m_aiY[a_iIndex], m_aiWidth[a_iIndex], m_aiHeight[a_iIndex]);
    Unk8003B018(iWidth, iHeight, iFormat, iFlag);
    Unk8003B8C4(m_iUnk530, 0);
    Unk8003A6FC();
    TUINT8 *pObject = &m_aObjects[a_iObject][0];
    Unk8003C1F4(pObject, m_iUnk530, iWidth, iHeight, iFormat, 0, 0, 0);
    Unk8003C488(pObject, 1, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    Unk8003C788(pObject, 0);
}

TBOOL TUnk7F062284::Unk7F062284()
{
    TRenderGCInterface *pRender = new TRenderGCInterface;
    pRender->m_bCreateSystemResources = TFALSE;
    pRender->Create();
    pRender->CreateDisplay();
    Unk7F062310();
    return TTRUE;
}

TBOOL TUnk7F062284::Unk7F062310()
{
    TRenderInterface *pRender = TRenderInterface::ms_pSingleton;
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "VFactories", TNULL), 0);
    TVertexFactoryFormat oFormat;
    const TClass *pVertexClass = TClass::Find("TVertexFactoryResource", TNULL);
    TResource *pVertexFactory = pRender->CreateResource(pVertexClass, "VFSYSVNDUV1", pRender->GetSystemResource(0));
    pRender->SetResourceExplicit(pVertexFactory, 1);
    oFormat.m_uiNumStreams = 3;
    oFormat.m_aStreamFormats[0].m_uiVertexSize = 0xC;
    oFormat.m_aStreamFormats[0].m_Unk = 0;
    oFormat.m_aStreamFormats[1].m_uiVertexSize = 4;
    oFormat.m_aStreamFormats[1].m_Unk = 0;
    oFormat.m_aStreamFormats[2].m_uiVertexSize = 8;
    oFormat.m_aStreamFormats[2].m_Unk = 0;
    static_cast<TVertexFactoryResourceInterface *>(pVertexFactory)->Create(&oFormat, 10000, 0);
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "Shaders", TNULL), 0xB);
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "IFactories", TNULL), 9);
    const TClass *pIndexClass = TClass::Find("TIndexFactoryResource", TNULL);
    pRender->SetResourceExplicit(pRender->CreateResource(pIndexClass, "IFSYS", pRender->GetSystemResource(9)), 0xA);
    TIndexFactoryFormat oIndexFormat;
    oIndexFormat.m_uiIndexSize = 6;
    static_cast<TIndexFactoryResourceInterface *>(pRender->GetSystemResource(0xA))->Create(&oIndexFormat, 10000, 0);
    TResource *pStorage = pRender->CreateResource(&TNullResource::ms_oClass, "Storage", TNULL);
    pRender->SetResourceExplicit(pStorage, 0x15);
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "Meshes", pStorage), 0x16);
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "Textures", pStorage), 0x17);
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "Sounds", pStorage), 0x18);
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "GFXFiles", pStorage), 0x19);
    TResource *pScene = pRender->CreateResource(&TScene::ms_oClass, "Scene", TNULL);
    pRender->SetResourceExplicit(pScene, 0x1A);
    pScene->Create();
    return TTRUE;
}

// --- The model loader's file reader and its default material.

TBOOL AModelLoader::Unk7F060420(TFile *a_pFile, TModel *a_pModel, void *a_pUser)
{
    TUINT uiLOD = 0;
    TUINT uiPosition = a_pFile->Tell();
    a_pFile->Read(&lbl_8017FE10, 0x10);
    a_pFile->Read(lbl_8010DBA0, lbl_8017FE10.m_uiSize);
    struct TUnkHeader {
        TUINT32 m_uiNumLODs;
        TFLOAT m_fUnk04;
    } oHeader;
    a_pFile->Read(&oHeader, 8);
    a_pModel->m_iNumLODs = oHeader.m_uiNumLODs;
    a_pModel->m_fUnk0C = oHeader.m_fUnk04;
    if (oHeader.m_uiNumLODs > uiLOD) {
        TModelLOD *pLOD = &a_pModel->m_LODs[0];
        TUnk7F0605D0Lod oInfo;
        while (uiLOD < oHeader.m_uiNumLODs) {
            a_pFile->Read(&oInfo, 0x20);
            TINT iNumMeshes = oInfo.m_uiNumMeshes + oInfo.m_uiNumMeshes2;
            pLOD->iNumMeshes = iNumMeshes;
            pLOD->ppMeshes = static_cast<TMesh **>(TMalloc(iNumMeshes * 4, TNULL, TNULL, -1));
            pLOD->m_BoundingSphere.m_Origin.x = oInfo.m_oSphere.m_Origin.x;
            pLOD->m_BoundingSphere.m_Origin.y = oInfo.m_oSphere.m_Origin.y;
            pLOD->m_BoundingSphere.m_Origin.z = oInfo.m_oSphere.m_Origin.z;
            pLOD->m_BoundingSphere.m_fRadius = oInfo.m_oSphere.m_fRadius;
            if (oInfo.m_uiType != 0) {
                a_pFile->Seek(uiPosition, TSEEK_SET);
                return TFALSE;
            }
            uiLOD++;
            Unk7F060958(a_pFile, a_pModel, pLOD, &oInfo, a_pUser);
            pLOD++;
        }
    }
    return TTRUE;
}

void AModelLoader::Unk7F060958(TFile *a_pFile, TModel *a_pModel, TModelLOD *a_pLOD, TUnk7F0605D0Lod *a_pInfo, void *a_pUser)
{
}

void AModelLoader::Unk7F0603E0()
{
    Unk7F0608AC();
}

extern ASkinMaterial *lbl_801958B4 __asm__("lbl_801958B4");
extern TUnk7F2B45F4 *lbl_801958A8 __asm__("lbl_801958A8");
extern TUnk7F2B45F4 *lbl_801958AC __asm__("lbl_801958AC");

void AModelLoader::Unk7F0608AC()
{
    lbl_801958B4 = ASkinShader::ms_pSingleton->CreateMaterial(0);
    lbl_801958B4->Create(9);
}

void TUnk7F05EF50::Unk7F060400()
{
    AModelLoader::Unk7F060908();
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

// The "TTL" symbol of a graphics file: how many textures, then their 0x34-byte
// descriptions (the name is at 4).
struct TUnk7F061178Description {
    TINT m_iFormat;          // 0x0
    const TCHAR *m_szName;   // 0x4
    TUINT8 m_aUnk08[0x2C];
};

struct TUnk7F061178Textures {
    TINT m_iNum;                       // 0x0
    TUnk7F061178Description *m_pItems; // 0x4
};

TBOOL TUnk7F060FA4::Unk7F061178(void *a_pTextures)
{
    TUnk7F061178Textures *pTextures = static_cast<TUnk7F061178Textures *>(a_pTextures);
    TINT iCount = 0;
    Unk7F061054();
    TUnk7F060FA4Textures *pArray;
    if (TUnk7F060BF0::ms_iUnk801958BC == 1) {
        TINT i = 0;
        TUnk7F060BF0 *pLoader = TUnk7F060BF0::ms_pSingleton;
        pArray = &m_oTextures;
        if (pTextures->m_iNum > i) {
            TINT iOffset = 0;
            do {
                if (pLoader->Unk7F060C84(pTextures->m_pItems[iOffset / 0x34].m_szName, TNULL, TNULL) == TNULL)
                    iCount++;
                i++;
                iOffset += 0x34;
            } while (i < pTextures->m_iNum);
        }
    } else {
        iCount = pTextures->m_iNum;
        pArray = &m_oTextures;
    }
    TUnk7F060FA4Texture *pBlock = new TUnk7F060FA4Texture[iCount];
    m_pBlock = pBlock;
    TINT j = 0;
    m_oTextures.m_pData = pBlock;
    pArray->m_iCount = iCount;
    if (j < pTextures->m_iNum) {
        TINT iOffset = 0;
        TINT iElement = -0x14;
        do {
            TUnk7F061178Description *pDesc = &pTextures->m_pItems[iOffset / 0x34];
            if (TUnk7F060BF0::ms_iUnk801958BC == 0 || TUnk7F060BF0::ms_pSingleton->Unk7F060C84(pDesc->m_szName, TNULL, TNULL) == TNULL) {
                iElement += 0x14;
                TUnk7F060FA4Texture *pTexture = reinterpret_cast<TUnk7F060FA4Texture *>(reinterpret_cast<TUINT8 *>(m_oTextures.m_pData) + iElement);
                pTexture->m_oName = pDesc->m_szName;
                pTexture->m_oUnk00.Unk7F060DD0(pDesc);
            }
            j++;
            iOffset += 0x34;
        } while (j < pTextures->m_iNum);
    }
    return TTRUE;
}

void Unk8003CA5C(TUINT8 *a_pRegion) __asm__("fn_8003CA5C");

TUINT8 *TUnk7F0613D4::Unk7F06139C()
{
    TUINT8 *pRegion = lbl_80125780;
    Unk8003CA5C(pRegion);
    return pRegion;
}

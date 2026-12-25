// Unit 0x7F045BDC-0x7F046C78: ATerrainInterface and ATerrainSection
// (include/game/ATerrainInterface.h). ATerrainInterface is the terrain
// manager singleton; ATerrainSection is the 0x2960-byte model node it keeps.
#include <new>
#define ATERRAININTERFACE_CPP
#include "game/TResetMonitor.h"
#include "toshi/TTextureFactory.h"
#include "game/ATerrainInterface.h"
#include "game/ASkinShader.h"
#include "game/TLoadingCallback.h"
#include "game/ACollisionManager2.h"
#include "toshi/T2DList.h"
#include "toshi/TLoopIndex.h"
#include "toshi/TSkeleton.h"
#include "toshi/TModel.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TStringManager.h"

static TBOOL Unk7F29C820() __asm__("fn_7F29C820");
extern const TFLOAT g_fHalfPi;
void CreateStaticCache();
void DestroyStaticCache() __asm__("DestroyStaticCache__Fv");
static void RenderModelCallback() __asm__("RenderModelCallback__FP14TModelInstanceP15ASkinRenderData");

extern TMemory::MemBlock *g_apPoolBlocks[3] __asm__("g_apPoolBlocks");



TDEFINE_CLASS(ATerrainInterface, TResource, 0x10000, 4);
inline ATerrainSection::ATerrainSection(TINT a_iMode)
    : m_oUnkC(), m_oList28E4(), m_oFilter2900(static_cast<TObject *>(this), a_iMode)
{
}
inline ATerrainSection::ATerrainSection(AModelInstanceView *a_pEntity, TINT a_iMode)
    : m_pModel(a_pEntity), m_oUnkC(), m_uiFlags28DF(1), m_pCollisionSet28E0(TNULL), m_oList28E4(), m_oFilter2900(static_cast<TObject *>(this), a_iMode), m_pNode2950(TNULL)
{
    m_sName28D0[0] = '\0';
}

TDEFINE_CLASS(ATerrainSection, TObject, 0x10000, 16);

// The pre-render callback of the terrain models: it updates the skeleton,
// makes it the current render context's skeleton and destroys the meshes of
// the instance's current LOD.
void PreRenderCallback(TModelInstance *a_pInstance)
{
    TModel *pModel = a_pInstance->m_pModel;
    TSkeletonInstance *pSkeleton = a_pInstance->m_pSkeletonInstance;
    pSkeleton->UpdateState();
    TRenderInterface::GetSingleton()->GetCurrentContext()->m_pCurrentSkeletonInstance = pSkeleton;
    TModelLOD *pLOD = &pModel->m_LODs[a_pInstance->m_iCurrentLOD];
    static TVector4 s_oDefaultSkinColour(1.0f, 1.0f, 1.0f, 1.0f);
    ASkinShader::GetSingleton()->m_vUnk20 = s_oDefaultSkinColour;
    for (TINT i = 0; i < pLOD->iNumMeshes; i++)
        pLOD->GetMeshResource(i)->DestroyResource();
}

// Stand-ins for inline members the original linker removed: their strings
// follow PreRenderCallback's constant.
const TCHAR *ATerrainInterface::UnkStripped1() { return "Database"; }
const TCHAR *ATerrainInterface::UnkStripped2() { return "POOL_ATerrainInterface"; }

ATerrainInterface::ATerrainInterface()
    : m_bUnk30(Unk7F29C820())
{
    m_iUnk54 = 0;
    m_bSectionsChanged = 0;
    CreateStaticCache();
}

ATerrainInterface::~ATerrainInterface()
{
    ::DestroyStaticCache();
}

ATerrainSection *ATerrainInterface::AddModel(const TCHAR *a_szName)
{
    ATerrainModelNode *pNode = (ATerrainModelNode *)TMalloc(8, g_apPoolBlocks[0], 0, -1);
    pNode->m_pNext = pNode;
    pNode->InsertAfter(&m_llModels50.m_oRoot);
    AModelManagerView *pManager = AModelManagerView::ms_pSingleton;
    {
        TString8 sName(a_szName, 0);
        pNode->m_pModel = pManager->CreateInstance(sName);
    }
    pNode->m_pModel->m_uiFlags14 |= 4;
    AModelInstanceView *pEntity = pNode->m_pModel->m_pEntity;
    TModelInstanceView *pB = pEntity->m_pModelInstance;
    if (pB->m_pModel->m_iNumLODs > 0 && pB->m_pModel->m_iNumMeshes > 0) {
        pB->m_pCustomRenderCbUserData = TNULL;
        pB->m_fnCustomRenderCb = RenderModelCallback;
    } else {
        TModelInstanceView *pOther = pEntity->m_pModelInstance;
        pOther->m_fnCustomRenderCb = TNULL;
        pOther->m_pCustomRenderCbUserData = TNULL;
        pEntity->m_pModelInstance->m_fnPreRenderCb = TNULL;
    }
    ATerrainSection *pSection = CreateSection(pEntity, 0);
    pSection->m_pNode2950 = pNode;
    return pSection;
}

void ATerrainInterface::RemoveSection(T2GenericSList::Node *a_pNode)
{
    T2SList<ATerrainSection>::Iterator it(m_llSections3C.Begin());
    T2SList<ATerrainSection>::Iterator end(m_llSections3C.End());
    while (it != end) {
        T2GenericSList::Node *pNode = it;
        if (pNode == a_pNode) {
            ATerrainSection *pFound = it;
            m_llSections3C.Erase(it);
            if (pFound != TNULL)
                delete pFound;
            return;
        }
        it++;
    }
}

void ATerrainInterface::LoadSections(AModelNameList *a_pArg)
{
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    m_fUnk48 = 10000.0f;
    m_iUnk40 = 10000;
    m_fUnk4C = 10000.0f;
    m_iUnk44 = 10000;
    TString8 sName;
    TINT iCount;
    TBOOL bFromArray = TFALSE;
    if (a_pArg->m_pNameVector08 != TNULL && a_pArg->m_pNameVector08->Size() > 0) {
        iCount = a_pArg->m_pNameVector08->Size();
    } else {
        iCount = a_pArg->m_iNumNames04;
        bFromArray = TTRUE;
    }
    for (TLoopIndex it(0); it.Index() < iCount; it++) {
        const TCHAR *szName;
        if (bFromArray)
            szName = a_pArg->m_apszNames00[it.Index()];
        else
            szName = a_pArg->m_pNameVector08->At(it.Index()).m_pBuffer;
        sName.Format("Terrain_%d", it.Index());
        ATerrainModelNode *pNode = (ATerrainModelNode *)TMalloc(8, g_apPoolBlocks[0], 0, -1);
        pNode->m_pNext = pNode;
        pNode->InsertAfter(&m_llModels50.m_oRoot);
        {
            TString8 sModelName(szName, 0);
            pNode->m_pModel = AModelManagerView::ms_pSingleton->CreateInstance(TString8(sModelName.m_pBuffer, 0));
            pNode->m_pModel->m_uiFlags14 |= 4;
        }
        AModelInstanceView *pEntity = pNode->m_pModel->m_pEntity;
        TModelInstanceView *pSkeleton = pEntity->m_pModelInstance;
        if (pSkeleton->m_pModel->m_iNumLODs > 0 && pSkeleton->m_pModel->m_iNumMeshes > 0) {
            pSkeleton->m_fnCustomRenderCb = RenderModelCallback;
            pSkeleton->m_pCustomRenderCbUserData = TNULL;
        } else {
            TModelInstanceView *pSkeleton2 = pEntity->m_pModelInstance;
            pSkeleton2->m_fnCustomRenderCb = TNULL;
            pSkeleton2->m_pCustomRenderCbUserData = TNULL;
            pEntity->m_pModelInstance->m_fnPreRenderCb = TNULL;
        }
        ATerrainSection *pSection = CreateSection(pEntity, sName);
        pSection->m_pNode2950 = pNode;
        TLoadingCallback::ms_pInstance->RunCallback();
        TResetMonitor::ms_pSingleton->CheckReset(1);
        if ((*pEntity->m_ppModel)->m_iNumCollisionMeshes > 0) {
            pSection->m_pCollisionSet28E0 = new ACollisionModelSet();
            pSection->m_pCollisionSet28E0->Create(*pEntity->m_ppModel);
            pSection->m_pCollisionSet28E0->Size();
            pSection->m_oList28E4.Create(pSection->m_pCollisionSet28E0, pEntity);
            ACollisionObject *pFilter = &pSection->m_oFilter2900;
            pFilter->m_pList = &pSection->m_oList28E4;
            ACollisionManager2::ms_pSingleton->AddObject(pFilter);
        }
    }

    // Moves the interface to the end of the renderer's top-level resources.
    if (Tree() != TNULL)
        Tree()->Remove(this);
    TResourceTree *pTree = pRenderer->GetResources();
    pTree->Insert(pTree->GetRoot(), this);
}

void ATerrainInterface::DestroyResource()
{
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    if (pRenderer->BeginScene() == 1)
        pRenderer->EndScene();
    T2SList<ATerrainSection>::Iterator it(m_llSections3C.Begin());
    T2SList<ATerrainSection>::Iterator end(m_llSections3C.End());
    while (!m_llSections3C.IsEmpty()) {
        ATerrainSection *pSection = static_cast<ATerrainSection *>(m_llSections3C.PopFront());
        ACollisionObject *pFilter = &pSection->m_oFilter2900;
        if (pFilter->m_oNode.IsLinked()) {
            pFilter->m_pList = TNULL;
            pFilter->m_oNode.Remove();
        }
        delete pSection->m_pCollisionSet28E0;
        pSection->m_pCollisionSet28E0 = TNULL;
        delete pSection;
    }
    while (!m_llModels50.IsEmpty()) {
        ATerrainModelNode *pNode = static_cast<ATerrainModelNode *>(m_llModels50.PopFront());
        AModelManagerView::ms_pSingleton->DestroyInstance(pNode->m_pModel);
        TFree(pNode);
    }
    pRenderer->FlushDyingResources();
    TResource::DestroyResource();
}

void ATerrainInterface::RemoveModel(T2GenericSList::Node *a_pNode)
{
    T2SList<ATerrainModelNode>::Iterator it(m_llModels50.Begin());
    T2SList<ATerrainModelNode>::Iterator end(m_llModels50.End());
    while (it != end) {
        T2GenericSList::Node *pNode = it;
        if (pNode == a_pNode) {
            ATerrainModelNode *pFound = it;
            m_llModels50.Erase(it);
            AModelManagerView::ms_pSingleton->DestroyInstance(pFound->m_pModel);
            TFree(pFound);
            return;
        }
        it++;
    }
}

ATerrainSection *ATerrainInterface::CreateSection(AModelInstanceView *a_pEntity, const TCHAR *a_szName2)
{
    ATerrainSection *pSection = new (g_apPoolBlocks[0]) ATerrainSection(a_pEntity, 0x40);
    TTransformObject *pTransform = &a_pEntity->m_oTransform;
    TVector3 vEuler(g_fHalfPi, 0.0f, 0.0f);
    pTransform->SetEuler(vEuler);
    pTransform->SetTranslate(TVector3::VEC_ZERO);
    TModelInstanceView *pSkeleton = a_pEntity->m_pModelInstance;
    if (pSkeleton->m_pModel->m_iNumLODs > 0 && pSkeleton->m_pModel->m_iNumMeshes > 0) {
        a_pEntity->GetFadeDistances().y = 1.0f;
        a_pEntity->m_iFlags70 |= 5;
        pSkeleton->m_fnPreRenderCb = PreRenderCallback;
    } else {
        TModelInstanceView *pSkeleton2 = a_pEntity->m_pModelInstance;
        pSkeleton2->m_fnCustomRenderCb = TNULL;
        pSkeleton2->m_pCustomRenderCbUserData = TNULL;
        a_pEntity->m_pModelInstance->m_fnPreRenderCb = TNULL;
    }
    pSection->m_uiFlags28DF |= 1;
    ATerrainInterface::GetSingleton()->m_bSectionsChanged = 1;
    if (a_szName2 != TNULL)
        TStringManager::String8Copy(pSection->m_sName28D0, a_szName2, 14);
    m_llSections3C.PushBack(pSection);
    return pSection;
}

void ATerrainInterface::UpdateSections()
{
    TRenderInterface::GetSingleton()->GetCurrentContext();
    if (m_bSectionsChanged == 1)
        m_bSectionsChanged = 0;
    T2SList<ATerrainSection>::Iterator it(m_llSections3C.Begin());
    T2SList<ATerrainSection>::Iterator end(m_llSections3C.End());
    while (it != end) {
        it->DisableFade();
        it++;
    }
}

// Stand-ins for functions the original linker removed: their constants sit
// between CreateSection's and DisableFade's, and after the last function's.
static TSTRIPPED TFLOAT ATerrainInterface_StrippedA(TBOOL a_bFlag) { return a_bFlag ? -100.0f : 0.0f; }
static TSTRIPPED TFLOAT ATerrainInterface_StrippedB() { return 0.0f; }
static TSTRIPPED TFLOAT ATerrainInterface_StrippedC(TBOOL a_bFlag) { return a_bFlag ? 0.0f : -1.0f; }

void ATerrainSection::DisableFade()
{
    m_pModel->EnableSkeletonUpdate();
    AModelInstanceView *pEntity = m_pModel;
    pEntity->GetFadeDistances().y = 1.0f;
    pEntity->EnableOpacity();
    AModelInstanceView *pEntity2 = m_pModel;
    pEntity2->GetFadeParams().x = 10000000.0f;
    pEntity2->GetFadeParams().y = 10000001.0f;
    pEntity2->GetFadeDistances().x = 1.0f;
}

ATerrainSection::~ATerrainSection()
{
    ATerrainInterface::GetSingleton()->RemoveModel(m_pNode2950);
}

// TNodeTree<TResource>::Remove with the "move children to the parent" flag
// (OpenBarnyard's loop, with the new parent worked out before the child is
// read and the root compared first). GCC writes this inline function after
// the static initialiser, as in the original. The first argument is the tree
// (renderer+0x13C).
inline TResource *TResourceTree::Remove(TResource *a_pNode, TBOOL a_bFlag)
{
    TResource &node = *a_pNode;
    TNodeTree<TResource> *nodeRoot = node.Tree();
    if (nodeRoot != TNULL) {
        if (nodeRoot != this)
            return &node;
        m_Count -= 1;
    }
    if (a_bFlag == TTRUE) {
        // Move the children of the node to its parent (or to the root).
        while (node.Child() != TNULL) {
            TResource *pNewParent =
                ((node.Tree() ? node.Tree()->GetRoot() : TNULL) == node.Parent()) ? TNULL : node.Parent();
            TResource *pAttached = node.Child();
            ReInsert(pNewParent, pAttached);
        }
    }
    TResource *pParent = node.m_Parent;
    if (pParent != TNULL) {
        if (pParent->Child() == &node) {
            if (node.Next() == &node)
                pParent->m_Child = TNULL;
            else
                pParent->m_Child = node.Next();
        }
        node.m_Parent = TNULL;
    }
    node.m_Prev->m_Next = node.m_Next;
    node.m_Next->m_Prev = node.m_Prev;
    // As in TNodeTree<T>::Remove, m_Next is stored through the node's base.
    TNode *pNode = &node;
    pNode->m_Next = &node;
    node.m_Prev = &node;
    node.m_Tree = TNULL;
    return &node;
}

static TSTRIPPED TFLOAT ATerrainInterface_StrippedMinusOne() { return -1.0f; }

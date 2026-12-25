// Unit 0x7F05EF50-0x7F0603E0: the model library (AModelManager).
#include <new>
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TRenderInterface.h"
#include "game/AModelManager.h"
#include "game/AModelLighting.h"
#include "game/AStaticMeshManager.h"
#include "game/ALoadingScreenState.h"
#include "game/AModelLoader.h"
#include "toshi/TRenderName.h"

extern T2GlobalAllocator g_oGlobalAllocator;

extern AModelLighting *g_pModelLighting __asm__("_t10TSingleton1Z14AModelLighting.ms_pSingleton");

typedef AModelManager::ModelMap ModelMap;

AModelManager::AModelManager()
    : m_oModels(&g_oGlobalAllocator)
{
    new AStaticMeshManager;
    new AModelLighting(0x100, 0x100);
}

AModelManager::~AModelManager()
{
    delete AStaticMeshManager::ms_pSingleton;
    if (g_pModelLighting)
        g_pModelLighting->Destruct(3);
    UnloadAll();
    TRenderInterface *pRender = TRenderInterface::ms_pSingleton;
    pRender->FlushDyingResources();
    pRender->FlushDyingResources();
    pRender->FlushDyingResources();
    DestroyMaterials();
}

AModel *AModelManager::FindModel(const TString8 &a_rName)
{
    ModelMap::Iterator it;
    ModelMap::Iterator oFound = m_oModels.Find(a_rName);
    it = oFound;
    ModelMap::Iterator oEnd = m_oModels.End();
    if (it.m_pNode == oEnd.m_pNode)
        return TNULL;
    return it->m_Second;
}

TBOOL AModelManager::HasModel(const TString8 &a_rName)
{
    TString8 oName(a_rName, TNULL);
    ModelMap::Iterator it;
    oName = oName.MakeLower();
    ModelMap::Iterator oFound = m_oModels.Find(oName);
    it = oFound;
    ModelMap::Iterator oEnd = m_oModels.End();
    return it != oEnd;
}

AModelInstance *AModelManager::CreateInstance(const TString8 &a_rName)
{
    TString8 oName(a_rName, TNULL);
    ModelMap::Iterator it;
    AModel *pEntry = TNULL;
    oName = oName.MakeLower();
    ModelMap::Iterator oFound = m_oModels.Find(oName);
    it = oFound;
    ModelMap::Iterator oEnd = m_oModels.End();
    if (it != oEnd)
        pEntry = it->m_Second;
    return CreateInstanceOf(pEntry);
}

AModelInstance *AModelManager::CreateInstanceOf(AModel *a_pEntry)
{
    TRef<AModelInstance> oModel = a_pEntry->CreateInstance();
    return oModel;
}

void AModelManager::DestroyInstance(AModelInstance *a_pModel)
{
    ModelMap::Iterator it = FindByModel(&m_oModels, a_pModel->m_pModel);
    it->m_Second->RemoveInstance(a_pModel);
}

void AModelManager::UnloadAll()
{
    while (!m_oActive.IsEmpty()) {
        JobNode *pNode = static_cast<JobNode *>(m_oActive.PopBack());
        while (!pNode->m_oJob.IsFinished())
            ;
        delete pNode;
    }
    m_oFree.DeleteAll();
    ModelMap::Iterator it = m_oModels.Begin();
    ModelMap::Iterator oCurrent;
    while (it != m_oModels.End()) {
        oCurrent = it;
        ++it;
        while (oCurrent->m_Second->m_iFromFile != 0)
            ;
        DeleteModel(oCurrent->m_Second);
    }
    m_oModels.Clear();
}

AModel *AModelManager::NewModel(const TString8 &a_rFirst, const TString8 &a_rSecond)
{
    return new AModel(TFALSE, a_rFirst, a_rSecond);
}

AModel *AModelManager::NewModel(TFile *a_pFile, const TString8 &a_rName)
{
    return new AModel(a_pFile, a_rName);
}

void AModelManager::DeleteModel(AModel *a_pEntry)
{
    delete a_pEntry;
}

AModelManager::ModelMap::Iterator AModelManager::FindByModel(ModelMap *a_pMap, AModel *a_pEntry)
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

TBOOL AModelManager::LoadModel(TFile *a_pFile, const TString8 &a_rName)
{
    TString8 oName(a_rName, TNULL);
    oName = oName.MakeLower();
    if (m_oModels.Find(oName) != m_oModels.End())
        return TTRUE;
    // Never read: the original stores its 0 (a stripped assert's?).
    ModelMap::Iterator oNew;
    AModel *pEntry = TNULL;
    pEntry = NewModel(a_pFile, oName);
    m_oModels.Insert(oName, pEntry);
    return TFALSE;
}

TBOOL AModelManager::LoadModel(const TString8 &a_rName, const TString8 &a_rFile)
{
    TString8 oName(a_rName, TNULL);
    oName = oName.MakeLower();
    TString8 oFile(a_rFile, TNULL);
    oFile = oFile.MakeLower();
    if (m_oModels.Find(oFile) != m_oModels.End())
        return TTRUE;
    ModelMap::Iterator oNew;
    AModel *pEntry = TNULL;
    pEntry = NewModel(oName, oFile);
    m_oModels.Insert(oFile, pEntry);
    return TFALSE;
}

TBOOL AModelManager::UpdateLoading()
{
    T2SList<JobNode>::Iterator it = m_oActive.Begin();
    // Set to null and never read again: the original's frame has it.
    T2SList<JobNode>::Iterator itUnused;
    T2SList<JobNode>::Iterator pNode;
    while (it != m_oActive.End()) {
        pNode = it;
        it++;
        if (pNode->m_oJob.m_bIsFinished != 0) {
            pNode->m_pEntry->UpdateCollision();
            pNode->m_pEntry = TNULL;
            m_oActive.Erase(pNode);
            m_oFree.PushBack(pNode);
        }
    }
    return !m_oActive.IsEmpty();
}

AModel *AModelManager::LoadModelAsync(const TString8 &a_rName, const TString8 &a_rFile, TTRB::t_MemoryFuncAlloc a_fnAlloc, TTRB::t_MemoryFuncDealloc a_fnDealloc)
{
    TString8 oName(a_rName, TNULL);
    oName = oName.MakeLower();
    TString8 oFile(a_rFile, TNULL);
    oFile = oFile.MakeLower();
    AModel *pEntry = new AModel(TTRUE, oName, oFile);
    m_oModels.Insert(oFile, pEntry);
    if (m_oFree.IsEmpty())
        m_oFree.PushBack(new JobNode);
    JobNode *pNode = static_cast<JobNode *>(m_oFree.PopBack());
    TTRB *pTRB = new TTRB;
    if (a_fnAlloc != TNULL)
        pTRB->SetMemoryFunctions(a_fnAlloc, a_fnDealloc, TNULL);
    pNode->m_oJob.InitJob(pEntry->m_pModel, pTRB, a_rName.m_pBuffer);
    AAssetStreaming::ms_pSingleton->AddPendingJob(&pNode->m_oJob);
    pNode->m_pEntry = pEntry;
    m_oActive.PushBack(pNode);
    return pEntry;
}

void AModelManager::UnloadModel(const TString8 &a_rName)
{
    TString8 oName(a_rName, TNULL);
    oName = oName.MakeLower();
    ModelMap::Iterator it = m_oModels.Find(oName);
    ModelMap::Iterator oEnd = m_oModels.End();
    if (it != oEnd) {
        AModel *pEntry = it->m_Second;
        if (pEntry->m_oRefs.Size() == 0) {
            // Spin until the entry's load is done (the original's do-while:
            // an empty while puts a redundant test in front of the loop).
            do {
            } while (pEntry->m_iFromFile != 0);
            DeleteModel(pEntry);
            m_oModels.Remove(it);
        }
    }
}

void AModelManager::Update(TFLOAT a_fUnk)
{
    ModelMap::Iterator it;
    ModelMap::Iterator oEnd;
    it = m_oModels.Begin();
    oEnd = m_oModels.End();
    while (it != oEnd) {
        if (it->m_Second->m_iFromFile == 0)
            it->m_Second->UpdateInstances(a_fUnk);
        ++it;
    }
    g_pModelLighting->UpdateModels();
}

void AModelManager::Render()
{
    ModelMap::Iterator it;
    ModelMap::Iterator oEnd;
    it = m_oModels.Begin();
    oEnd = m_oModels.End();
    while (it != oEnd) {
        AModel *pEntry = it->m_Second;
        if (pEntry->m_iFromFile == 0 && pEntry->m_iUsed == 1)
            pEntry->RenderInstances();
        ++it;
    }
    it = m_oModels.Begin();
    while (it != oEnd) {
        AModel *pEntry = it->m_Second;
        if (pEntry->m_iFromFile == 0 && pEntry->m_iUsed == 0)
            pEntry->RenderInstances();
        ++it;
    }
}

void AModelManager::ForEachModel(void (*a_pFunc)(AModel *))
{
    ModelMap::Iterator it = m_oModels.Begin();
    ModelMap::Iterator oEnd = m_oModels.End();
    while (it != oEnd) {
        a_pFunc(it->m_Second);
        ++it;
    }
}

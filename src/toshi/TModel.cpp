// Unit 0x7F2A4DB4-0x7F2A5C84 (the start of the old toshi/TModel.cpp):
// TModelCollisionData, TModel and TModelInstance (include/toshi/TModel.h),
// as in OpenBarnyard, then the collision vectors' template copies.

#include <new>
#include "toshi/TModel.h"
#include "toshi/TFile.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TRenderName.h"
#include "toshi/TSkeleton.h"
#include "toshi/TStringManager.h"
#include "toshi/TTRB.h"
#include "toshi/TUtil.h"

void (*g_pfnMaterialCallback)(void *, void *, void *) = TNULL;
TModel::t_ModelLoaderTRBCallback TModel::ms_cbModelLoaderTRB = TNULL;

// What the model's TRB file has (the names are OpenBarnyard's).
struct TTMDSkeletonHeader {
    TCHAR m_szTKLName[0x14]; // 0x0
    TINT m_iRelocateBase;           // 0x14: what TSkeleton::Relocate gets
    TINT m_iTKeyCount;       // 0x18
    TINT m_iQKeyCount;       // 0x1C
    TINT m_iSKeyCount;       // 0x20
    TINT m_iTBaseIndex;      // 0x24
    TINT m_iQBaseIndex;      // 0x28
    TINT m_iSBaseIndex;      // 0x2C
};

struct TTMDCollisionGroup {
    const TCHAR *pszName;  // 0x0
    TINT iUnk4;            // 0x4
    TUINT32 iUnk3;         // 0x8
    TUINT32 uiNumFaces;    // 0xC
    TINT iSomeCount;       // 0x10
    TModelCollisionData::S1 *pS1; // 0x14
};

struct TTMDCollisionMesh {
    TINT m_iBoneID;            // 0x0
    TUINT8 *m_pVertices;       // 0x4
    TUINT32 m_uiNumVertices;   // 0x8
    TUINT16 *m_pIndices;       // 0xC
    TUINT32 m_uiNumIndices;    // 0x10
    TINT m_uiNumCollTypes;     // 0x14
    TTMDCollisionGroup *m_pCollGroups; // 0x18
};

struct TTMDCollisionHeader {
    TINT m_iNumMeshes;            // 0x0
    TTMDCollisionMesh *m_pMeshes; // 0x4
};

// The renderer's keyframe library manager (at 0x160 in TRenderInterface).
static inline TKeyframeLibraryManager &GetKeyframeLibraryManager()
{
    return TRenderInterface::GetSingleton()->m_oKeyframeLibraryManager;
}

TModelCollisionData::TModelCollisionData()
    : m_pVertices(TNULL), m_uiNumVertices(0), m_pIndices(TNULL), m_uiNumIndices(0)
{
}

TModelCollisionData::~TModelCollisionData()
{
    Clear();
}

void TModelCollisionData::Clear()
{
    if (m_pVertices)
        TFree(m_pVertices);
    m_pVertices = TNULL;
    m_uiNumVertices = 0;
    if (m_pIndices)
        TFree(m_pIndices);
    m_pIndices = TNULL;
    m_uiNumIndices = 0;
    m_vecCollGroups.Clear();
}

TINT TModelCollisionData::GetGroupForTriangleImp(TINT a_iFace)
{
    TINT iNumGroups = m_vecCollGroups.Size();
    TINT iNumFaces = 0;
    for (TINT i = 0; i < iNumGroups; i++) {
        iNumFaces += m_vecCollGroups[i].uiNumFaces;
        if (a_iFace < iNumFaces)
            return i;
    }
    return 0;
}

void TModelCollisionData::GetTriangleVertices(TINT a_iTriangle, void **a_ppVertices)
{
    TUINT16 *pIndices = &m_pIndices[a_iTriangle * 3];
    a_ppVertices[0] = m_pVertices + pIndices[0] * 0xC;
    a_ppVertices[1] = m_pVertices + pIndices[1] * 0xC;
    a_ppVertices[2] = m_pVertices + pIndices[2] * 0xC;
}

TModel::TModel()
    : m_eFlags(0), m_iNumInstances(0), m_iNumLODs(0), m_pSkeleton(TNULL), m_iNumCollisionMeshes(0),
      m_pCollisionMeshes(TNULL), m_pTRB(TNULL)
{
    m_aLODDistances[0] = 5.0f;
    m_aLODDistances[1] = 20.0f;
    for (TUINT i = 2; i < 4; i++)
        m_aLODDistances[i] = m_aLODDistances[i - 1] + m_aLODDistances[i - 1];
}

TModel::~TModel()
{
    if (m_pTRB) {
        for (TINT i = 0; i < m_iNumCollisionMeshes; i++) {
            m_pCollisionMeshes[i].m_pVertices = TNULL;
            m_pCollisionMeshes[i].m_pIndices = TNULL;
        }
        m_pTRB->Close();
        delete m_pTRB;
    }
    if (m_pCollisionMeshes)
        delete[] m_pCollisionMeshes;
}

TBOOL TModel::LoadFile(TFile *a_pFile)
{
    return LoadTRB(a_pFile);
}

TBOOL TModel::LoadFile(const TCHAR *a_szFileName)
{
    TFile *pFile = TFile::Create(TString8(a_szFileName), 1);
    if (!pFile)
        return TFALSE;
    TBOOL bResult = LoadFile(pFile);
    TFile::Destroy(pFile);
    return bResult;
}

TBOOL TModel::LoadTRB(const TCHAR *a_szFileName)
{
    if (m_pTRB)
        delete m_pTRB;
    m_pTRB = new TTRB();
    if (m_pTRB->Load(a_szFileName, 0) != TTRB::ERROR_OK)
        return TFALSE;
    return LoadTRB();
}

TBOOL TModel::LoadTRB(TFile *a_pFile)
{
    if (m_pTRB)
        delete m_pTRB;
    m_pTRB = new TTRB();
    if (m_pTRB->Load(a_pFile, 0) != TTRB::ERROR_OK)
        return TFALSE;
    return LoadTRB();
}

TBOOL TModel::LoadTRB(TTRB *a_pTRB)
{
    m_pTRB = a_pTRB;
    return LoadTRB();
}

TBOOL TModel::LoadTRB()
{
    TTMDSkeletonHeader *pSkeletonHeader = (TTMDSkeletonHeader *)m_pTRB->GetSymbolAddress("SkeletonHeader");
    if (pSkeletonHeader) {
        m_pSkeleton = (TSkeleton *)m_pTRB->GetSymbolAddress("Skeleton");
        m_pSkeleton->Relocate((void *)pSkeletonHeader->m_iRelocateBase);
        TKeyframeLibrary *pLibrary = GetKeyframeLibraryManager().GetLibrary(pSkeletonHeader->m_szTKLName);
        m_pSkeleton->m_KeyLibraryInstance.CreateEx(pLibrary, pSkeletonHeader->m_iTKeyCount,
                                                   pSkeletonHeader->m_iQKeyCount, pSkeletonHeader->m_iSKeyCount,
                                                   pSkeletonHeader->m_iTBaseIndex, pSkeletonHeader->m_iQBaseIndex,
                                                   pSkeletonHeader->m_iSBaseIndex);
    }

    TTMDCollisionHeader *pCollisionHeader = (TTMDCollisionHeader *)m_pTRB->GetSymbolAddress("Collision");
    m_iNumCollisionMeshes = pCollisionHeader->m_iNumMeshes;
    m_pCollisionMeshes = new TModelCollisionData[pCollisionHeader->m_iNumMeshes];

    for (TINT i = 0; i < pCollisionHeader->m_iNumMeshes; i++) {
        TTMDCollisionMesh &rHeader = pCollisionHeader->m_pMeshes[i];
        m_pCollisionMeshes[i].m_iBoneID = rHeader.m_iBoneID;
        m_pCollisionMeshes[i].m_pVertices = rHeader.m_pVertices;
        m_pCollisionMeshes[i].m_uiNumVertices = rHeader.m_uiNumVertices;
        m_pCollisionMeshes[i].m_pIndices = rHeader.m_pIndices;
        m_pCollisionMeshes[i].m_uiNumIndices = rHeader.m_uiNumIndices;
        m_pCollisionMeshes[i].m_vecCollGroups.SetSize(rHeader.m_uiNumCollTypes);

        // The groups are indexed through the element pointer (Data()[k]),
        // not the vector's inline operator[]: the address is then built in
        // one register, so the inner loop keeps its own k * 36 for the
        // second store as the original does.
        for (TINT k = 0; k < rHeader.m_uiNumCollTypes; k++) {
            TTMDCollisionGroup &rGroupHeader = rHeader.m_pCollGroups[k];
            m_pCollisionMeshes[i].m_vecCollGroups.Data()[k].strName =
                TPString8::Create(TStringPools::GetTPString8Pool(), rGroupHeader.pszName);
            m_pCollisionMeshes[i].m_vecCollGroups.Data()[k].uiUnk1 = rGroupHeader.iUnk3;
            m_pCollisionMeshes[i].m_vecCollGroups.Data()[k].uiNumFaces = rGroupHeader.uiNumFaces;
            m_pCollisionMeshes[i].m_vecCollGroups.Data()[k].vecS1.SetSize(rGroupHeader.iSomeCount);
            for (TINT j = 0; j < rGroupHeader.iSomeCount; j++) {
                m_pCollisionMeshes[i].m_vecCollGroups.Data()[k].vecS1[j].uiUnk1 = rGroupHeader.pS1[j].uiUnk1;
                m_pCollisionMeshes[i].m_vecCollGroups.Data()[k].vecS1[j].uiUnk2 = rGroupHeader.pS1[j].uiUnk2;
            }
        }
    }

    ms_cbModelLoaderTRB(m_pTRB, this);
    m_eFlags |= FLAGS_LOADED;
    return TTRUE;
}

TModelInstance *TModel::CreateInstance()
{
    TModelInstance *pInstance = new TModelInstance(this);
    if (pInstance) {
        if (m_pSkeleton == TNULL ||
            (pInstance->m_pSkeletonInstance = m_pSkeleton->CreateInstance(TTRUE)) != TNULL) {
            m_iNumInstances++;
            return pInstance;
        }
        delete pInstance;
    }
    return TNULL;
}

TModelInstance::TModelInstance(TModel *a_pModel)
{
    m_pModel = a_pModel;
    m_pSkeletonInstance = TNULL;
    m_fnPreRenderCb = TNULL;
    m_fnCustomRenderCb = TNULL;
    m_pCustomRenderCbUserData = TNULL;
    m_iCurrentLOD = 0;
}

TModelInstance::~TModelInstance()
{
}

void TModelInstance::Delete()
{
    if (m_pSkeletonInstance) {
        m_pSkeletonInstance->Delete();
        m_pSkeletonInstance = TNULL;
    }
    m_pModel->m_iNumInstances--;
    m_pModel = TNULL;
    delete this;
}

void TModelInstance::Update(TFLOAT a_fDeltaTime)
{
    m_pSkeletonInstance->UpdateTime(a_fDeltaTime);
}

void TModelInstance::Render()
{
    if (m_fnPreRenderCb) {
        m_fnPreRenderCb(this);
    } else if (m_fnCustomRenderCb) {
        m_fnCustomRenderCb(this, m_pCustomRenderCbUserData);
    } else {
        m_pSkeletonInstance->UpdateState();
        TRenderInterface::GetSingleton()->GetCurrentContext()->m_pCurrentSkeletonInstance = m_pSkeletonInstance;
        TModelLOD &rLOD = m_pModel->m_LODs[m_iCurrentLOD];
        for (TINT i = 0; i < rLOD.iNumMeshes; i++)
            rLOD.ppMeshes[i]->Render();
    }
}

// The collision vectors' template copies (T2DynamicVector<T>::Clear, Erase
// and SetSize in the original), written out for their two element types.

void TModelCollisionData::CollGroupVector::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        (*this)[i].~CollGroup();
    m_iNumElements = 0;
}

TModelCollisionData::CollGroupVector::Iterator TModelCollisionData::CollGroupVector::Erase(Iterator a_itFrom,
                                                                                          Iterator a_itTo)
{
    TINT iFrom = a_itFrom.m_iIndex;
    TINT iTo = a_itTo.m_iIndex;
    for (TINT i = iFrom; i < iTo; i++)
        (*this)[i].~CollGroup();
    TUtil::MemMove(&((CollGroup *)m_poElements)[iFrom], &((CollGroup *)m_poElements)[iTo], (m_iNumElements - iTo) * sizeof(CollGroup));
    m_iNumElements -= a_itTo.m_iIndex - a_itFrom.m_iIndex;
    return Iterator(a_itFrom.m_iIndex, this);
}

void TModelCollisionData::CollGroupVector::SetSize(TINT a_iNewSize)
{
    if (a_iNewSize < m_iNumElements)
        Erase(Iterator(a_iNewSize, this), Iterator(m_iNumElements, this));
    else if (a_iNewSize > m_iAllocSize)
        Reallocate(a_iNewSize, sizeof(CollGroup));
    for (TINT i = m_iNumElements; i < a_iNewSize; i++)
        new (&(*this)[i]) CollGroup();
    m_iNumElements = a_iNewSize;
}

TModelCollisionData::S1Vector::Iterator TModelCollisionData::S1Vector::Erase(Iterator a_itFrom, Iterator a_itTo)
{
    TINT iFrom = a_itFrom.m_iIndex;
    TINT iTo = a_itTo.m_iIndex;
    for (TINT i = iFrom; i < iTo; i++)
        (*this)[i].~S1();
    TUtil::MemMove(&((S1 *)m_poElements)[iFrom], &((S1 *)m_poElements)[iTo], (m_iNumElements - iTo) * sizeof(S1));
    m_iNumElements -= a_itTo.m_iIndex - a_itFrom.m_iIndex;
    return Iterator(a_itFrom.m_iIndex, this);
}

void TModelCollisionData::S1Vector::SetSize(TINT a_iNewSize)
{
    if (a_iNewSize < m_iNumElements)
        Erase(Iterator(a_iNewSize, this), Iterator(m_iNumElements, this));
    else if (a_iNewSize > m_iAllocSize)
        Reallocate(a_iNewSize, sizeof(S1));
    for (TINT i = m_iNumElements; i < a_iNewSize; i++)
        new (&(*this)[i]) S1();
    m_iNumElements = a_iNewSize;
}

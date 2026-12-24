// Unit 0x7F05A498-0x7F05ABDC: ATextureLibraryManager.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AApplication.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk7F057970.h"
#include "game/TUnk80195870.h"
#include "game/ACamera.h"
#include "game/AFXMaterial.h"
#include "game/AFXMesh.h"
#include "game/AFXShaderHAL.h"
#include "game/ANTWorldMaterial.h"
#include "game/ASkinMaterial.h"
#include "game/ASkinMaterialHAL.h"
#include "game/AWorldMaterial.h"
#include "toshi/TModel.h"
#include "toshi/TSkeleton.h"
#include "game/TUnk7F054400.h"
#include "game/TUnk7F2A7624.h"
#include "game/TUnk7F05ABDC.h"
#include "toshi/TManagedModel.h"
#include "toshi/TDebug.h"
#include "toshi/T2DList.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TStringManager.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/Unk7F2A40E0.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector2.h"
#include "game/ASysMesh.h"
#include "game/ALoadingScreenState.h"
#include "game/ASysMaterial.h"
#include "game/TUnk7F311134.h"
#include "toshi/TMath.h"
#include "toshi/TResource.h"
#include "toshi/TShader.h"
#include "toshi/TTRB.h"
#include "game/ASSeqController.h"
#include "game/ATerrainInterface.h"
#include "game/TUnk80195C20.h"
#include "game/AFXShader.h"
#include "game/ASkinShader.h"
#include "game/AStaticInstanceShader.h"
#include "game/ASysShader.h"
#include "game/AWorldShader.h"
#include "game/ALetterBoxHudElement.h"
#include "game/AMultiViewportManager.h"
#include "game/TUnk7F05EF50.h"
#include "game/T2GUIElement.h"
#include "game/AKeyFrameLibraryManager.h"
#include "game/AModelLoader.h"
#include "game/ASkinShaderHAL.h"
#include "game/ASpriteShaderHAL.h"
#include "game/ASysShaderHAL.h"
#include "game/AWorldShaderHAL.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F059C10.h"
#include "game/TUnk80195864.h"
#include "toshi/TCameraObject.h"
#include "toshi/TPlane.h"
#include "toshi/TViewport.h"
#include "toshi/TRenderContext.h"
#include "toshi/TOrderTable.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TVector4.h"
#include "game/TUnk7F1ACA78.h"

// A texture record of ATextureLibraryManager's lists (0x20 bytes).
class TUnk7F05A510Node : public T2GenericDList::Node {
public:
    TUnk7F05A510Node() : m_pUnk08(TNULL), m_iUnk18(0), m_iUnk1C(0) {}

    // Sets the record up from a library entry (fn_7F05AB00).
    void SetUp(const void *a_pEntry);
    // Lets the texture go and clears the name (fn_7F05AB6C).
    void Release();

    void *m_pUnk08;      // 0x8: the texture library's entry
    TString8 m_oName;    // 0xC
    TINT m_iUnk18;       // 0x18: the number of users
    TINT m_iUnk1C;       // 0x1C
};

// The wrapper a texture record owns at 0x8 (8 bytes).
class TUnk7F060D94 {
public:
    TUnk7F060D94();
    ~TUnk7F060D94();
    void Init(const void *a_pEntry) __asm__("Init__12TUnk7F060D94Pv");
    void Destroy() __asm__("Destroy__12TUnk7F060D94");

    TINT m_iUnk0;
    TINT m_iUnk4;
};

// One entry of a texture library's "TTL" table (0x34 bytes).
class TTextureEntry {
public:
    // The entry's name (defined at the end of this file, so it is called).
    const TCHAR *GetName() const;

    TINT m_iUnk00;
    const TCHAR *m_szName; // 0x4
    TUINT8 m_aUnk08[0x2C];
};

class TTextureTable {
public:
    TINT m_iCount;          // 0x0
    TTextureEntry *m_pEntries; // 0x4
};

// A loaded texture library: a list node, the stack of its records and the
// file (0x30 bytes).
class TTextureLibrary : public T2GenericDList::Node {
public:
    TTextureLibrary(TTRB *a_pTRB) : m_oRecords(&lbl_80197624, 0x40, 4), m_pTRB(a_pTRB) {}

    TTextureStack m_oRecords; // 0x8
    TTRB *m_pTRB;             // 0x2C
};


ATextureLibraryManager::ATextureLibraryManager()
{
}

ATextureLibraryManager::~ATextureLibraryManager()
{
    DeleteFreeRecords();
}

// Finds the record of the texture with a name (TNULL if there is none).
TUnk7F05A510 *ATextureLibraryManager::FindTexture(const TCHAR *a_szName)
{
    if (TStringManager::String8Length(a_szName) <= 0)
        return TNULL;
    T2DList<TUnk7F05A510Node>::Iterator it;
    T2DList<TUnk7F05A510Node>::Iterator itEnd;
    for (it = m_oActive.Begin(), itEnd = m_oActive.End(); it != itEnd; ++it) {
        if (TStringManager::String8CompareNoCase(it->m_oName.m_pBuffer, a_szName, -1) == 0)
            return (TUnk7F05A510 *)(TUnk7F05A510Node *)it;
    }
    return TNULL;
}

// Loads a texture library file and registers its textures.
TINT ATextureLibraryManager::LoadLibrary(const TCHAR *a_szName)
{
    TTRB *pTRB = new TTRB;
    pTRB->Load(a_szName, 0);
    return (TINT)RegisterLibrary(pTRB);
}

// Registers every texture of a loaded library as a record.
void *ATextureLibraryManager::RegisterLibrary(TTRB *a_pTRB)
{
    TTextureTable *pTable = (TTextureTable *)a_pTRB->GetSymbolAddress("TTL");
    TTextureLibrary *pLibrary = new TTextureLibrary(a_pTRB);
    m_oLibraries.PushBack(pLibrary);
    for (TINT i = 0; i < pTable->m_iCount; i++) {
        TTextureEntry *pEntry = &pTable->m_pEntries[i];
        if (FindTexture(pEntry->GetName()) == TNULL) {
            if (m_oFree.IsEmpty())
                TDebug_FinalPrintf("out of ATextureLibraryManager::AT2TextureNodes\n");
            TUnk7F05A510Node *pNode = m_oFree.PopBack();
            pNode->SetUp(pEntry);
            m_oActive.PushBack(pNode);
            pLibrary->m_oRecords.PushItem(&pNode);
            pNode->m_iUnk18++;
        }
    }
    return pLibrary;
}

// Unloads a library: its records go back to the free list.
void ATextureLibraryManager::UnloadLibrary(TINT a_iLibrary)
{
    TTextureLibrary *pLibrary = (TTextureLibrary *)a_iLibrary;
    for (TINT i = 0; i < pLibrary->m_oRecords.Size(); i++) {
        TUnk7F05A510Node *pNode = *(TUnk7F05A510Node **)pLibrary->m_oRecords.At(i);
        pNode->m_iUnk18--;
        pNode->Remove();
        pNode->Release();
        m_oFree.PushBack(pNode);
    }
    if (pLibrary->m_pTRB)
        delete pLibrary->m_pTRB;
    pLibrary->Remove();
    delete pLibrary;
}

// Deletes the unused records.
// Makes the 0x400 unused texture records.
void ATextureLibraryManager::Init()
{
    for (TINT i = 0; i < 0x400; i++)
        m_oFree.PushBack(new TUnk7F05A510Node);
}

void ATextureLibraryManager::DeleteFreeRecords()
{
    m_oFree.DeleteAll();
}

inline void TUnk7F05A510Node::SetUp(const void *a_pEntry)
{
    TUnk7F060D94 *pWrapper = new TUnk7F060D94;
    m_pUnk08 = pWrapper;
    pWrapper->Init(a_pEntry);
    m_oName = ((const TTextureEntry *)a_pEntry)->m_szName;
    m_iUnk1C = ((TUnk7F060D94 *)m_pUnk08)->m_iUnk4;
}

inline void TUnk7F05A510Node::Release()
{
    m_iUnk1C = 0;
    ((TUnk7F060D94 *)m_pUnk08)->Destroy();
    if (m_pUnk08)
        delete (TUnk7F060D94 *)m_pUnk08;
    m_pUnk08 = TNULL;
    m_oName.Remove(0, m_oName.Length());
}

inline const TCHAR *TTextureEntry::GetName() const
{
    return m_szName;
}

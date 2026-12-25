#ifndef GAME_ASTATICMESHMANAGER_H
#define GAME_ASTATICMESHMANAGER_H

#include "game/AStaticMesh.h"
#include "toshi/TString8.h"
#include "toshi/T2Array.h"
#include "toshi/T2SList.h"
#include "toshi/TMatrix44.h"

// The model manager whose pointer is AStaticMeshManager::ms_pSingleton. Its function
// AStaticMeshManager::RegisterMesh registers a mesh under a pooled name; both names are
// ours: there is none for either in a Toshi decompilation or in a string.
class AStaticMeshManager;
class TPlane;

// An empty base like TSingleton, whose static keeps the name AStaticMeshManager::ms_pSingleton.
class AStaticMeshManagerSingleton {
public:
    inline AStaticMeshManagerSingleton();
    inline ~AStaticMeshManagerSingleton();
};

// One of the 100 slots at 0x8: a key and how many users it has.
class AStaticMeshEntry {
public:
    AStaticMeshEntry() : m_iKey(0), m_sUsers(0) {}

    TINT m_iKey;      // 0x0
    TINT16 m_sUsers;  // 0x4
};

// A node of the list at 0x328 (0x54 bytes or more; its key is at 0x50).
class AStaticMeshItem : public T2GenericSList::Node {
public:
    // Takes a reference to the named model (the entity manager passes the
    // name and the transform).
    AStaticMeshItem(const TCHAR *a_szName, const TMatrix44 &a_rMatrix);
    ~AStaticMeshItem();

    TUINT8 m_aUnk04[0xC];  // 0x4
    TMatrix44 m_oMatrix;   // 0x10
    TINT m_iKey;           // 0x50
    TINT m_iVisible;         // 0x54
    TUINT8 m_aUnk58[8];      // 0x58..0x5F: the entity manager allocates 0x60 bytes
};

class AStaticMeshManager : public AStaticMeshManagerSingleton {
public:
    AStaticMeshManager();
    ~AStaticMeshManager();
    void UpdateMeshes();
    void ClearItems();
    void DestroyEntries();
    AStaticMeshEntry *FindOrLoadModel(const TString8 &a_rName);
    AStaticMeshEntry *FindEntry(TINT a_iKey);

    T2SList<T2GenericSList::Node> m_oList4; // 0x4
    T2Array<AStaticMeshEntry, 100> m_aEntries; // 0x8
    T2SList<AStaticMeshItem> m_oList328;  // 0x328

    static AStaticMeshManager *ms_pSingleton;


    // AStaticMeshManager::RegisterMesh takes the model's name (r4) and the mesh to set up (r5).
    TBOOL RegisterMesh(const TString8 *a_pName, AStaticMesh *a_pNode);
    void CullItems(const TPlane *a_pPlanes, TINT a_iNumPlanes);
    void RemoveMesh(AStaticMesh *a_pNode);
};

inline AStaticMeshManagerSingleton::AStaticMeshManagerSingleton() { AStaticMeshManager::ms_pSingleton = static_cast<AStaticMeshManager *>(this); }
inline AStaticMeshManagerSingleton::~AStaticMeshManagerSingleton() { AStaticMeshManager::ms_pSingleton = TNULL; }

// Square of the nearest-player search radius.
extern TFLOAT g_fPickupMagnetRangeSq;

#endif

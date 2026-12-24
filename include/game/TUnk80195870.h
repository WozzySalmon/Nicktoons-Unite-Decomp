#ifndef GAME_TUNK80195870_H
#define GAME_TUNK80195870_H

#include "game/TUnk7F059C10.h"
#include "toshi/TString8.h"
#include "toshi/T2Array.h"
#include "toshi/T2SList.h"
#include "toshi/TMatrix44.h"

// The model manager whose pointer is lbl_80195870. Its function
// fn_7F059F60 registers a mesh under a pooled name; both the class and the
// function are named after the pointer/address, as there is no name for
// either in a Toshi decompilation or in a string.
class TUnk80195870;
class TPlane;

// An empty base like TSingleton, whose static keeps the name lbl_80195870.
class TUnk80195870Singleton {
public:
    inline TUnk80195870Singleton();
    inline ~TUnk80195870Singleton();
};

// One of the 100 slots at 0x8: a key and how many users it has.
class TUnk80195870Entry {
public:
    TUnk80195870Entry() : m_iKey(0), m_sUsers(0) {}

    TINT m_iKey;      // 0x0
    TINT16 m_sUsers;  // 0x4
};

// A node of the list at 0x328 (0x54 bytes or more; its key is at 0x50).
class TUnk80195870Item : public T2GenericSList::Node {
public:
    // Takes a reference to the named model (the entity manager passes the
    // name and the transform).
    TUnk80195870Item(const TCHAR *a_szName, const TMatrix44 &a_rMatrix) __asm__("fn_7F059AFC");
    ~TUnk80195870Item();

    TUINT8 m_aUnk04[0xC];  // 0x4
    TMatrix44 m_oMatrix;   // 0x10
    TINT m_iKey;           // 0x50
    TINT m_iUnk54;         // 0x54
};

class TUnk80195870 : public TUnk80195870Singleton {
public:
    TUnk80195870();
    ~TUnk80195870();
    void UpdateMeshes() __asm__("fn_7F05A07C");
    void ClearItems() __asm__("fn_7F059E74");
    void Unk7F05A22C();
    TUnk80195870Entry *FindOrLoadModel(const TString8 &a_rName) __asm__("fn_7F05A23C");
    TUnk80195870Entry *FindEntry(TINT a_iKey);

    T2SList<T2GenericSList::Node> m_oList4; // 0x4
    T2Array<TUnk80195870Entry, 100> m_aEntries; // 0x8
    T2SList<TUnk80195870Item> m_oList328;  // 0x328

    static TUnk80195870 *ms_pSingleton __asm__("lbl_80195870");


    // fn_7F059F60 takes the model's name (r4) and the mesh to set up (r5).
    TBOOL RegisterMesh(const TString8 *a_pName, TUnk7F059C10 *a_pNode);
    void CullItems(const TPlane *a_pPlanes, TINT a_iNumPlanes) __asm__("fn_7F05A320");
    void RemoveMesh(TUnk7F059C10 *a_pNode) __asm__("fn_7F059FB8");
};

inline TUnk80195870Singleton::TUnk80195870Singleton() { TUnk80195870::ms_pSingleton = static_cast<TUnk80195870 *>(this); }
inline TUnk80195870Singleton::~TUnk80195870Singleton() { TUnk80195870::ms_pSingleton = TNULL; }

// Square of the nearest-player search radius.
extern TFLOAT lbl_80195BC0;

#endif

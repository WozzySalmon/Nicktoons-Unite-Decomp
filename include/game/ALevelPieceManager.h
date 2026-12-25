#ifndef GAME_ALEVELPIECEMANAGER_H
#define GAME_ALEVELPIECEMANAGER_H

#include "toshi/Defines.h"
#include "toshi/T2SList.h"
#include "toshi/TVector4.h"
#include "game/ALevelArea.h"

// The streaming areas (game/ALevelPieceManager.cpp): boxes with the names of the
// terrain pieces that belong in them. The singleton is at g_pLevelPieceManager;
// nothing in the game or in a string names it. Terrain pieces are loaded
// (a material library and a model, "NAME.ttl" and "NAME.trb") when the
// camera moves into an area that lists them, and let go when it leaves.

// The nodes of the three lists (in the .cpp).
class ALoadedPiece;
class ALoadingPiece;

// An empty base like TSingleton, whose static keeps the name g_pLevelPieceManager.
class ALevelPieceManager;
class ALevelPieceManagerBase {
public:
    inline ALevelPieceManagerBase();
    inline ~ALevelPieceManagerBase();
};

// The areas the point is in (at most five): a count, then the pointers.
class AVisibleAreas {
public:
    AVisibleAreas() : m_iCount(0) {}

    void Clear();
    TINT Size() const;
    void Push(ALevelArea *const &a_rpArea);
    ALevelArea *&operator[](TINT a_iIndex) { return m_apItems[a_iIndex]; }

    TINT m_iCount;                  // 0x0
    ALevelArea *m_apItems[5];     // 0x4
};

// The block stack of areas (0x24 bytes, like AStringStack's).
class ALevelAreaStack {
public:
    ALevelAreaStack(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize) __asm__("__21T2GenericDynamicStackP11T2Allocatorii");
    ~ALevelAreaStack() { Clear(); }

    void PushRaw() __asm__("Push__21T2GenericDynamicStack");
    void PopRaw() __asm__("Pop__21T2GenericDynamicStack");
    // The out-of-line copies of the stack's functions for this item size.
    void Pop();
    void Clear();
    ALevelArea *Back();
    ALevelArea *Push();
    TINT Size() const;
    ALevelArea *At(TINT a_iIndex);

    TINT m_iUnk00;
    TINT m_iItemSize;          // 0x4
    TINT m_iBlockItems;        // 0x8
    TINT m_iCount;             // 0xC
    ABlockPointerVector m_vBlocks; // 0x10

    void **Blocks() { return (void **)m_vBlocks.m_poElements; }
};

class ALevelPieceManager : public ALevelPieceManagerBase {
public:
    ALevelPieceManager();
    ~ALevelPieceManager();

    void AddArea(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2, const char **a_pUnk3,
                     TINT a_iUnk4);
    void UnloadPieces();
    void UnloadPieceLibraries();
    // TTRUE while it still has work; AGameLoader calls it until it is done.
    TBOOL UpdateLoading();
    void Update(void *a_pUnk);
    void FindVisibleAreas(AVisibleAreas *a_pVisible, const void *a_pUnk);
    void Unk7F1AC5B8();
    void LoadPieceNow(const TCHAR *a_szName);

    AVisibleAreas m_oVisible;           // 0x4
    T2SList<ALoadedPiece> m_oLoaded;    // 0x1C: the pieces that are in
    ALevelAreaStack m_oAreas;               // 0x20
    ALevelArea *m_pCurrent;                 // 0x44
    TINT m_iUpdateState;                            // 0x48: 0 before the first update, 2 just after a change
    T2SList<ALoadingPiece> m_oLoading;  // 0x4C: the pieces that are loading
    TINT m_iPaused;                            // 0x50

    static ALevelPieceManager *ms_pSingleton __asm__("_18ALevelPieceManager.ms_pSingleton");
};

inline ALevelPieceManagerBase::ALevelPieceManagerBase()
{
    ALevelPieceManager::ms_pSingleton = static_cast<ALevelPieceManager *>(this);
}

inline ALevelPieceManagerBase::~ALevelPieceManagerBase()
{
    ALevelPieceManager::ms_pSingleton = TNULL;
}

#endif

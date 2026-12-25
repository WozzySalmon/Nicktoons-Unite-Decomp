#ifndef GAME_AENTITYHASH_H
#define GAME_AENTITYHASH_H

#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TVector3.h"
#include "toshi/TNodeList.h"
#include "toshi/T2ObjectPool.h"
#include "game/AEntityHashCallback.h"
class ANTEntityManager;
class ANTWorldEntity;
class AEntityHash;

// A spatial hash of the world entities (0x16030 bytes), the same class as
// OpenToshi's AEntityHash (de Blob). This engine's copy has 4096 cells, a
// pool of 1024 refs and 501 result pointers. Only the names of the functions
// that can be identified from that decomp are kept; everything else is named
// after its address. The code is in src/game/AEntityHash.cpp.

// A link of an entity into one cell (0x14 bytes): a node of the cell's list,
// the entity and the entity's next link.
class AEntityHashRef : public TNodeList<AEntityHashRef>::TNode {
public:
    AEntityHashRef(AEntityHashRef *a_pNextRef, ANTWorldEntity *a_pEntity);
    // Empty and out of line: `delete` frees the ref with TFree.
    ~AEntityHashRef();

    ANTWorldEntity *m_pEntity;  // 0xC
    AEntityHashRef *m_pNextRef; // 0x10
};

// A cell: the list of its refs (its destructor, inlined in AEntityHash's,
// deletes them).
typedef TNodeList<AEntityHashRef> AEntityHashCell;

struct AEntityHashResult {
    ANTWorldEntity *m_pEntity;
    TFLOAT m_fUnk04;
};

// The a_uiIndex-th result of a search. The callers' code adds the scaled
// index to the array (index first: `lwzx rEntity, rOffset, rArray`), which
// `a_pResults[a_uiIndex]` gives the other way round.
inline AEntityHashResult &AEntityHashResultAt(AEntityHashResult *a_pResults, TUINT32 a_uiIndex)
{
    return *(AEntityHashResult *)(a_uiIndex * sizeof(AEntityHashResult) + (TUINT)a_pResults);
}

extern AEntityHash *s_pAEntityHashSingleton __asm__("_11AEntityHash.ms_pSingleton");

template <class T>
class AEntityHashSingleton {
protected:
    AEntityHashSingleton() { s_pAEntityHashSingleton = static_cast<T *>(this); }
    ~AEntityHashSingleton() { s_pAEntityHashSingleton = TNULL; }
};

class AEntityHash : public TObject, public AEntityHashSingleton<AEntityHash> {
    TDECLARE_CLASS();

public:
    AEntityHash();
    virtual ~AEntityHash();

    void RemoveEntity(ANTWorldEntity *a_pEntity);
    AEntityHashRef *NewRef(ANTWorldEntity *a_pEntity, AEntityHashRef *a_pNextRef);
    TINT GetCellX(TFLOAT a_fValue);
    TINT GetCellY(TFLOAT a_fValue);
    AEntityHashRef *InsertEntity(ANTWorldEntity *a_pEntity, TINT a_iUnk);
    TBOOL AddIfInRange(ANTWorldEntity *a_pEntity, const TVector3 &a_rcPosition, TFLOAT a_fRadius,
                      TINT a_iUnk, TUINT32 *a_pCount, TINT a_iMax);
    // The radius is the second parameter (its callers set f1 up right after r4).
    void SearchAll(const TVector4 *a_pPosition, TFLOAT a_fRadius, TUINT32 *a_pCount, TINT a_iUnk, TINT a_iMax,
                     AEntityHashCallback *a_pCallback);
    // The entities near a_pEntity (its translation and its radius at 0x80).
    AEntityHashResult *FindNearEntity(ANTWorldEntity *a_pEntity, TUINT32 *a_pCount,
                                    AEntityHashCallback *a_pCallback, TINT a_iUnk, TINT a_iMax);
    // The radius is the second parameter, as SearchAll's: callers set f1 up
    // right after r4 (argument setups that tie follow the parameter order;
    // APlayerEntity's APlayerEntity::FindTarget, with eleven calls, shows it).
    AEntityHashResult *FindInRadius(const void *a_pKey, TFLOAT a_fRadius, TUINT32 *a_pCount,
                                   AEntityHashCallback *a_pCallback, TINT a_iUnk, TINT a_iMax, TINT a_iUnk2);
    TUINT32 NextTimeStamp();
    void Init(ANTEntityManager *a_pManager, TFLOAT a_fMinX, TFLOAT a_fMinY, TFLOAT a_fMaxX,
                     TFLOAT a_fMaxY, TINT a_iXDiv, TINT a_iYDiv);

    static TUINT32 ms_uiTimeStamp __asm__("_11AEntityHash.ms_uiTimeStamp");
    static AEntityHash *ms_pSingleton __asm__("_11AEntityHash.ms_pSingleton");

    // Scratch fields of the brute-force query, in the padding after TObject.
    TUINT32 *m_pQueryCount;       // 0x8
    TINT m_iQueryUse3D;           // 0xC
    TINT m_iQueryMax;             // 0x10
    TUINT8 m_aUnk14[0xC];         // 0x14..0x1F
    TVector4 m_vQuery;            // 0x20
    TFLOAT m_fQueryRadius;        // 0x30
    TBOOL m_bQueryFull;           // 0x34
    ANTEntityManager *m_pManager;     // 0x38
    TUINT32 m_uiUnk3C;            // 0x3C
    T2ObjectPool<AEntityHashRef, 1024> m_oRefPool; // 0x40
    AEntityHashCell m_oRoot;      // 0x5050: the list of the entities outside the grid
    TFLOAT m_fMaxX;               // 0x5060
    TFLOAT m_fMaxY;               // 0x5064
    TINT m_iXDiv;                 // 0x5068
    TINT m_iYDiv;                 // 0x506C
    TFLOAT m_fCellWidth;          // 0x5070
    TFLOAT m_fCellHeight;         // 0x5074
    TFLOAT m_fInvCellWidth;       // 0x5078
    TFLOAT m_fInvCellHeight;      // 0x507C
    TFLOAT m_fXOffset;            // 0x5080
    TFLOAT m_fYOffset;            // 0x5084
    AEntityHashCell m_aCells[64][64];    // 0x5088
    AEntityHashResult m_apResults[501]; // 0x15088
};

#endif

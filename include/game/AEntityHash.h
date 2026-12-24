#ifndef GAME_AENTITYHASH_H
#define GAME_AENTITYHASH_H

#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TVector3.h"
#include "game/AEntityHashCallback.h"
class ANTEntityManager;
class ANTWorldEntity;


class AEntityHashRef;
class AEntityHashCell;
class AEntityHash;

// A spatial hash of the world entities (0x16030 bytes), the same class as
// OpenToshi's AEntityHash (de Blob). This engine's copy has 4096 cells, a
// pool of 1024 refs and 501 result pointers. Only the names of the functions
// that can be identified from that decomp are kept; everything else is named
// after its address. The code is in src/game/AEntityHash.cpp.

// The cell roots and the refs share the same list-link layout: a word at 0
// (the cell pointer in a ref) and the links at +4 and +8. They are separate
// classes so that the word at 0 keeps its own type in each; the loops walk
// the links with the root/ref type that owns them.
class AEntityHashCell {
public:
    // An empty list: the links point at the cell itself. With m_iUnk0 set
    // first, AEntityHash's constructor gets the original's row loop (the
    // next row in a register of its own, two copies at the loop end: 62 of
    // 62 instructions, 18 differ); the original's stores themselves are in
    // the order next, prev, m_iUnk0, count. Written in that order (or as a
    // node base class with next, prev and m_iUnk0 and the cell's count, the
    // TNodeList form), the stores match but the row loop loses one of its
    // two copies (61 of 62, 28 differ).
    AEntityHashCell()
    {
        m_iUnk0 = 0;
        m_pPrev = (AEntityHashRef *)this;
        m_pNext = (AEntityHashRef *)this;
        m_iCount = 0;
    }
    // Unlinks and deletes every ref still in the list (defined after
    // AEntityHashRef).
    inline ~AEntityHashCell();

    // A position in the list, in the form of de Blob's TNodeList iterator
    // (OpenToshi): ++ checks for TNULL and != returns a TBOOL, and the empty
    // destructor keeps the iterator in memory (the queries' loops). The
    // engine's TNodeList iterator has no != (adding one changes the loops of
    // eight matched engine units).
    class Iterator {
    public:
        Iterator(AEntityHashRef *a_pRef) : m_pRef(a_pRef) {}
        ~Iterator() {}

        AEntityHashRef *operator->() const { return m_pRef; }
        TBOOL operator!=(const Iterator &a_rOther) const { return m_pRef != a_rOther.m_pRef; }
        inline void operator++();

        AEntityHashRef *m_pRef;
    };

    Iterator Begin() const { return Iterator(m_pNext); }
    Iterator End() const { return Iterator((AEntityHashRef *)this); }

    TINT m_iUnk0;              // 0x0 (unused in a root)
    AEntityHashRef *m_pNext;   // 0x4
    AEntityHashRef *m_pPrev;   // 0x8
    TINT m_iCount;             // 0xC
};

// A link of an entity into one cell (0x14 bytes): the cell at 0, the list
// links at 4 and 8, the entity at 0xC and the entity's next link at 0x10.
class AEntityHashRef {
public:
    AEntityHashRef(AEntityHashRef *a_pNextRef, ANTWorldEntity *a_pEntity);
    // Empty and out of line: `delete` frees the ref with TFree.
    ~AEntityHashRef();

    AEntityHashCell *m_pCell;   // 0x0
    AEntityHashRef *m_pNext;    // 0x4
    AEntityHashRef *m_pPrev;    // 0x8
    ANTWorldEntity *m_pEntity;  // 0xC
    AEntityHashRef *m_pNextRef; // 0x10
};

inline void AEntityHashCell::Iterator::operator++()
{
    if (m_pRef)
        m_pRef = m_pRef->m_pNext;
}

inline AEntityHashCell::~AEntityHashCell()
{
    while (m_pNext != (AEntityHashRef *)this) {
        AEntityHashRef *pRef = m_pNext;
        pRef->m_pCell = TNULL;
        pRef->m_pPrev->m_pNext = pRef->m_pNext;
        pRef->m_pNext->m_pPrev = pRef->m_pPrev;
        pRef->m_pNext = pRef;
        pRef->m_pPrev = pRef;
        m_iCount--;
        delete pRef;
    }
}

// The free-list allocator interface: the nine virtual functions of the
// vtable at 0x80053CB0 (the class has no data, so the vptr is at 0 in the
// allocator below). It declares no destructor: the allocator's virtual
// destructor (the vtable's last slot) is the only one, and destroying the
// allocator stores only its own vtable. AAIBehaviour's pool calls the
// free-list functions through this class too.
class TUnk7F0760B4 {
public:
    virtual void *Unk7F0760B4(TINT a_iUnk);
    virtual TINT Unk7F0760D4();
    virtual void Unk7F0760DC(AEntityHashRef *a_pRef);
    virtual TBOOL Unk7F0760FC();
    virtual void *Unk7F076114();
    virtual TINT Unk7F07615C();
    virtual TINT Unk7F076164();
    virtual TINT Unk7F07618C();
    virtual TBOOL Unk7F076194(const void *a_pIndex);

    // Out of line here (fn_7F29A52C, fn_7F29A560, fn_7F29A584 and
    // fn_7F29A598 in other units).
    void Unk7F29A52C(void *a_pFirst, TINT a_iCount, TINT a_iStride) __asm__("Init__12TUnk7F29A52CPvii");
    TINT Unk7F29A560() __asm__("Count__C12TUnk7F29A52C");
    void *Unk7F29A584() __asm__("Pop__12TUnk7F29A52C");
    void Unk7F29A598(void *a_pNode) __asm__("Push__12TUnk7F29A52CPv");
};

// The allocator, at AEntityHash+0x40 (0x5010 bytes): the free-list head at
// +4 and the refs' storage from +0x10. Its inline constructor hands the
// storage to the free list (AEntityHash's constructor calls Init before it
// builds its root cell).
class TUnk7F075044 : public TUnk7F0760B4 {
public:
    TUnk7F075044() { Unk7F29A52C(m_aRefs, 0x400, sizeof(AEntityHashRef)); }

    void *Unk7F0760B4(TINT a_iUnk);
    TINT Unk7F0760D4();
    void Unk7F0760DC(AEntityHashRef *a_pRef);
    TBOOL Unk7F0760FC();
    void *Unk7F076114();
    TINT Unk7F07615C();
    TINT Unk7F076164();
    TINT Unk7F07618C();
    TBOOL Unk7F076194(const void *a_pIndex);
    // Inline: AEntityHash's destructor only stores the vtable.
    virtual ~TUnk7F075044() {}

    void *m_pUnk4;                     // 0x4
    TUINT8 m_aUnk8[8];                 // 0x8..0xF
    // Raw storage: the refs are built with placement new when they are
    // taken from the free list.
    TUINT8 m_aRefs[0x400 * sizeof(AEntityHashRef)]; // 0x10
};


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

extern AEntityHash *s_pAEntityHashSingleton __asm__("lbl_801959A0");

template <class T>
class TUnk7F075134Singleton {
protected:
    TUnk7F075134Singleton() { s_pAEntityHashSingleton = static_cast<T *>(this); }
    ~TUnk7F075134Singleton() { s_pAEntityHashSingleton = TNULL; }
};

class AEntityHash : public TObject, public TUnk7F075134Singleton<AEntityHash> {
    TDECLARE_CLASS();

public:
    AEntityHash();
    virtual ~AEntityHash();

    void Unk7F0753E4(ANTWorldEntity *a_pEntity);
    AEntityHashRef *Unk7F075498(ANTWorldEntity *a_pEntity, AEntityHashRef *a_pNextRef);
    TINT Unk7F07550C(TFLOAT a_fValue);
    TINT Unk7F075550(TFLOAT a_fValue);
    AEntityHashRef *Unk7F075594(ANTWorldEntity *a_pEntity, TINT a_iUnk);
    TBOOL Unk7F075704(ANTWorldEntity *a_pEntity, const TVector3 &a_rcPosition, TFLOAT a_fRadius,
                      TINT a_iUnk, TUINT32 *a_pCount, TINT a_iMax);
    // The radius is the second parameter (its callers set f1 up right after r4).
    void Unk7F07583C(const TVector4 *a_pPosition, TFLOAT a_fRadius, TUINT32 *a_pCount, TINT a_iUnk, TINT a_iMax,
                     AEntityHashCallback *a_pCallback);
    // The entities near a_pEntity (its translation and its radius at 0x80).
    AEntityHashResult *Unk7F07596C(ANTWorldEntity *a_pEntity, TUINT32 *a_pCount,
                                    AEntityHashCallback *a_pCallback, TINT a_iUnk, TINT a_iMax);
    // The radius is the third parameter: the function's prologue copies f1
    // between r4 and r6, and callers that pass it with an fmr set f1 up
    // before r7/r8 (argument setups that tie follow the parameter order;
    // AEnemy::Unk7F0C00D4, fn_7F1E03A8).
    AEntityHashResult *Unk7F075B94(const void *a_pKey, TUINT32 *a_pCount, TFLOAT a_fRadius,
                                   AEntityHashCallback *a_pCallback, TINT a_iUnk, TINT a_iMax, TINT a_iUnk2);
    TUINT32 Unk7F075EB0();
    void Unk7F075F0C(ANTEntityManager *a_pManager, TFLOAT a_fMinX, TFLOAT a_fMinY, TFLOAT a_fMaxX,
                     TFLOAT a_fMaxY, TINT a_iXDiv, TINT a_iYDiv);

    static TUINT32 ms_uiTimeStamp __asm__("lbl_801959A4");
    static AEntityHash *ms_pSingleton __asm__("lbl_801959A0");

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
    TUnk7F075044 m_oFreeList;     // 0x40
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

#ifndef GAME_TUNK7F194E2C_H
#define GAME_TUNK7F194E2C_H

#include "toshi/Defines.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/T2RedBlackTree.h"
#include "toshi/TSortedArray.h"
#include "toshi/T2Array.h"

class T2Allocator;

// The 0x24-byte weapon-slot descriptor filled by fn_7F1948BC.
class TUnk7F1948BC {
public:
    TUnk7F1948BC() {}
    // Fills the slot (fn_7F1948BC): it assigns the name and returns nothing,
    // so it is not a constructor.
    void Unk7F1948BC(TINT a_iUnk0, const TCHAR *a_szName, TINT a_iUnk10, TINT a_iUnk14, TINT a_iUnk20);

    TINT m_iUnk0;          // 0x0
    TString8 m_oUnk4;      // 0x4
    TINT m_iUnk10;         // 0x10
    TINT m_iUnk14;         // 0x14
    TINT m_iUnk18;         // 0x18
    TINT m_iUnk1C;         // 0x1C
    TINT m_iUnk20;         // 0x20
};

// The red-black tree wrapper at block+0x260. Its constructor and destructor
// only call the generic tree's ones; the rest are the callbacks the manager
// uses to keep a name-to-weapon map.
// The generic tree's API is what fn_7F196928/fn_7F196958 call. The alias
// keeps the declaration readable; the class adds no data of its own.
typedef T2GenericRedBlackTree TUnk7F196928Base;

class TUnk7F196C18;

class TUnk7F196928 : public TUnk7F196928Base {
public:
    TUnk7F196928() {}
    TUnk7F196928(T2Allocator *a_pAllocator);
    ~TUnk7F196928();

    // The tree's iterator, as in T2RedBlackTree: a node pointer with the
    // successor step. Only the functions below use it.
    class Iterator {
    public:
        Iterator() {}
        Iterator(T2GenericRedBlackTreeNode *a_pNode) : m_pNode(a_pNode) {}
        Iterator(const Iterator &a_rOther) : m_pNode(a_rOther.m_pNode) {}
        // Declared: the discarded iterator Unk7F196C18 returns then has a
        // destructor to run, and GCC keeps its slot's address in a saved
        // register across TUnk80195C40::Unk7F195E80's sixteen calls.
        ~Iterator() {}
        T2GenericRedBlackTreeNode *GetNode() const { return m_pNode; }
        TBOOL operator==(const Iterator &a_rOther) const { return m_pNode == a_rOther.m_pNode; }
        TBOOL operator!=(const Iterator &a_rOther) const { return m_pNode != a_rOther.m_pNode; }
        Iterator &operator++()
        {
            m_pNode = GetSuccessorOf(m_pNode);
            return *this;
        }

        T2GenericRedBlackTreeNode *m_pNode;
    };

    Iterator Unk7F1969C8();
    Iterator Unk7F196A00();
    void Unk7F196A0C(Iterator a_oIt, Iterator a_oEnd);
    void Unk7F196AA8();
    // Inserts a copy of the value and returns its node.
    Iterator Unk7F196AFC(const TUnk7F196C18 &a_rValue);
    // Inserts the name and index.
    Iterator Unk7F196C18(TCHAR *const &a_rpzName, const TINT &a_riIndex);
};

// The tree the block keeps at 0x260: TUnk7F196928 with an out-of-line
// constructor (fn_7F196978) and destructor (fn_7F1969A8) of its own, which
// only call the base's.
class TUnk7F1969A8 : public TUnk7F196928 {
public:
    TUnk7F1969A8(T2Allocator *a_pAllocator); // fn_7F196978
    ~TUnk7F1969A8();
};

// The 0x18-byte tree node: the generic node plus a name and an index.
class TUnk7F196AFCNode {
public:
    T2GenericRedBlackTreeNode m_oBase; // 0x0
    const TCHAR *m_pzName; // 0x10
    void *m_pUnk14;        // 0x14
};

// A tiny value object used by fn_7F196C18.
class TUnk7F196C18 {
public:
    TUnk7F196C18() {}
    TUnk7F196C18(TCHAR *a_pzName, TINT a_iIndex) : m_pzUnk0(a_pzName), m_iUnk4(a_iIndex) {}
    TUnk7F196C18(const TUnk7F196C18 &a_rOther) : m_pzUnk0(a_rOther.m_pzUnk0), m_iUnk4(a_rOther.m_iUnk4) {}

    TCHAR *m_pzUnk0;
    TINT m_iUnk4;
};

// One entry of the block's sorted array: a group number and the group's
// first slot. Its declared destructor gives the array's new[] its count.
struct TUnk7F194918Group {
    TUnk7F194918Group() {}
    TUnk7F194918Group(TINT a_iKey, TUnk7F1948BC *a_pSlots) : m_iKey(a_iKey), m_pSlots(a_pSlots) {}
    TUnk7F194918Group(const TUnk7F194918Group &a_rcOther) : m_iKey(a_rcOther.m_iKey), m_pSlots(a_rcOther.m_pSlots) {}
    TUnk7F194918Group &operator=(const TUnk7F194918Group &a_rcOther)
    {
        m_iKey = a_rcOther.m_iKey;
        m_pSlots = a_rcOther.m_pSlots;
        return *this;
    }
    ~TUnk7F194918Group() {}

    TINT m_iKey;             // 0x0
    TUnk7F1948BC *m_pSlots;  // 0x4
};

// Orders the groups by number.
struct TUnk7F194918GroupSort {
    TINT operator()(const TUnk7F194918Group &a_rcA, const TUnk7F194918Group &a_rcB) const
    {
        return a_rcA.m_iKey - a_rcB.m_iKey;
    }
};

// The 0x288-byte block built by fn_7F194918, twice inside the manager.
class TUnk7F194918 {
public:
    TUnk7F194918();
    // Out of line (fn_7F196C60): the tree, the groups, then the four slot
    // arrays, each destroyed by its own loop.
    ~TUnk7F194918();
    TUnk7F194918 &Unk7F194C70(const TUnk7F194918 &a_rOther);

    // Four groups of four slots (separate fixed arrays: the destructor has a
    // loop for each; as T2Array members, the extra class layer is what gives
    // the original's register choice in it). Code that walks all sixteen
    // steps from one to the next.
    T2Array<TUnk7F1948BC, 4> m_aGroup0;   // 0x0
    T2Array<TUnk7F1948BC, 4> m_aGroup1;   // 0x90
    T2Array<TUnk7F1948BC, 4> m_aGroup2;   // 0x120
    T2Array<TUnk7F1948BC, 4> m_aGroup3;   // 0x1B0
    TUnk7F1948BC *m_apUnk240[4]; // 0x240..0x250
    TSortedArray<TUnk7F194918Group, TUnk7F194918GroupSort> m_oGroups; // 0x250: grows by 10
    TUnk7F1969A8 m_oUnk260;      // 0x260..0x278
    TINT m_aiUnk278[4];          // 0x278..0x288: 8, 0xC, 7, 0
};


#endif

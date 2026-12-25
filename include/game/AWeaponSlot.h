#ifndef GAME_AWEAPONSLOT_H
#define GAME_AWEAPONSLOT_H

#include "toshi/Defines.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/T2RedBlackTree.h"
#include "toshi/TSortedArray.h"
#include "toshi/T2Array.h"

class T2Allocator;

// The 0x24-byte weapon-slot descriptor filled by fn_7F1948BC.
class AWeaponSlot {
public:
    AWeaponSlot() {}
    // Fills the slot (fn_7F1948BC): it assigns the name and returns nothing,
    // so it is not a constructor.
    void SetUp(TINT a_iUnk0, const TCHAR *a_szName, TINT a_iUnk10, TINT a_iUnk14, TINT a_iUnk20);

    TINT m_iUnlocked;          // 0x0
    TString8 m_oName;      // 0x4
    TINT m_iWeapon;         // 0x10
    TINT m_iSlot;         // 0x14
    TINT m_iUses;         // 0x18
    TINT m_iLevel;         // 0x1C
    TINT m_iSelectable;         // 0x20
};

// The red-black tree wrapper at block+0x260. Its constructor and destructor
// only call the generic tree's ones; the rest are the callbacks the manager
// uses to keep a name-to-weapon map.
// The generic tree's API is what fn_7F196928/fn_7F196958 call. The alias
// keeps the declaration readable; the class adds no data of its own.
typedef T2GenericRedBlackTree TUnk7F196928Base;

class AWeaponNameKey;

class AWeaponNameMap : public TUnk7F196928Base {
public:
    AWeaponNameMap() {}
    AWeaponNameMap(T2Allocator *a_pAllocator);
    ~AWeaponNameMap();

    // The tree's iterator, as in T2RedBlackTree: a node pointer with the
    // successor step. Only the functions below use it.
    class Iterator {
    public:
        Iterator() {}
        Iterator(T2GenericRedBlackTreeNode *a_pNode) : m_pNode(a_pNode) {}
        Iterator(const Iterator &a_rOther) : m_pNode(a_rOther.m_pNode) {}
        // Declared: the discarded iterator Insert returns then has a
        // destructor to run, and GCC keeps its slot's address in a saved
        // register across AWeaponManager::InitNames's sixteen calls.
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

    Iterator Begin();
    Iterator End();
    void Erase(Iterator a_oIt, Iterator a_oEnd);
    void Clear();
    // Inserts a copy of the value and returns its node.
    Iterator InsertValue(const AWeaponNameKey &a_rValue);
    // Inserts the name and index.
    Iterator Insert(TCHAR *const &a_rpzName, const TINT &a_riIndex);
};

// The tree the block keeps at 0x260: AWeaponNameMap with an out-of-line
// constructor (fn_7F196978) and destructor (fn_7F1969A8) of its own, which
// only call the base's.
class AWeaponSlotMap : public AWeaponNameMap {
public:
    AWeaponSlotMap(T2Allocator *a_pAllocator); // fn_7F196978
    ~AWeaponSlotMap();
};

// The 0x18-byte tree node: the generic node plus a name and an index.
class AWeaponNameNode {
public:
    T2GenericRedBlackTreeNode m_oBase; // 0x0
    const TCHAR *m_pzName; // 0x10
    void *m_pUnk14;        // 0x14
};

// A tiny value object used by fn_7F196C18.
class AWeaponNameKey {
public:
    AWeaponNameKey() {}
    AWeaponNameKey(TCHAR *a_pzName, TINT a_iIndex) : m_pzName(a_pzName), m_iIndex(a_iIndex) {}
    AWeaponNameKey(const AWeaponNameKey &a_rOther) : m_pzName(a_rOther.m_pzName), m_iIndex(a_rOther.m_iIndex) {}

    TCHAR *m_pzName;
    TINT m_iIndex;
};

// The 0x288-byte block built by fn_7F194918, twice inside the manager.
class AWeaponSet {
public:
    AWeaponSet();
    // Out of line (fn_7F196C60): the tree, the groups, then the four slot
    // arrays, each destroyed by its own loop.
    ~AWeaponSet();
    AWeaponSet &CopyFrom(const AWeaponSet &a_rOther);

    // Four groups of four slots (separate fixed arrays: the destructor has a
    // loop for each; as T2Array members, the extra class layer is what gives
    // the original's register choice in it). Code that walks all sixteen
    // steps from one to the next.
    T2Array<AWeaponSlot, 4> m_aGroup0;   // 0x0
    T2Array<AWeaponSlot, 4> m_aGroup1;   // 0x90
    T2Array<AWeaponSlot, 4> m_aGroup2;   // 0x120
    T2Array<AWeaponSlot, 4> m_aGroup3;   // 0x1B0
    AWeaponSlot *m_apGroups[4]; // 0x240..0x250
    // 0x250: each group's first slot by its number (grows by 10).
    TKeyedArray<TINT, AWeaponSlot *> m_oGroups;
    AWeaponSlotMap m_oWeaponNames;      // 0x260..0x278
    TINT m_aiCurrentWeapons[4];          // 0x278..0x288: 8, 0xC, 7, 0
};


#endif

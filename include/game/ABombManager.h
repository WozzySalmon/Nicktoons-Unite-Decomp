#ifndef GAME_ABOMBMANAGER_H
#define GAME_ABOMBMANAGER_H

#include "toshi/Defines.h"
#include "toshi/TClass.h"

class APropBomb;
class ABombManager;

// A counted array of three bomb entities: the count is at 0 and the pointers
// follow it. The functions at fn_7F127A94..fn_7F127B5C operate on it; the
// last three return an iterator by value (Begin, End, Remove).
class ABombArray {
public:
    // A position: the index and the array.
    class Iterator {
    public:
        Iterator() {}
        Iterator(TINT a_iIndex, ABombArray *a_pArray) : m_iIndex(a_iIndex), m_pArray(a_pArray) {}
        // User-declared: Remove's by-value argument is then copied to the
        // stack member by member (ABombManager::ReturnBomb).
        Iterator(const Iterator &a_rOther) : m_iIndex(a_rOther.m_iIndex), m_pArray(a_rOther.m_pArray) {}
        TBOOL operator==(const Iterator &a_rOther) const
        {
            return m_iIndex == a_rOther.m_iIndex && m_pArray == a_rOther.m_pArray;
        }
        TBOOL operator!=(const Iterator &a_rOther) const
        {
            return m_iIndex != a_rOther.m_iIndex || m_pArray != a_rOther.m_pArray;
        }
        Iterator &operator++()
        {
            m_iIndex++;
            return *this;
        }
        APropBomb *&operator*() const { return m_pArray->m_apEntities[m_iIndex]; }

        TINT m_iIndex;               // 0x0
        ABombArray *m_pArray; // 0x4
    };

    Iterator Begin();                    // fn_7F127B34
    Iterator End();                      // fn_7F127B48
    Iterator Remove(Iterator a_oIt);     // fn_7F127B5C: closes the gap

    TINT m_iCount;            // 0x0
    APropBomb *m_apEntities[3]; // 0x4..0xF
};

// The 0x28 bytes before the helper's vtable pointer: two of those arrays.
// The base constructor publishes the singleton before the derived constructor
// writes the vtable pointer, and its destructor clears it afterwards.
class ABombManagerBase {
public:
    ABombManagerBase() { ms_pSingleton = (ABombManager *)this; }
    ~ABombManagerBase() { ms_pSingleton = TNULL; }

    static ABombManager *ms_pSingleton __asm__("_16ABombManagerBase.ms_pSingleton");

    TUINT8 m_aUnk00[8];        // 0x00..0x07
    ABombArray m_oArray8;  // 0x08
    ABombArray m_oArray18; // 0x18
};

// The 0x2C-byte manager the bubble wand allocates (fn_7F18CF74 calls
// TMalloc(0x2C) then fn_7F1277E8). It creates the bombs, hands one to the
// player on request and returns exploded ones to the entity list. Its vtable
// is lbl_80074A90, whose only slot is fn_7F127834.
class ABombManager : public ABombManagerBase {
public:
    ABombManager();
    virtual ~ABombManager(); // slot 1

    void CreateBombs();
    void ClearBombs();
    APropBomb *TakeBomb();
    void ReturnBomb(APropBomb *a_pEntity);

    static void PushEntity(ABombArray *a_pArray, APropBomb **a_ppEntity);
    static void ClearEntities(ABombArray *a_pArray);
    static TBOOL IsArrayEmpty(ABombArray *a_pArray);
    static TINT *GetLastEntity(ABombArray *a_pArray);
    static void PopEntity(ABombArray *a_pArray);

};

#endif

#ifndef GAME_TUNK7F1277E8_H
#define GAME_TUNK7F1277E8_H

#include "toshi/Defines.h"
#include "toshi/TClass.h"

class APropBomb;
class TUnk7F1277E8;

// A counted array of three bomb entities: the count is at 0 and the pointers
// follow it. The functions at fn_7F127A94..fn_7F127B5C operate on it; the
// last three return an iterator by value (Begin, End, Remove).
class TUnk7F1277E8Array {
public:
    // A position: the index and the array.
    class Iterator {
    public:
        Iterator() {}
        Iterator(TINT a_iIndex, TUnk7F1277E8Array *a_pArray) : m_iIndex(a_iIndex), m_pArray(a_pArray) {}
        // User-declared: Remove's by-value argument is then copied to the
        // stack member by member (TUnk7F1277E8::Unk7F127998).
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
        TUnk7F1277E8Array *m_pArray; // 0x4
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
class TUnk7F1277E8Base {
public:
    TUnk7F1277E8Base() { ms_pSingleton = (TUnk7F1277E8 *)this; }
    ~TUnk7F1277E8Base() { ms_pSingleton = TNULL; }

    static TUnk7F1277E8 *ms_pSingleton __asm__("lbl_80195B90");

    TUINT8 m_aUnk00[8];        // 0x00..0x07
    TUnk7F1277E8Array m_oArray8;  // 0x08
    TUnk7F1277E8Array m_oArray18; // 0x18
};

// The 0x2C-byte manager the bubble wand allocates (fn_7F18CF74 calls
// TMalloc(0x2C) then fn_7F1277E8). It creates the bombs, hands one to the
// player on request and returns exploded ones to the entity list. Its vtable
// is lbl_80074A90, whose only slot is fn_7F127834.
class TUnk7F1277E8 : public TUnk7F1277E8Base {
public:
    TUnk7F1277E8();
    virtual ~TUnk7F1277E8(); // slot 1

    void Unk7F127888();
    void Unk7F1278F4();
    APropBomb *Unk7F12792C();
    void Unk7F127998(APropBomb *a_pEntity);

    static void Unk7F127A94(TUnk7F1277E8Array *a_pArray, APropBomb **a_ppEntity);
    static void Unk7F127AB8(TUnk7F1277E8Array *a_pArray);
    static TBOOL Unk7F127AF4(TUnk7F1277E8Array *a_pArray);
    static TINT *Unk7F127B04(TUnk7F1277E8Array *a_pArray);
    static void Unk7F127B14(TUnk7F1277E8Array *a_pArray);

};

#endif

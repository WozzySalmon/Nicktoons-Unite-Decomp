#ifndef GAME_TUNK7F14BA28_H
#define GAME_TUNK7F14BA28_H

#include "toshi/Defines.h"
#include "toshi/TSingleton.h"
#include "toshi/TSortedArray.h"

// The sorted (id, value) pair kept by the "Powerup.trb" table. The array is
// allocated with a cookie, as `new TUnk7F14BA28Entry[n]` would be. The
// copy constructor keeps the entry's temporaries addressable: with it the
// lookup key takes the frame slot (0x10) before the search's own result
// temporary (0x18), as the original's Unk7F14BEE8 has them.
class TUnk7F14BA28Entry {
public:
    TUnk7F14BA28Entry() {}
    TUnk7F14BA28Entry(TINT a_iId) : m_iId(a_iId) {}
    TUnk7F14BA28Entry(const TUnk7F14BA28Entry &a_rOther) : m_iId(a_rOther.m_iId), m_fValue(a_rOther.m_fValue) {}
    TUnk7F14BA28Entry &operator=(const TUnk7F14BA28Entry &a_rOther)
    {
        m_iId = a_rOther.m_iId;
        m_fValue = a_rOther.m_fValue;
        return *this;
    }
    ~TUnk7F14BA28Entry() {}
    TINT m_iId;
    TFLOAT m_fValue;
};

// Orders the entries by their ids.
struct TUnk7F14BA28EntrySort {
    TINT operator()(const TUnk7F14BA28Entry &a_rcA, const TUnk7F14BA28Entry &a_rcB) const
    {
        return a_rcA.m_iId - a_rcB.m_iId;
    }
};

// The four words at 0x4..0x13 of the table object: a sorted array of the
// entries, kept sorted by id.
class TUnk7F14BA28Table : public TSortedArray<TUnk7F14BA28Entry, TUnk7F14BA28EntrySort> {
public:
    TUnk7F14BA28Table(TINT a_iGrowSize, TINT a_iSize)
        : TSortedArray<TUnk7F14BA28Entry, TUnk7F14BA28EntrySort>(a_iGrowSize, a_iSize)
    {
    }
};

// The powerup table built from "Powerup.trb" at boot (0x18 bytes: its vtable
// pointer is at 0x14). Its constructor is called from Unk7F067CF8's unit and
// the singleton pointer (a TSingleton, lbl_80195BD8) is read by the weapon
// code.
class TUnk7F14BA28 : public TSingleton<TUnk7F14BA28> {
public:
    TUnk7F14BA28();
    virtual ~TUnk7F14BA28();

    TINT Unk7F14BB1C(const TCHAR *a_szFile);
    void Unk7F14BBDC(TINT a_iId, TFLOAT *a_pfValue);
    TFLOAT Unk7F14BEE8(TINT a_iId);

    // 0x0: the empty TSingleton base still takes 4 bytes
    TUnk7F14BA28Table m_oTable; // 0x4
    // 0x14: the vtable pointer of the virtual destructor.
};

#endif

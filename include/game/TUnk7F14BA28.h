#ifndef GAME_TUNK7F14BA28_H
#define GAME_TUNK7F14BA28_H

#include "toshi/Defines.h"
#include "toshi/TSingleton.h"

// The sorted (id, value) pair kept by the "Powerup.trb" table. The array is
// allocated with a cookie, as `new TUnk7F14BA28Entry[n]` would be.
class TUnk7F14BA28Entry {
public:
    ~TUnk7F14BA28Entry() {}
    TINT m_iId;
    TFLOAT m_fValue;
};

// The four words at 0x4..0x13 of the table object (offsets below are the
// class's own; add 0x4 for the table object).
class TUnk7F14BA28Table {
public:
    TINT m_iGrowSize;              // 0x0
    TINT m_iNumElements;           // 0x4
    TINT m_iAllocSize;             // 0x8
    TUnk7F14BA28Entry *m_pEntries; // 0xC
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

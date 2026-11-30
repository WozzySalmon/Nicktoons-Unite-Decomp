#ifndef TOSHI_TUNK7F26245C_H
#define TOSHI_TUNK7F26245C_H

#include "toshi/Defines.h"
#include "toshi/TPString8.h"

// The functions at 0x7F26245C belong to a small class whose code was emitted
// here. Its name isn't in a Toshi decomp or a string, so it keeps its address.
// GCC places the vptr after the class's own data: the fields below end at
// 0x10, so the vptr is at 0x10 as in the original's constructor.
class TUnk7F26245C {
public:
    TUnk7F26245C();
    virtual ~TUnk7F26245C();
    virtual TINT Unk7F2624F8();
    virtual TINT Unk7F26251C();
    virtual TINT Unk7F262524();
    TBOOL Unk7F262500(const TUnk7F26245C &a_rOther);

    void *m_pUnk00;      // 0x0
    void *m_pUnk04;      // 0x4
    void *m_pUnk08;      // 0x8
    TPString8 m_oString; // 0xC
};

// The object whose deleting destructor is at 0x7F263134: 0x10 bytes of data,
// then the vptr.
class TUnk7F263134 {
public:
    virtual ~TUnk7F263134();

    TUINT8 m_aUnk[0x10]; // 0x0
};

#endif

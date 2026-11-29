#ifndef TOSHI_TUNK7F2B38EC_H
#define TOSHI_TUNK7F2B38EC_H

#include "toshi/Defines.h"

// The index-data buffers the GameCube TIndexPoolResource creates (the code
// is in game/Unk7F2B38EC.cpp). Their vtable is at 0x18, after two self
// pointers and the data of an unknown base. Only the slots the pool calls
// are declared, named by the vtable offsets used at the call sites.
class TUnk7F2B38EC {
public:
    virtual void *Unk08();
    virtual void Unk10();
    virtual void *Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual ~TUnk7F2B38EC();

    TUINT8 m_aUnk08[0x18]; // 0x8: the vtable is at 0x18
};

// The three buffers TIndexPoolResource::Create allocates: 0x1C, 0x30 and
// 0x24 bytes. Their constructors are in game/Unk7F2B38EC.cpp.
class TUnk7F2B39D4 : public TUnk7F2B38EC {
public:
    TUnk7F2B39D4(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag) __asm__("fn_7F2B39D4");
};

class TUnk7F2B3B28 : public TUnk7F2B38EC {
public:
    TUnk7F2B3B28(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag) __asm__("fn_7F2B3B28");

    TUINT8 m_aUnk1C[0x14]; // 0x1C
};

class TUnk7F2B3DA0 : public TUnk7F2B38EC {
public:
    TUnk7F2B3DA0(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag) __asm__("fn_7F2B3DA0");

    TUINT8 m_aUnk1C[0x8]; // 0x1C
};

#endif

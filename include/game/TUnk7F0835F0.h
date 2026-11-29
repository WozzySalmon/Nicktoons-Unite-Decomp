#ifndef GAME_TUNK7F0835F0_H
#define GAME_TUNK7F0835F0_H

#include "toshi/TVector4.h"

// The character returned by Unk7F0835F0 for the pooled string "sandy".
// Its first 0x14 bytes are data; the vtable pointer follows. The virtual
// slots keep address names (no Toshi decomp names this class).
class TUnk7F0835F0Base {
public:
    TUINT8 m_aUnk00[0x14]; // 0x0

    virtual TINT Unk00();
    virtual TINT Unk01();
    virtual TINT Unk02();
    virtual TINT Unk03();
    virtual TINT Unk04();
    virtual TINT Unk05();
    virtual TINT Unk06();
    virtual TINT Unk07();
    virtual TINT Unk08();
    virtual TINT Unk09();
    virtual TINT Unk10();
    virtual TINT Unk11();
    virtual TINT Unk12();
    virtual TINT Unk13();
    virtual TINT Unk14();
    virtual TINT Unk15();
    virtual TINT Unk16();
    virtual TINT Unk17();
    virtual TINT Unk18();
    virtual TINT Unk19();
    virtual TINT Unk20();
    virtual TINT Unk21();
    virtual TINT Unk22();
    virtual TINT Unk23();
    virtual TINT Unk24();
    virtual TINT Unk25();
    virtual TINT Unk26();
    virtual TINT Unk27();
    virtual TINT Unk28();
    virtual TINT Unk29();
    virtual TINT Unk30();
    virtual TINT Unk31();
    virtual TINT Unk32();
    virtual TINT Unk33();
    virtual TINT Unk34();
    virtual TINT Unk35();
    virtual TINT Unk36();
    virtual TINT Unk37();
    virtual TINT Unk38();
    virtual TINT Unk39();
    virtual TINT Unk40();
    virtual TINT Unk41();
    virtual TINT Unk42();
    virtual TINT Unk43();
    virtual TINT Unk44();
};

class TUnk7F0835F0 : public TUnk7F0835F0Base {
public:
    TUINT8 m_aUnk18[0x48];
    TVector4 m_vecUnk60; // 0x60
};

#endif

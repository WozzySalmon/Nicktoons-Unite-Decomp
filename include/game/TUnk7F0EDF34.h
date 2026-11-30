#ifndef GAME_TUNK7F0EDF34_H
#define GAME_TUNK7F0EDF34_H

#include "toshi/Defines.h"

// Placeholder for the object an AEnemySchedule keeps at 0x20, named after the
// helper that returns it. The code here calls virtual slots 33 and 50 and
// reads the int at 0x130; fn_7F0EDA38 calls slot 21 on it. Its vtable is not
// written in this unit, so the intervening slots only fix their offsets.
// Vtable is at 0, so the data sits in the derived class (GCC 2.95 puts a
// root class's vptr after its data).
class TUnk7F0EDF34Base {
public:
    virtual void Unk01();  // slot 1
    virtual void Unk02();  // slot 2
    virtual void Unk03();  // slot 3
    virtual void Unk04();  // slot 4
    virtual void Unk05();  // slot 5
    virtual void Unk06();  // slot 6
    virtual void Unk07();  // slot 7
    virtual void Unk08();  // slot 8
    virtual void Unk09();  // slot 9
    virtual void Unk10();  // slot 10
    virtual void Unk11();  // slot 11
    virtual void Unk12();  // slot 12
    virtual void Unk13();  // slot 13
    virtual void Unk14();  // slot 14
    virtual void Unk15();  // slot 15
    virtual void Unk16();  // slot 16
    virtual void Unk17();  // slot 17
    virtual void Unk18();  // slot 18
    virtual void Unk19();  // slot 19
    virtual void Unk20();  // slot 20
    virtual void Unk21();  // slot 21
    virtual void Unk22();  // slot 22
    virtual void Unk23();  // slot 23
    virtual void Unk24();  // slot 24
    virtual void Unk25();  // slot 25
    virtual void Unk26();  // slot 26
    virtual void Unk27();  // slot 27
    virtual void Unk28();  // slot 28
    virtual void Unk29();  // slot 29
    virtual void Unk30();  // slot 30
    virtual void Unk31();  // slot 31
    virtual void Unk32();  // slot 32
    virtual void Unk33(TINT a_iUnk); // slot 33
    virtual void Unk34();  // slot 34
    virtual void Unk35();  // slot 35
    virtual void Unk36();  // slot 36
    virtual void Unk37();  // slot 37
    virtual void Unk38();  // slot 38
    virtual void Unk39();  // slot 39
    virtual void Unk40();  // slot 40
    virtual void Unk41();  // slot 41
    virtual void Unk42();  // slot 42
    virtual void Unk43();  // slot 43
    virtual void Unk44();  // slot 44
    virtual void Unk45();  // slot 45
    virtual void Unk46();  // slot 46
    virtual void Unk47();  // slot 47
    virtual void Unk48();  // slot 48
    virtual void Unk49();  // slot 49
    virtual void Unk50(TINT a_iUnk); // slot 50
};

class TUnk7F0EDF34 : public TUnk7F0EDF34Base {
public:
    TUINT8 m_aUnk04[0x130 - 0x4];
    TINT m_iUnk130; // 0x130
};

#endif

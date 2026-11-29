#ifndef GAME_AGUIRENDEROBJECT_H
#define GAME_AGUIRENDEROBJECT_H

#include "toshi/TResource.h"

class TUnk7F2B1F6C;
class TUnk7F035288;
class TUnk7F035CA8;

// The object at AGUIRenderObject+0x34 (constructor fn_7F2B1F6C): its vtable
// pointer is at 0x430, after 0x430 bytes of data (GCC 2.95 puts it after the
// members of the class that introduces virtual functions). Only what this
// unit uses is known.
class TUnk7F2B1F6C {
public:
    virtual void Unk00(TINT a_iUnk) = 0;

    // The floats at 0x1C and 0x20 of the object at 0x4.
    TFLOAT Unk7F2B251C() __asm__("fn_7F2B251C");
    TFLOAT Unk7F2B2528() __asm__("fn_7F2B2528");

    TUINT8 m_aUnk[0x430];
};

// The object at AGUIRenderObject+0x38: its shorts at 0x6c/0x6e divide the
// two floats written at 0x21c/0x220 of the object at its 0xcc, and its 0x144
// is passed to fn_7F266CE8.
class TUnk7F035288 {
public:
    void Unk7F266CE8(TINT a_iUnk) __asm__("fn_7F266CE8");

    TUINT8 m_aUnk00[4];          // 0x0
    TUINT8 m_aUnk04[0x68];       // 0x4
    TINT16 m_iUnk6C;             // 0x6c
    TINT16 m_iUnk6E;             // 0x6e
    TUINT8 m_aUnk70[0x5C];       // 0x70
    TUnk7F035CA8 *m_pUnkCC;    // 0xcc
    TUINT8 m_aUnkD0[0x74];       // 0xd0
    TINT m_iUnk144;             // 0x144
};

// The object at that resource's 0xcc: the two floats at 0x21c/0x220 are
// written here, and virtual slots 13 and 14 are called.
class TUnk7F035CA8Base {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
};

class TUnk7F035CA8 : public TUnk7F035CA8Base {
public:
    TUINT8 m_aUnk04[0x218];       // 0x4
    TFLOAT m_fUnk21C;             // 0x21c
    TFLOAT m_fUnk220;             // 0x220
};

class AGUIRenderObject;

// The 8-byte object at AGUIRenderObject+0x2c: its 0x4 points back to the
// render object. Its functions are in this unit.
class TUnk7F03534C {
public:
    void Unk7F03534C(AGUIRenderObject *a_pUnk4) __asm__("fn_7F03534C");
    AGUIRenderObject *Unk7F035354() __asm__("fn_7F035354");
    TINT Unk7F03535C() __asm__("fn_7F03535C");
    TINT Unk7F0353A8() __asm__("fn_7F0353A8");
    TINT Unk7F03540C() __asm__("fn_7F03540C");

    TUINT8 m_aUnk00[4];            // 0x0
    AGUIRenderObject *m_pUnk4;    // 0x4
};

// AGUIRenderObject (0x40 bytes): a TResource with an object at 0x2c that
// points back to it, two pointers at 0x34 and 0x38 and a word at 0x3c. Not
// OpenJPOG's AGUIRenderObject (a GUI component with a scene and viewport). The
// code is in src/game/AGUIRenderObject.cpp.
class AGUIRenderObject : public TResource {
    TDECLARE_CLASS();

public:
    AGUIRenderObject();
    virtual ~AGUIRenderObject();

    // Slot 7 replaces TResource::OnDestroy with an empty function; slot 8
    // (new) keeps its argument at 0x3c and calls TResource::Create.
    virtual void OnDestroy() __asm__("fn_7F0351C0");
    virtual TBOOL Unk08(TUINT32 a_uiUnk3C) __asm__("fn_7F03519C");

    TUnk7F2B1F6C *Unk7F0351C4() __asm__("fn_7F0351C4");
    TUnk7F2B1F6C *Unk7F0351CC(TUnk7F2B1F6C *a_pUnk34) __asm__("fn_7F0351CC");
    TUnk7F035288 *Unk7F035288(TUnk7F035288 *a_pUnk38) __asm__("fn_7F035288");
    TUnk7F035288 *Unk7F035344() __asm__("fn_7F035344");

    TUnk7F03534C m_oUnk2C;          // 0x2c
    TUnk7F2B1F6C *m_pUnk34;      // 0x34
    TUnk7F035288 *m_pUnk38;       // 0x38
    TUINT32 m_uiUnk3C;             // 0x3c
};

#endif

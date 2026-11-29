#ifndef GAME_TUNK7F00B270_H
#define GAME_TUNK7F00B270_H

#include "toshi/Defines.h"

// The base of the front end's menu screens (vtable pointer at 0x14). Only the
// virtual slots called by AFrontEndMainMenuState are declared; their names are
// their slots, because the screens' code isn't decompiled. The two screens
// this unit creates are sized after the values passed to their constructors.
class TUnk7F00B270Base {
public:
    TUINT8 m_aUnk00[0x14];
};

class TUnk7F00B270 : public TUnk7F00B270Base {
public:
    virtual ~TUnk7F00B270();
    virtual void Unk01();
    virtual void Unk02();
    virtual TBOOL Unk03();
    virtual TBOOL Unk04();
    virtual void Unk05();
    virtual void Unk06(TFLOAT a_fDeltaTime);
    virtual void Unk07();
    virtual void Unk08();
    virtual TBOOL Unk09();
    virtual void Unk10();
};

class TUnk7F00A524 : public TUnk7F00B270 {
public:
    TUnk7F00A524(class AFrontEndMainMenuState *a_pState, TINT a_iUnk) __asm__("fn_7F00A524");
    TUINT8 m_aUnk18[0x90 - 0x18];
};

class TUnk7F00B874 : public TUnk7F00B270 {
public:
    TUnk7F00B874(class AFrontEndMainMenuState *a_pState) __asm__("fn_7F00B874");
    TUINT8 m_aUnk18[0x20 - 0x18];
};

#endif

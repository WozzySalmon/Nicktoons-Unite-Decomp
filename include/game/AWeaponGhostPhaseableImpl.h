#ifndef GAME_AWEAPONGHOSTPHASEABLEIMPL_H
#define GAME_AWEAPONGHOSTPHASEABLEIMPL_H

// Placeholders for the engine objects used by game/AWeaponGhostPhaseable.cpp.
// Their units are still the original's code, so their functions keep their
// addresses' names.

#include "game/TUnk7F05EF50.h"


// The model's deleting destructor is the first slot of the vtable at 0xB8.
// AWeapon only knows the model as AModelInstance; this view is used for the
// release call, whose code is the original's (a virtual destructor with the
// in-charge flag 3), not AModelInstance::Delete's.
class TUnk7F05D870DeleteData {
public:
    TUINT8 m_aUnk[0xB8];
};

class TUnk7F05D870Delete : public TUnk7F05D870DeleteData {
public:
    virtual ~TUnk7F05D870Delete() = 0;
};

// lbl_801958A0 is a pointer to the model manager at AApplication+0x40.
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

// The vtable slots of the 8-byte object the weapon creates for its ghost
// form: seven functions, then the deleting destructor (fn_7F069904) in slot 7.
class TUnk7F069724Base {
public:
    virtual void Unk0();
    virtual void Unk1();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void Unk5();
    virtual void Unk6();
    virtual ~TUnk7F069724Base();
};

// The object itself: its constructor is out of line (fn_7F069724), and the
// vptr is at 0 because the virtual functions are inherited.
class TUnk7F069724 : public TUnk7F069724Base {
public:
    TUnk7F069724() __asm__("fn_7F069724");

    TINT m_iUnk04; // 0x4
};

#endif

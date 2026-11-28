#ifndef GAME_AWEAPON_H
#define GAME_AWEAPON_H

#include "toshi/TObject.h"

// Base class of the weapons (0x10 bytes). Only declared as far as its
// subclasses need: its unit (game/Unk7F18B300.cpp) is still the original's
// code, so the virtual functions keep their addresses' names, and their
// argument types are guesses from their code.
class AWeapon : public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AWeapon();

    virtual TINT Unk7F18BA04() __asm__("fn_7F18BA04"); // returns 0x11
    virtual void Unk7F18BA0C() __asm__("fn_7F18BA0C"); // does nothing
    virtual void Unk7F18BA10() __asm__("fn_7F18BA10"); // does nothing
    virtual void Unk7F18BA14(TINT a_iUnk) __asm__("fn_7F18BA14"); // sets m_iUnk08
    virtual TBOOL Unk7F18B470() __asm__("fn_7F18B470");
    virtual TBOOL Unk7F18B4BC() __asm__("fn_7F18B4BC");
    virtual void Unk7F18BA1C() __asm__("fn_7F18BA1C"); // does nothing
    virtual void Unk7F18B490(TINT a_iUnk) __asm__("fn_7F18B490");
    virtual void Unk7F18B524() __asm__("fn_7F18B524");

    void *m_pUnk04; // 0x4: an object with a reference count
    TINT m_iUnk08;  // 0x8
    TINT m_iUnk0C;  // 0xC
};

#endif

#ifndef GAME_AWEAPON_H
#define GAME_AWEAPON_H

#include "toshi/TObject.h"
#include "game/AModelInstance.h"

class TVector4;

// Base class of the weapons (0x10 bytes). Only declared as far as its
// subclasses need: its unit (game/Unk7F18B300.cpp) is still the original's
// code, so the virtual functions keep their addresses' names, and their
// argument types are guesses from their code and their overrides'.
class AWeapon : public TObject {
    TDECLARE_CLASS();

public:
    AWeapon() __asm__("fn_7F18B370");
    virtual ~AWeapon();

    virtual TINT Unk7F18BA04() __asm__("fn_7F18BA04"); // returns 0x11
    // Does nothing; the overrides add the time step to a timer.
    virtual void Unk7F18BA0C(TFLOAT a_fDeltaTime) __asm__("fn_7F18BA0C");
    virtual void Unk7F18BA10(const TVector4 &a_rVec, TBOOL a_bUnk) __asm__("fn_7F18BA10"); // does nothing
    virtual void Unk7F18BA14(void *a_pEntity) __asm__("fn_7F18BA14"); // sets m_pEntity
    virtual TBOOL Unk7F18B470() __asm__("fn_7F18B470");
    virtual TBOOL Unk7F18B4BC() __asm__("fn_7F18B4BC");
    virtual void Unk7F18BA1C() __asm__("fn_7F18BA1C"); // does nothing
    virtual void Unk7F18B490(TBOOL a_bUnk) __asm__("fn_7F18B490");
    virtual TINT Unk7F18B524(TBOOL a_bUnk1, TBOOL a_bUnk2) __asm__("fn_7F18B524");
    // Calls fn_7F02F6F4 on the holding entity when it is an APlayerEntity.
    void Unk7F18B8E0(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3) __asm__("fn_7F18B8E0");

    AModelInstance *m_pUnk04; // 0x4: a counted model
    void *m_pEntity; // 0x8: the entity holding the weapon (fn_7F18B524 checks for an APlayerEntity)
    TINT m_iUnk0C;  // 0xC
};

#endif

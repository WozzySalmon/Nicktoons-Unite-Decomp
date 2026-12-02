#ifndef GAME_AWEAPON_H
#define GAME_AWEAPON_H

#include "toshi/TObject.h"
#include "toshi/TRef.h"
#include "game/AModelInstance.h"

class TVector4;

// Base class of the weapons (0x10 bytes), in game/AWeapon.cpp. The virtual
// functions keep their addresses' names: neither Toshi decomp has this class,
// and the argument types come from the code and the subclasses' overrides.
class AWeapon : public TObject {
    TDECLARE_CLASS();

public:
    AWeapon();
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

    AModelInstance *Unk7F18B468() __asm__("fn_7F18B468");
    TINT Unk7F18B644(const TVector4 &a_rVec, TINT a_iUnk, TFLOAT a_fMaxDist, TFLOAT a_fDotLimit) __asm__("fn_7F18B644");
    void Unk7F18B8E0(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3) __asm__("fn_7F18B8E0");

    TRef<AModelInstance> m_pUnk04; // 0x4: a counted model
    void *m_pEntity; // 0x8: the entity holding the weapon (fn_7F18B524 checks for an APlayerEntity)
    TINT m_iUnk0C;  // 0xC
};

// The functions in the vtable slots after the destructor are inline in the
// original: GCC writes their copies after the static initialiser.
inline TINT AWeapon::Unk7F18BA04() { return 0x11; }
inline void AWeapon::Unk7F18BA0C(TFLOAT a_fDeltaTime) {}
inline void AWeapon::Unk7F18BA10(const TVector4 &a_rVec, TBOOL a_bUnk) {}
inline void AWeapon::Unk7F18BA14(void *a_pEntity) { m_pEntity = a_pEntity; }
inline void AWeapon::Unk7F18BA1C() {}

#endif

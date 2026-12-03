#ifndef GAME_ATIMMYWEAPON_H
#define GAME_ATIMMYWEAPON_H

#include "game/AWeapon.h"
#include "game/AApplication.h"
#include "game/TUnk7F022F6C.h"
#include "toshi/T2Allocator.h"
#include "toshi/TRef.h"
#include "toshi/TRefCounted.h"
#include "toshi/TPString8.h"
#include "toshi/TVector4.h"

class TPString8;
class PProperties;
class TSkeleton;
class AAnimationBreakpoint;
class AAnimationBreakpointSound;

// AApplication's animation-breakpoint database, whose singleton pointer is
// lbl_80195678. The four methods below are the string-table calls made by
// the powerup helpers.
typedef TUnk7F02132C TUnk80195678;

// Timmy's weapon (0x10 bytes, no data of its own): the base of the other
// Timmy weapons, such as AWeaponFreezeRay. Its unit also holds the loading
// of the game's "PowerupData" symbol and the helpers that make powerups.
class ATimmyWeapon : public AWeapon {
    TDECLARE_CLASS();

public:
    virtual ~ATimmyWeapon() {}

    class AAnimatableObject *Unk7F18AF44(TPString8 *a_pString) __asm__("fn_7F18AF44");
    void Unk7F18AFC4(void *a_pObj) __asm__("fn_7F18AFC4");
    void Unk7F18AFF0(class AAnimatableObject *a_pData, TPString8 *a_pName, TBOOL a_bFlag) __asm__("fn_7F18AFF0");

    // AWeapon::Unk7F18B490 overridden with an empty body.
    virtual void Unk7F18B490(TBOOL a_bUnk) __asm__("fn_7F18B264");

    virtual void *Unk60() __asm__("fn_7F18B254");
    virtual void Unk64(void *a_pUnk) __asm__("fn_7F18B25C");
    virtual void Unk68(TINT a_iUnk) __asm__("fn_7F18B268");
    virtual void *Unk6C() __asm__("fn_7F18B26C");
    virtual void Unk70() __asm__("fn_7F18B274");
    virtual TVector4 Unk74() __asm__("fn_7F18B278");
};

void Unk7F18ADD0(const TCHAR *a_szFile) __asm__("fn_7F18ADD0");
void Unk7F18AE60() __asm__("fn_7F18AE60");

#endif

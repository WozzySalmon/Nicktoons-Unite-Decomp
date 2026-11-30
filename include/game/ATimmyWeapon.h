#ifndef GAME_ATIMMYWEAPON_H
#define GAME_ATIMMYWEAPON_H

#include "game/AWeapon.h"
#include "game/AApplication.h"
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

// The counted object at the powerup data's 0x28: its TObject base is at 4
// (the count comes first), so Delete is reached through the second base.
class TUnk7F18B048 : public TRefCounted, public TObject {
public:
    virtual ~TUnk7F18B048() {}
    void Unk7F023B34(class TUnk7F022F6C *a_pObj) __asm__("fn_7F023B34");
};
// The counted object at 0x3C: the count is at 0 and its vtable follows
// 0xB4 bytes of data. Delete is the ordinary deleting destructor.
class TUnk7F18B0A0 : public TRefCounted {
public:
    TINT m_aUnk04[0xB4 / 4];
    virtual ~TUnk7F18B0A0() {}
    void Delete() { delete this; }
};

// The object fn_7F05BBAC reads through (its result has a table at 0x3C).
class TUnk7F05BBAC {
public:
    TINT m_aUnk[0x40 / 4];
};

// The "PowerupData" symbol's object (the result of fn_7F18AF44).
class TUnk7F18AF44 {
public:
    TINT m_aUnk[0x28 / 4];
    TRef<TUnk7F18B048> m_oUnk28;
    TINT m_aUnk2C[(0x3C - 0x2C) / 4];
    TRef<TUnk7F18B0A0> m_oUnk3C;

    TUnk7F05BBAC *Unk7F05BBAC() __asm__("fn_7F05BBAC");
};

// The 0x14-byte structure fn_7F023748 fills: four floats and a word after
// them. The powerup maker sets the fourth float and the trailing word.
class TUnk7F023748 {
public:
    void Initialise() __asm__("fn_7F023748");
    TVector4 m_oVec; // 0x0
    TINT m_iUnk10;   // 0x10
};

// The 0x48-byte named animation built by fn_7F022F6C (its constructor takes
// an allocator) and filled by fn_7F02322C. ANamedAnimationSet uses its two
// pooled names at 0 and 4, its flag at 0xC and its flag at 0x44; the other
// words are still opaque. The declarations of the other functions come from
// ANamedAnimationSet's code (the anchor names are their addresses).
class TUnk7F022F6C {
public:
    TUnk7F022F6C(T2Allocator *a_pAllocator) __asm__("fn_7F022F6C");
    // fn_7F022FFC, renamed: a destructor can't carry an __asm__ name.
    ~TUnk7F022F6C();
    TBOOL Unk7F02322C(TPString8 *a_pString, TUnk7F05BBAC *a_pObj, const TUnk7F023748 &a_rVec) __asm__("fn_7F02322C"); // returns 1 on success
    // AWalkerShockwave passes its animation to this function when it is placed.
    void Unk7F0246C8(TFLOAT a_fUnk) __asm__("fn_7F0246C8");
    void Unk7F02312C() __asm__("fn_7F02312C");
    TBOOL Unk7F02338C(const PProperties *a_pProperties, TSkeleton *a_pSkeleton) __asm__("fn_7F02338C");
    // Adds the breakpoint to this named animation.
    void Unk7F0235F4(AAnimationBreakpoint *a_pBreakpoint, TString8 *a_pName) __asm__("fn_7F0235F4");

    TPString8 m_oName;               // 0x0
    TPString8 m_oExportedName;       // 0x4
    TINT16 m_iUnk8;                  // 0x8
    TINT m_iUnkC;                    // 0xC
    TINT m_aUnk10[(0x28 - 0x10) / 4];     // 0x10
    TFLOAT m_fUnk28;                     // 0x28: the animation's duration, read by APropGoddard's timer
    TINT m_aUnk2C[(0x30 - 0x2C) / 4];    // 0x2C
    // The named animations' breakpoint vector (count at +8, data at +0x10).
    struct BreakpointList {
        TINT m_aUnk00[2];
        TINT m_iCount;
        TINT m_aUnk0C;
        AAnimationBreakpointSound **m_ppBreakpoints;
    };
    BreakpointList m_oBreakpoints; // 0x30

    TINT m_iUnk44;                   // 0x44
};

// Timmy's weapon (0x10 bytes, no data of its own): the base of the other
// Timmy weapons, such as AWeaponFreezeRay. Its unit also holds the loading
// of the game's "PowerupData" symbol and the helpers that make powerups.
class ATimmyWeapon : public AWeapon {
    TDECLARE_CLASS();

public:
    virtual ~ATimmyWeapon() {}

    void *Unk7F18AF44(TPString8 *a_pString) __asm__("fn_7F18AF44");
    void Unk7F18AFC4(void *a_pObj) __asm__("fn_7F18AFC4");
    void Unk7F18AFF0(TUnk7F18AF44 *a_pData, TPString8 *a_pName, TBOOL a_bFlag) __asm__("fn_7F18AFF0");

    // AWeapon::Unk7F18B490 overridden with an empty body.
    virtual void Unk7F18B490(TBOOL a_bUnk) __asm__("fn_7F18B264");

    virtual void *Unk60() __asm__("fn_7F18B254");
    virtual void Unk64(void *a_pUnk) __asm__("fn_7F18B25C");
    virtual void Unk68() __asm__("fn_7F18B268");
    virtual TINT Unk6C() __asm__("fn_7F18B26C");
    virtual void Unk70() __asm__("fn_7F18B274");
    virtual TVector4 Unk74() __asm__("fn_7F18B278");
};

void Unk7F18ADD0(const TCHAR *a_szFile) __asm__("fn_7F18ADD0");
void Unk7F18AE60() __asm__("fn_7F18AE60");

#endif

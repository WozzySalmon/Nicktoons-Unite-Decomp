#ifndef GAME_AWEAPONPHASESHIFT_H
#define GAME_AWEAPONPHASESHIFT_H

#include "game/AWeapon.h"
#include "game/AWeaponManager.h"

// Danny's phase shift (0x2C bytes). The manager at AWeaponManager::ms_pSingleton holds the
// four players' weapon slots and their per-player state; this weapon's
// update (slot 11) drives its three timers through it. The code is in
// src/game/AWeaponPhaseShift.cpp.
//
// The virtual functions keep their parents' names (neither Toshi decomp has
// AWeapon).
class AWeaponPhaseShift : public AWeapon {
    TDECLARE_CLASS();

public:
    AWeaponPhaseShift();
    virtual ~AWeaponPhaseShift();

    // Both are inline in the original: GCC writes them after the static
    // initialiser (AWeaponPhaseShift::GetWeaponType and AWeaponPhaseShift::IsUnlocked).
    TINT GetWeaponType() { return 2; }
    TBOOL IsUnlocked() { return TFALSE; }

    void Update(TFLOAT a_fDeltaTime);
    TINT SetPhased(TINT a_iMode);
    void SetPhasedCollision(TINT a_iMode);
    void SetPhasedFist(TINT a_iMode);
    void SetHovering(TINT a_iMode);
    TBOOL HasHoveredLongEnough();
    void ResetHoverTime();
    // A stand-in for a function the original linker removed: its -1.0f is
    // the last constant in AWeaponPhaseShift.cpp's .rodata.
    static TFLOAT UnkStripped2() TSTRIPPED;

    // Stand-in: AWeaponManager.cpp's original has four zero bytes after
    // "bad_alloc" before the first weapon name (an unused inline member
    // returning "").
    const TCHAR *UnkStripped() TSTRIPPED;

    TINT m_iMode;   // 0x10: the mode
    TFLOAT m_fModeTime; // 0x14: time until the mode ends
    TFLOAT m_fDrainTime; // 0x18
    TINT m_iSecondMode;   // 0x1C: the secondary mode
    TFLOAT m_fSecondDrainTime; // 0x20
    TFLOAT m_fSecondModeTime; // 0x24: time until the secondary mode ends
    TFLOAT m_fPhaseDelay; // 0x28
};

inline const TCHAR *AWeaponPhaseShift::UnkStripped() { return ""; }

#endif

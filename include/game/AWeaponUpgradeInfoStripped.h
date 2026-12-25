#ifndef GAME_AWEAPONUPGRADEINFOSTRIPPED_H
#define GAME_AWEAPONUPGRADEINFOSTRIPPED_H

#include "toshi/Defines.h"

// The weapon-upgrade info unit's four character-name virtuals were inline
// and removed by the original linker; their strings remain in this unit's
// .rodata. Their addresses are the four functions that return them in
// game/AUpgradeLists.cpp.
class AWeaponUpgradeInfoStripped {
public:
    static const TCHAR *UnkStripped1() TSTRIPPED;
    static const TCHAR *UnkStripped2() TSTRIPPED;
    static const TCHAR *UnkStripped3() TSTRIPPED;
    static const TCHAR *UnkStripped4() TSTRIPPED;
};

inline const TCHAR *AWeaponUpgradeInfoStripped::UnkStripped1() { return "Jimmy"; }
inline const TCHAR *AWeaponUpgradeInfoStripped::UnkStripped2() { return "Danny"; }
inline const TCHAR *AWeaponUpgradeInfoStripped::UnkStripped3() { return "Timmy"; }
inline const TCHAR *AWeaponUpgradeInfoStripped::UnkStripped4() { return "Bob"; }

#endif

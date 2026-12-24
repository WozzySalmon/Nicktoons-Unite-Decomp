#ifndef GAME_AJIMMYUPGRADELIST_H
#define GAME_AJIMMYUPGRADELIST_H

#include "game/AWeaponUpgradeList.h"

// The four upgrade lists of the weapon upgrade screen, one for each character
// (each 0xCC bytes, as AWeaponUpgradeList; code in game/AUpgradeLists.cpp). Each fills
// its list with four items in Unk5 (the text id, the picture's name, the slot
// and whether the player has no upgrade yet). The classes are named after
// their constructors, and defined in the order of the original, which sets the
// order of the out-of-line inline functions and of the vtables.
// The names of the characters are in the header so the unit that makes the
// lists has them after its "bad_alloc" as the original has.

class AJimmyUpgradeList : public AWeaponUpgradeList {
public:
    AJimmyUpgradeList(TINT a_iUnk6C, TINT a_iUnk70, TINT a_iUnk5C, TINT a_iUnk60, TFLOAT a_fWidth,
                 TFLOAT a_fHeight);
    virtual TINT GetPlayerIndex();
    virtual TINT CreateItems();
    virtual const TCHAR *GetPictureName() { return "Jimmy"; }
    virtual const TWCHAR *GetTitle();
};

class ADannyUpgradeList : public AWeaponUpgradeList {
public:
    ADannyUpgradeList(TINT a_iUnk6C, TINT a_iUnk70, TINT a_iUnk5C, TINT a_iUnk60, TFLOAT a_fWidth,
                 TFLOAT a_fHeight);
    virtual TINT GetPlayerIndex();
    virtual TINT CreateItems();
    virtual const TCHAR *GetPictureName() { return "Danny"; }
    virtual const TWCHAR *GetTitle();
};

class ATimmyUpgradeList : public AWeaponUpgradeList {
public:
    ATimmyUpgradeList(TINT a_iUnk6C, TINT a_iUnk70, TINT a_iUnk5C, TINT a_iUnk60, TFLOAT a_fWidth,
                 TFLOAT a_fHeight);
    virtual TINT GetPlayerIndex();
    virtual TINT CreateItems();
    virtual const TCHAR *GetPictureName() { return "Timmy"; }
    virtual const TWCHAR *GetTitle();
};

class ABobUpgradeList : public AWeaponUpgradeList {
public:
    ABobUpgradeList(TINT a_iUnk6C, TINT a_iUnk70, TINT a_iUnk5C, TINT a_iUnk60, TFLOAT a_fWidth,
                 TFLOAT a_fHeight);
    virtual TINT GetPlayerIndex();
    virtual TINT CreateItems();
    virtual const TCHAR *GetPictureName() { return "Bob"; }
    // Removed by the linker; only its (empty) string stays in .rodata after
    // the four names.
    const TCHAR *UnkEmpty() TSTRIPPED;
    virtual const TWCHAR *GetTitle();
};

#endif

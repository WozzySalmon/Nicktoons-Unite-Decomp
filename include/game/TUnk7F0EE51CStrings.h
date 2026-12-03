#ifndef GAME_TUNK7F0EE51CSTRINGS_H
#define GAME_TUNK7F0EE51CSTRINGS_H

#include "toshi/Defines.h"
#include "toshi/TPString8.h"

// Pooled strings defined by game/Unk7F045B60.cpp's static initialiser and
// read by Vlad's code (animation names and breakpoint frame names). Grouping
// them here keeps the unit's source free of address-named externs.
class TUnk7F0EE51CStrings {
public:
    static TPString8 ms_strVlad __asm__("lbl_8019729C");             // "vlad"
    static TPString8 ms_strVladFistFire __asm__("lbl_801972AC");     // "vlad_fist_fire"
    static TPString8 ms_strVladFistChargeup __asm__("lbl_801972A8"); // "vlad_fist_chargeup"
    static TPString8 ms_strVladCluster __asm__("lbl_801972A0");      // "vlad_cluster"
    static TPString8 ms_strSummon __asm__("lbl_80197278");           // "summon"
    static TPString8 ms_strVladMissile __asm__("lbl_801972B0");      // "vlad_missile"
    static TPString8 ms_strVladShield __asm__("lbl_801972C0");       // "vlad_shield"
    static TPString8 ms_strStunnedFlinch __asm__("lbl_8019726C");    // "stunned_flinch"
    static TPString8 ms_strRecoil __asm__("lbl_801971D8");           // "recoil"
    static TPString8 ms_strPhaseIn __asm__("lbl_8019715C");          // "phasein"
    static TPString8 ms_strPhaseOut __asm__("lbl_80197160");         // "phaseout"
    static TPString8 ms_strStunnedLp __asm__("lbl_80197270");        // "stunned_lp"
    // Breakpoint frame names.
    static TPString8 ms_strBreakpoint __asm__("lbl_80196BE0");       // "Breakpoint"
    static TPString8 ms_strMode __asm__("lbl_80196CF0");             // "Mode"
    static TPString8 ms_strShoot __asm__("lbl_80197220");            // "shoot"
};

#endif

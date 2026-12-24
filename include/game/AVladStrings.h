#ifndef GAME_AVLADSTRINGS_H
#define GAME_AVLADSTRINGS_H

#include "toshi/Defines.h"
#include "toshi/TPString8.h"

// Pooled strings defined by game/APooledStrings.cpp's static initialiser and
// read by Vlad's code (animation names and breakpoint frame names). Grouping
// them here keeps the unit's source free of address-named externs.
class AVladStrings {
public:
    static TPString8 ms_strVlad __asm__("g_strVlad");             // "vlad"
    static TPString8 ms_strVladFistFire __asm__("g_strVladFistFire");     // "vlad_fist_fire"
    static TPString8 ms_strVladFistChargeup __asm__("g_strVladFistChargeup"); // "vlad_fist_chargeup"
    static TPString8 ms_strVladCluster __asm__("g_strVladCluster");      // "vlad_cluster"
    static TPString8 ms_strSummon __asm__("g_strPooledSummon");           // "summon"
    static TPString8 ms_strVladMissile __asm__("g_strVladMissile");      // "vlad_missile"
    static TPString8 ms_strVladShield __asm__("g_strVladShield");       // "vlad_shield"
    static TPString8 ms_strStunnedFlinch __asm__("g_strStunnedFlinch");    // "stunned_flinch"
    static TPString8 ms_strRecoil __asm__("g_strRecoil");           // "recoil"
    static TPString8 ms_strPhaseIn __asm__("g_strPhasein");          // "phasein"
    static TPString8 ms_strPhaseOut __asm__("g_strPhaseout");         // "phaseout"
    static TPString8 ms_strStunnedLp __asm__("g_strStunnedLp");        // "stunned_lp"
    // Breakpoint frame names.
    static TPString8 ms_strBreakpoint __asm__("g_strBreakpoint");       // "Breakpoint"
    static TPString8 ms_strMode __asm__("g_strMode");             // "Mode"
    static TPString8 ms_strShoot __asm__("g_strShoot");            // "shoot"
};

#endif

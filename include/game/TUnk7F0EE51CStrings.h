#ifndef GAME_TUNK7F0EE51CSTRINGS_H
#define GAME_TUNK7F0EE51CSTRINGS_H

#include "toshi/Defines.h"
#include "toshi/TPString8.h"

// Pooled strings defined by other units' static initialisers and read by
// Vlad's constructor, slot 133 and slot 140. Grouping them here keeps the
// unit's source free of address-named externs.
class TUnk7F0EE51CStrings {
public:
    static TPString8 ms_strName __asm__("lbl_8019729C");       // 0x8019729C
    static TPString8 ms_strFirstHand __asm__("lbl_801972AC");  // 0x801972AC
    static TPString8 ms_strSecondHand __asm__("lbl_801972A8"); // 0x801972A8
    static TPString8 ms_strTeleport __asm__("lbl_801972A0");   // 0x801972A0
    static TPString8 ms_strMove __asm__("lbl_80197278");       // 0x80197278
    static TPString8 ms_strStunned __asm__("lbl_801972B0");    // 0x801972B0
    static TPString8 ms_strCluster __asm__("lbl_801972C0");    // 0x801972C0
    static TPString8 ms_strSummon __asm__("lbl_8019726C");     // 0x8019726C
    static TPString8 ms_strFastMissileFire __asm__("lbl_801971D8");  // 0x801971D8
    static TPString8 ms_strShieldBreak __asm__("lbl_8019715C");      // 0x8019715C
    static TPString8 ms_strShieldUp __asm__("lbl_80197160");         // 0x80197160
    static TPString8 ms_strScared __asm__("lbl_80197270");           // 0x80197270
};

class TUnk7F0F05C8FrameIds {
public:
    static TINT ms_iStart __asm__("lbl_80196BE0");    // 0x80196BE0
    static TINT ms_iLoop __asm__("lbl_80196CF0");     // 0x80196CF0
    static TINT ms_iSuicide __asm__("lbl_80197220");  // 0x80197220
};

#endif

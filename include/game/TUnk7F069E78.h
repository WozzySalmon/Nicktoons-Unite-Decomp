#ifndef GAME_TUNK7F069E78_H
#define GAME_TUNK7F069E78_H

#include "toshi/Defines.h"

// The property list passed to the world entities' slot 34 (Unk7F0828CC).
// Its float getter takes the property name as a plain C string (fn_7F069C10
// compares it case-insensitively), so it is not PProperties.
class TUnk7F069E78 {
public:
    TBOOL Unk7F069E78(TFLOAT &a_rValue, const char *a_pName) const __asm__("fn_7F069E78");
    // Each writes the value of the property a_pName to a_rValue (an int and
    // a flag: AMusicTrigger reads "Music" and "PlayImmediately" with them).
    TBOOL Unk7F069E58(TINT &a_rValue, const char *a_pName) const __asm__("fn_7F069E58");
    TBOOL Unk7F069CC4(TBOOL &a_rValue, const char *a_pName) const __asm__("fn_7F069CC4");
    TBOOL Unk7F069C10(TFLOAT &a_rValue, const char *a_pName) const __asm__("fn_7F069C10");
    // Finds a string property of a_pName and writes it to a_rValue.
    TBOOL Unk7F069ED8(const char *&a_rValue, const char *a_pName) const __asm__("fn_7F069ED8");
    // Writes the value of the property a_pName to a_rValue (ATeleporterHelper
    // reads entity names with it).
    TBOOL Unk7F06A0F4(const char *&a_rValue, const char *a_pName) const __asm__("fn_7F06A0F4");
};

#endif

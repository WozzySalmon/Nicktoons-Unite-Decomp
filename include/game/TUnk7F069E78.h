#ifndef GAME_TUNK7F069E78_H
#define GAME_TUNK7F069E78_H

#include "toshi/Defines.h"

// The property list passed to the world entities' slot 34 (Unk7F0828CC).
// Its float getter takes the property name as a plain C string (fn_7F069C10
// compares it case-insensitively), so it is not PProperties.
class TUnk7F069E78 {
public:
    TBOOL Unk7F069E78(TFLOAT &a_rValue, const char *a_pName) const __asm__("fn_7F069E78");
    // Both write a TINT at the address in the first argument: AMusicTrigger
    // reads "Music" and "PlayImmediately" with them.
    TBOOL Unk7F069E58(TINT *a_pValue, const char *a_szName) const __asm__("fn_7F069E58");
    TBOOL Unk7F069CC4(TINT *a_pValue, const char *a_szName) const __asm__("fn_7F069CC4");
};

#endif

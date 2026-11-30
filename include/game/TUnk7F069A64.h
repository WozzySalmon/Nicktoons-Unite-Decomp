#ifndef GAME_TUNK7F069A64_H
#define GAME_TUNK7F069A64_H

#include "game/TUnk7F069E78.h"
#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

// The array returned by fn_7F069A64 for a type-8 property: a count at 0 and
// the property lists (TUnk7F069E78) at 4. APropShakable reads their class
// name, matrix and vector members and their "MinPickups", "MaxPickups" and
// "Target" properties.
class TUnk7F069A64List {
public:
    TUnk7F069E78 *m_pEntries; // 0x0
    TINT m_iCount;            // 0x4
};

#endif

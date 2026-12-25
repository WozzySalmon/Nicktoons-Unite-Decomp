#ifndef GAME_AENTITYPARAMLIST_H
#define GAME_AENTITYPARAMLIST_H

#include "game/AEntityParams.h"
#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

// The array returned by AEntityParams::GetList for a type-8 property: a count at 0 and
// the property lists (AEntityParams) at 4. APropShakable reads their class
// name, matrix and vector members and their "MinPickups", "MaxPickups" and
// "Target" properties.
class AEntityParamList {
public:
    AEntityParams *m_pEntries; // 0x0
    TINT m_iCount;            // 0x4
};

#endif

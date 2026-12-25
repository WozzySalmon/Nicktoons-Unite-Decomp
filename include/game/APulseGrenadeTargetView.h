#ifndef GAME_APULSEGRENADETARGETVIEW_H
#define GAME_APULSEGRENADETARGETVIEW_H

#include "game/ANTWorldEntity.h"
#include "toshi/Defines.h"

// The entity type a plankton pulse grenade can be aimed at: the grenade's
// SetUp reads its word at 0xD0 (just past ANTWorldEntity), and Unk03
// passes its TObject at +0x18 as the owner of the hit notification.
class APulseGrenadeTargetView : public ANTWorldEntity {
public:
    TINT m_iAnimatable; // 0xD0
};

#endif

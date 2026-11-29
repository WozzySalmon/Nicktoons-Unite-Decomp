#ifndef GAME_TUNK7F177094_H
#define GAME_TUNK7F177094_H

#include "game/ANTWorldEntity.h"
#include "toshi/Defines.h"

// The entity type a plankton pulse grenade can be aimed at: the grenade's
// Unk7F177094 reads its word at 0xD0 (just past ANTWorldEntity), and Unk03
// passes its TObject at +0x18 as the owner of the hit notification.
class TUnk7F177094 : public ANTWorldEntity {
public:
    TINT m_iUnkD0; // 0xD0
};

#endif

#ifndef GAME_TUNK7F0AEAF8_H
#define GAME_TUNK7F0AEAF8_H

#include "game/ANTWorldEntity.h"
#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// The object at APlayerEntity+0x44C, an entity: APropPlayerTeleport calls its
// slot 14 (Unk7F084118) through the vtable pointer at 0x14 and uses its motor
// (0x9C) and its position at 0x2D0; fn_7F0AEAF8 (ADannyBehaviour's slot 25)
// forwards to its behaviour at 0xA0. Its own class is unknown.
class TUnk7F0AEAF8 : public ANTWorldEntity {
public:
    TUINT8 m_aUnkD0[0x2D0 - 0xD0]; // 0xD0..0x2CF
    TVector4 m_vUnk2D0;            // 0x2D0
};

#endif

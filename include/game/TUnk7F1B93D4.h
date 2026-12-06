#ifndef GAME_TUNK7F1B93D4_H
#define GAME_TUNK7F1B93D4_H

#include "game/ANTWorldEntity.h"

// The selected entity at 0xC8: its translation is at 0x60 (ANTWorldEntity)
// and the next link of the escort chain is at 0xD8 (fn_7F1B9434), the
// previous one at 0xDC (ASandyBehaviourEscort's fn_7F1B7760).
class TUnk7F1B93D4 : public ANTWorldEntity {
public:
    TUINT8 m_aUnkD0[0x8];   // 0xD0
    TUnk7F1B93D4 *m_pUnkD8; // 0xD8
    TUnk7F1B93D4 *m_pUnkDC; // 0xDC
};

#endif

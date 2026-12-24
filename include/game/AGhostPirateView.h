#ifndef GAME_AGHOSTPIRATEVIEW_H
#define GAME_AGHOSTPIRATEVIEW_H

#include "game/ANTCharEntity.h"

// The entity this behaviour drives. Its own header is not written yet;
// this placeholder keeps the shared character entity's layout and adds the
// fields this unit reads beyond it. It has no vtable of its own.
class AGhostPirateView : public ANTCharEntity {
public:
    AGhostPirateView();

    TUINT8 m_aUnk2E0[0x128];         // 0x2E0..0x407
    TFLOAT m_fUnk408;                // 0x408
    TUINT8 m_aUnk40C[0x8];           // 0x40C..0x413
    TINT m_iUnk414;                  // 0x414
    TINT m_iUnk418;                  // 0x418
    TUINT8 m_aUnk41C[0x4];           // 0x41C..0x41F
    TINT m_iUnk420;                  // 0x420
};

#endif

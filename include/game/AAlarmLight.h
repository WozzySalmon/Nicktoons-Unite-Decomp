#ifndef GAME_AALARMLIGHT_H
#define GAME_AALARMLIGHT_H

#include "game/ANTWorldEntity.h"

// A world entity (0xE0 bytes, alignment 16) that pulses a screen overlay:
// Unk7F08467C switches the pulse on and off, Unk7F082B5C moves a value
// between 0.0 and 0.2 and writes it into the game state's colour index 1.
// Its code is in src/game/AAlarmLight.cpp.
class AAlarmLight : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    AAlarmLight();
    virtual ~AAlarmLight();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43

    TINT m_iUnkD0;        // 0xD0: the pulse is active
    TFLOAT m_fUnkD4;      // 0xD4: the current overlay value
    TINT m_iUnkD8;        // 0xD8: rising (1) or falling (0)
    TUINT8 m_aUnkDC[4];   // 0xDC
};

#endif

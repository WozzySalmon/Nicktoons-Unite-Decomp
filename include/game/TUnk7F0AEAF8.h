#ifndef GAME_TUNK7F0AEAF8_H
#define GAME_TUNK7F0AEAF8_H

#include "game/AAIBehaviour.h"
#include "game/TUnk7F074AB4.h"
#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// The object at APlayerEntity+0x44C. fn_7F0AEAF8 forwards its slot-25 call
// to the behaviour at 0xA0 when this pointer is non-null. APropPlayerTeleport
// calls its slot 14 (Unk7F084118) and uses its motor and position at 0x2D0.
class TUnk7F0AEAF8 {
public:
    virtual void Unk7F084118(const TVector4 &a_rcPosition);

    TUINT8 m_aUnk4[0x9C - 0x4]; // 0x4..0x9B
    TUnk7F074AB4 *m_pMotor; // 0x9C
    AAIBehaviour *m_pUnkA0;    // 0xA0
    TUINT8 m_aUnkA4[0x2D0 - 0xA4]; // 0xA4..0x2CF
    TVector4 m_vUnk2D0;        // 0x2D0
};

#endif

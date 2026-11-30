#ifndef GAME_TUNK7F17BA28HIT_H
#define GAME_TUNK7F17BA28HIT_H

#include "game/TUnk801958E8.h"
#include "toshi/TObject.h"

// The collision search's hit record has more data after its 0x14-byte
// header. Only this unit reads the object and the type word at the end.
struct TUnk7F17BA28HitNode {
    TINT m_iUnk0;
    TUnk7F0649Hit m_oHit;
    TUINT8 m_aUnk18[0x1C]; // 0x18..0x33
    TObject *m_pObj34;     // 0x34
    TUINT8 m_aUnk38[4];    // 0x38..0x3B
    TINT m_iUnk3C;         // 0x3C
};

struct TUnk7F17BA28HitList {
    TUnk7F17BA28HitNode *m_pUnk0;
};

#endif

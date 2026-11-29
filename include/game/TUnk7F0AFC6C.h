#ifndef GAME_TUNK7F0AFC6C_H
#define GAME_TUNK7F0AFC6C_H

#include "game/AAIBehaviour.h"
#include "toshi/TVector4.h"

// The player behaviour at player+0xA0 (entity+0xA0 holds the AAIBehaviour
// component: fn_7F074AB4 fills it). Its constructor is fn_7F0AFC6C.
class TUnk7F0AFC6C : public AAIBehaviour {
public:
    void Unk7F0B1B84(const TVector4 &a_rStart, const TVector4 &a_rTarget) __asm__("fn_7F0B1B84");
    void Unk7F0B1C28() __asm__("fn_7F0B1C28");

    TUINT8 m_aUnkE0[0x10]; // 0xE0..0xEF
    TINT m_iUnkF0;         // 0xF0
    TINT m_iUnkF4;         // 0xF4
};

#endif

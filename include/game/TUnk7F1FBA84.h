#ifndef GAME_TUNK7F1FBA84_H
#define GAME_TUNK7F1FBA84_H

// Placeholder for the effect object APropCrockerValve keeps at 0x38: it is
// made in game/Unk7F1FBA84.cpp, which is still the original's code. Only
// the function and member this unit reads are declared.
class TUnk7F1FBA84 {
public:
    void Unk7F1FD024() __asm__("fn_7F1FD024");

    TUINT8 m_aUnk00[0x230]; // 0x00..0x22F
    TINT m_iUnk230;         // 0x230: -1 while the effect is unused
};

#endif

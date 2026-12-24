#ifndef GAME_TUNK7F10F500_H
#define GAME_TUNK7F10F500_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// The 0x10-byte helper built by fn_7F10F500: two bounded floats and a
// mode word. Its functions are in game/ACrocker.cpp (Unk7F10AF08.cpp).
class TUnk7F10F500 {
public:
    TUnk7F10F500();
    void Update(TFLOAT a_fDeltaTime);
    void GetOffset(TVector4 &a_rOut);
    void Start();
    void Stop();

    TFLOAT m_fUnk0;
    TFLOAT m_fUnk4;
    TFLOAT m_fUnk8;
    TINT m_iUnkC;
};

#endif

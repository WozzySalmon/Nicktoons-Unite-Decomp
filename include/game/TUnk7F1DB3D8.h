#ifndef GAME_TUNK7F1DB3D8_H
#define GAME_TUNK7F1DB3D8_H

#include "toshi/Defines.h"

class TString8;
class TPString8Pool;
class TVector4;

// The 0x90-byte block the walker builds at +0x6F0. Its constructor takes
// two bone names, the pooled-string pool and three tuning floats; the
// destructor is fn_7F1DB770. fn_7F1DBDFC advances its state with a
// direction and a delta time. Only what the walker's code reads is here.
class TUnk7F1DB3D8 {
public:
    TUnk7F1DB3D8(const TString8 &a_rName1, const TString8 &a_rName2, TPString8Pool *a_pPool,
                 TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3) __asm__("fn_7F1DB3D8");
    ~TUnk7F1DB3D8();
    void Unk7F1DBDFC(const TVector4 &a_rVec, TFLOAT a_fDeltaTime) __asm__("fn_7F1DBDFC");

    TUINT8 m_aUnk00[0x7C]; // 0x00..0x7B
    TINT m_iUnk7C; // 0x7C
    TUINT8 m_aUnk80[0x10]; // 0x80..0x8F
};

#endif

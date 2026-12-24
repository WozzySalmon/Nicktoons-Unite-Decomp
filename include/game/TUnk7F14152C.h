#ifndef GAME_TUNK7F14152C_H
#define GAME_TUNK7F14152C_H

#include "toshi/TRef.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F1F6A24.h"

class TMatrix44;
class TVector4;
class AEntityParams;


// One of the three 0x34-byte electric beams of APropDoorElectric. It holds a
// counted model instance and the indexed state at +0x4. The constructor,
// destructor and the other functions below are in
// src/game/Unk7F14152C.cpp.
class TUnk7F1415D0 {
public:
    TUnk7F1415D0();
    ~TUnk7F1415D0();

    void Unk7F141738(TINT a_iIndex);
    void Unk7F141884(TMatrix44 &a_rMatrix);
    void Unk7F1418F4(TVector4 &a_rOut);
    void Unk7F141918(TVector4 &a_rVector);
    void Unk7F14193C(TFLOAT a_fUnk);
    void Unk7F141A18();
    void Unk7F141A3C();

    TRef<AModelInstance> m_oModel; // 0x0: the counted model instance
    TUnk7F1F6C94 m_oState;         // 0x4..0x33

private:
    // The unit's .rodata has an empty string after "bad_alloc" that no code
    // uses (a stripped inline).
    const TCHAR *UnkStripped() TSTRIPPED;
};

inline const TCHAR *TUnk7F1415D0::UnkStripped() { return ""; }

#endif

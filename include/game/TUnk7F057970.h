#ifndef GAME_TUNK7F057970_H
#define GAME_TUNK7F057970_H

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"

class TResource;
class TShader;
class TTRB;
class TUnk7F057970Ref;

// The sky (0x1B0 bytes) the render manager (TUnk7F055728) owns at 0x4C; its
// four texture names are "data/sky/skysunny.ppm", "skylrain.ppm",
// "skyhrain.ppm" and "skyheat.ppm". vtable at 0x1A8. The constructor is
// fn_7F057970 and the destructor fn_7F057C4C (game/Unk7F055728.cpp); the
// object is 8-aligned (its size is 0x1B0).
class TUnk7F057970 {
public:
    TUnk7F057970() __asm__("fn_7F057970");
    void Unk7F0593E4() __asm__("fn_7F0593E4");
    void Unk7F0592D4(TFLOAT a_fDeltaTime) __asm__("fn_7F0592D4");
    void Init(TINT a_iUnk) __asm__("fn_7F057E34");

    TINT m_iUnk00; // the number of resources in m_ppUnk120
    TINT m_iUnk04;
    TINT m_iUnk08;
    TINT m_iUnk0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TINT m_iUnk18;
    TINT m_iUnk1C;
    TMatrix44 m_oUnk20;  // 0x20: every element 0.0f at first
    TMatrix44 m_oUnk60;  // 0x60: a copy of 0x20
    TMatrix44 m_oUnkA0;  // 0xA0: a copy of 0x60
    TMatrix44 m_oUnkE0;  // 0xE0: a copy of 0xA0
    TResource **m_ppUnk120; // 0x120: m_iUnk00 resources, freed in the destructor
    TResource *m_pUnk124;
    TShader *m_pUnk128;
    TShader *m_apUnk12C[4];
    TUnk7F057970Ref *m_apUnk13C[4]; // reference counted (the count is at 0x18)
    TINT m_aiUnk14C[4];
    TString8 m_astrSky[4]; // 0x15C
    TINT m_iUnk18C;
    TINT m_iUnk190;
    TINT m_iUnk194;
    TINT m_iUnk198;
    TINT m_iUnk19C;
    TTRB *m_pUnk1A0;
    TINT m_iUnk1A4;
    virtual ~TUnk7F057970();
} __attribute__((aligned(8)));

#endif

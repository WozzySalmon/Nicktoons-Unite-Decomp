#ifndef TOSHI_TTEXTURE_H
#define TOSHI_TTEXTURE_H

#include "toshi/Defines.h"

// The 0x18-byte texture-list entry read by ASkinMaterialHAL's helpers.
class TUnk7F049A14Entry {
public:
    TUnk7F049A14Entry();
    void *m_pUnk00;             // 0x0: data passed to fn_80015714
    TUINT m_uiUnk04;            // 0x4: its size
    TUINT8 m_aUnk08[0x4];       // 0x8..0xB
    TUINT8 m_aUnk0C[0xA];       // 0xC..0x15
};

// Placeholder for the texture TMaterial points to. The sys material's
// PreRender uploads it and reads two of its fields to pick a blend mode.
class TTexture {
public:
    TBOOL Unk7F2B4AC8(TINT a_iUnk0, TINT a_iUnk1) __asm__("fn_7F2B4AC8");
    TBOOL Unk7F2B459C(TINT a_iUnk0, TINT a_iUnk1) __asm__("fn_7F2B459C");

    TUINT8 m_aUnk00[0xC];        // 0x0..0xB
    TUnk7F049A14Entry *m_pUnk0C;      // 0xC
    TINT m_iUnk10;               // 0x10
    TUINT8 m_aUnk14[4];          // 0x14..0x17
    TINT m_iRefCount;            // 0x18: the loading world counts the uses of its textures
    TUINT8 m_aUnk1C[0x54];       // 0x1C..0x6F
    TINT m_iUnk70;         // 0x70
    TINT m_iUnk74;         // 0x74
};

#endif

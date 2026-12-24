#ifndef TOSHI_TTEXTURE_H
#define TOSHI_TTEXTURE_H

#include "toshi/Defines.h"

// The 0x18-byte texture-list entry read by ASkinMaterialHAL's helpers.
class TUnk7F049A14Entry {
public:
    // Loads the matrix pair of each bone index in m_aUnk0C (up to ten,
    // 0xFF ends the list), then hands m_pData/m_uiSize to fn_8003E2D0.
    // Not a constructor: it does not return this.
    void LoadMatrices();
    void *m_pData;             // 0x0: data passed to fn_80015714
    TUINT m_uiSize;            // 0x4: its size
    TUINT8 m_aUnk08[0x4];       // 0x8..0xB
    TUINT8 m_aUnk0C[0xA];       // 0xC..0x15
};

// Placeholder for the texture TMaterial points to. The sys material's
// PreRender uploads it and reads two of its fields to pick a blend mode.
class TTexture {
public:
    void Bind(TINT a_iUnk0, TINT a_iUnk1) __asm__("Bind__19TTextureResourceHALii");
    void SetWrap(TUINT a_ui0, TUINT a_ui1) __asm__("SetWrap__19TTextureResourceHALUiUi");

    // Inline getters: the effects material's PreRender only matches when
    // its format tests read the fields through calls (GCC 2.95 folds
    // `a == 5 || a == 6` into a range test on a plain field, but not on
    // calls, which it inlines later). The values the materials test are GX
    // texture formats (5 RGB5A3, 6 RGBA8, 14 CMPR, 8 C4, 9 C8) and, for the
    // paletted ones, GX palette formats (0 IA8, 2 RGB5A3).
    TINT GetGXFormat() const { return m_iFormat; }
    TINT GetGXTlutFormat() const { return m_iPaletteFormat; }

    TUINT8 m_aUnk00[0xC];        // 0x0..0xB
    TUnk7F049A14Entry *m_pUnk0C;      // 0xC
    TINT m_iUnk10;               // 0x10
    TUINT8 m_aUnk14[0x5C];       // 0x14..0x6F
    TINT m_iFormat;         // 0x70: the GX texture format
    TINT m_iPaletteFormat;         // 0x74: the GX palette format
};

#endif

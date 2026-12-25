#ifndef TOSHI_TTEXTURE_H
#define TOSHI_TTEXTURE_H

#include "toshi/Defines.h"

// A part of a skinned mesh that uses at most ten bones (0x18 bytes): a
// display list and the matrices it needs.
class ASkinSubMesh {
public:
    // Loads the position and normal matrix of each bone in m_auiBones, then
    // draws the display list.
    void Render();
    void *m_pDisplayList;       // 0x0
    TUINT m_uiDisplayListSize;  // 0x4
    TUINT8 m_aUnk08[0x4];       // 0x8..0xB
    TUINT8 m_auiBones[0xA];     // 0xC..0x15: 0xFF ends the list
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
    ASkinSubMesh *m_pUnk0C;      // 0xC
    TINT m_iUnk10;               // 0x10
    TUINT8 m_aUnk14[0x5C];       // 0x14..0x6F
    TINT m_iFormat;         // 0x70: the GX texture format
    TINT m_iPaletteFormat;         // 0x74: the GX palette format
};

#endif

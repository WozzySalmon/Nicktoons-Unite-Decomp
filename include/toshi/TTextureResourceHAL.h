#ifndef TOSHI_TTEXTURERESOURCEHAL_H
#define TOSHI_TTEXTURERESOURCEHAL_H

#include "toshi/Defines.h"
#include "toshi/TMemory.h"
#include "dolphin/gx.h"

// The GameCube's texture (0xA4 bytes), which the materials point to. The
// constructor fills in its format, size, mip levels and data pointer;
// the other methods configure, fill and release the data.
class TTextureResourceHAL {
public:
    GXTexObj m_oTexObj;  // 0x0
    GXTexObj m_oTexObj2; // 0x20: the second half of a two-palette texture

    TTextureResourceHAL(TUINT a_uiFormat, TUINT a_uiPaletteFormat, TUINT a_uiWidth, TUINT a_uiHeight, TUINT a_uiFlags, TUINT a_uiNumMipLevels,
                 void *a_pData, void *a_pPalette, void *a_pPalette2);

    void Destruct(TINT a_iFlag);
    void Bind(TINT a_iMap, TINT a_ui0);
    void DestroySelf();
    void SetWrap(TUINT a_uiWrapS, TUINT a_uiWrapT);
    void SetFilter(TUINT a_uiMagFilter, TUINT a_uiMinFilter);
    void UpdateTexObj();
    TUINT GetBitsPerTexel(TINT a_uiFormat) const;
    void RoundToBlocks(TUINT *a_pW, TUINT *a_pH, TUINT a_uiType);
    void SetUpTwoTextureStages(TUINT a_ui0);
    void GenerateMips();
    void TileData();
    void TileData4();
    void TileData8();
    void TileData16();
    void TileData32();
    void *LockData();
    void LockAllMips(void *a_pOut);
    void Unlock();

    // Inline getters: the effects material's PreRender only matches when
    // its format tests read the fields through calls (GCC 2.95 folds
    // `a == 5 || a == 6` into a range test on a plain field, but not on
    // calls, which it inlines later). The values the materials test are GX
    // texture formats (5 RGB5A3, 6 RGBA8, 14 CMPR, 8 C4, 9 C8) and, for the
    // paletted ones, GX palette formats (0 IA8, 2 RGB5A3).
    TINT GetGXFormat() const { return m_iTexelFormat; }
    TINT GetGXTlutFormat() const { return m_iPaletteFormat; }

    TUINT8 *m_pData;       // 0x40
    TUINT32 m_uiFlags;     // 0x44
    GXTlutObj m_oTlutObj;  // 0x48
    GXTlutObj m_oTlutObj2; // 0x54
    TUINT32 m_uiTlutName;     // 0x60
    void *m_pPalette;        // 0x64
    void *m_pPalette2;        // 0x68
    TUINT16 m_uiNumPaletteEntries;     // 0x6C
    TUINT32 m_iTexelFormat;      // 0x70
    TUINT32 m_iPaletteFormat;      // 0x74
    TUINT32 m_uiWrapS;     // 0x78
    TUINT32 m_uiWrapT;     // 0x7C
    TUINT32 m_uiMaxAnisotropy;     // 0x80
    TUINT32 m_uiMagFilter;     // 0x84
    TUINT32 m_uiMinFilter;     // 0x88
    TFLOAT m_fMinLOD;       // 0x8C
    TFLOAT m_fMaxLOD;       // 0x90
    TFLOAT m_fLODBias;       // 0x94
    union {
        TUINT32 m_uiPackedSize;       // 0x98: the width and height packed
        struct {
            TUINT16 m_uiWidth;  // 0x98
            TUINT16 m_uiHeight; // 0x9A
        };
    };
    TUINT32 m_uiNumMipLevels;     // 0x9C
    TUINT32 m_uiSize;      // 0xA0
};

#endif

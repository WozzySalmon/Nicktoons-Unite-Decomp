#ifndef TOSHI_TTEXTURERESOURCEHAL_H
#define TOSHI_TTEXTURERESOURCEHAL_H

#include "toshi/Defines.h"
#include "toshi/TMemory.h"
#include "dolphin/gx.h"

// A texture-like 0xA4-byte object the GameCube renderer's dither tables use.
// The constructor fills in its format, size, mip levels and data pointer;
// the other methods configure, fill and release the data.
class TTextureResourceHAL {
public:
    GXTexObj m_aObj00[8]; // 0x0
    GXTexObj m_aObj20[8]; // 0x20

    TTextureResourceHAL(TUINT a_ui0, TUINT a_ui1, TUINT a_ui2, TUINT a_ui3, TUINT a_ui4, TUINT a_ui5,
                 void *a_pData, void *a_pUnk0, void *a_pUnk1);

    void Destruct(TINT a_iFlag);
    void Bind(TINT a_iUnk0, TINT a_iUnk1); // also TTexture.h
    void DestroySelf();
    void SetWrap(TUINT a_ui0, TUINT a_ui1); // also TTexture.h
    void SetFilter(TUINT a_ui0, TUINT a_ui1);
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

    TUINT8 *m_pData;       // 0x40
    TUINT32 m_uiFlags;     // 0x44
    GXTexObj m_aObj48[3];  // 0x48
    GXTexObj m_aObj54[3];  // 0x54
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
        TUINT16 m_auiSize98[2];  // 0x98: the width, 0x9A: the height
    };
    TUINT32 m_uiNumMipLevels;     // 0x9C
    TUINT32 m_uiSize;      // 0xA0
};

#endif

// Unit 0x7F2B44F8-0x7F2B5844: the renderer's dither tables: TTextureResourceHAL, an
// 0xA4-byte texture-like object, and TTextureFactoryHAL, which allocates them
// (include/toshi/TTextureResourceHAL.h).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TVertexFactoryResource.h"
#include "toshi/TVertexPoolResource.h"
#include "toshi/TGCBuffer.h"
#include "toshi/TViewport.h"
#include "toshi/TRenderGCInterface.h"
#include "toshi/TTextureResourceHAL.h"
#include "toshi/TUtil.h"
#include "toshi/TVector4.h"
#include "toshi/TVector3.h"
#include "dolphin/gx.h"

TTextureFactoryHAL *TTextureFactoryHAL::ms_pSingleton = TNULL;

void TTextureResourceHAL::Destruct(TINT a_iFlag)
{
    if (!(m_uiFlags & 0x08000000)) {
        if (m_pData)
            TFree(m_pData);
        if (m_pPalette)
            TFree(m_pPalette);
        if (m_pPalette2)
            TFree(m_pPalette2);
    }
    if (a_iFlag & 1)
        TFree(this);
}

void TTextureResourceHAL::DestroySelf()
{
    if (this)
        Destruct(3);
}

void TTextureResourceHAL::SetWrap(TUINT a_uiWrapS, TUINT a_uiWrapT)
{
    m_uiWrapS = a_uiWrapS;
    m_uiWrapT = a_uiWrapT;
    UpdateTexObj();
}

void TTextureResourceHAL::SetFilter(TUINT a_uiMagFilter, TUINT a_uiMinFilter)
{
    m_uiMagFilter = a_uiMagFilter;
    m_uiMinFilter = a_uiMinFilter;
    UpdateTexObj();
}

TTextureResourceHAL::TTextureResourceHAL(TUINT a_uiFormat, TUINT a_uiPaletteFormat, TUINT a_uiWidth, TUINT a_uiHeight, TUINT a_uiFlags, TUINT a_uiNumMipLevels,
                            void *a_pData, void *a_pPalette, void *a_pPalette2)
{
    TUINT32 uiFlags = a_uiFlags;
    m_iPaletteFormat = a_uiPaletteFormat;
    m_pData = TNULL;
    m_uiTlutName = GX_TLUT0;
    m_pPalette = TNULL;
    m_pPalette2 = TNULL;
    m_uiNumPaletteEntries = 0;
    m_iTexelFormat = a_uiFormat;
    m_uiMaxAnisotropy = GX_ANISO_1;
    m_uiWrapS = GX_REPEAT;
    m_uiWrapT = GX_REPEAT;
    if ((TUINT)(a_uiFormat - GX_TF_C4) <= GX_TF_C14X2 - GX_TF_C4)
        uiFlags |= 0x20000000;
    if (a_uiNumMipLevels != 0)
        uiFlags |= 0x10000000;
    m_uiFlags = uiFlags | 0x80000000;
    m_uiWidth = (TUINT16)a_uiWidth;
    m_uiHeight = (TUINT16)a_uiHeight;
    m_uiNumMipLevels = a_uiNumMipLevels;
    m_uiMagFilter = GX_LINEAR;
    m_uiMinFilter = a_uiNumMipLevels != 0 ? GX_LIN_MIP_NEAR : GX_LINEAR;
    m_fMinLOD = 0.0f;
    m_fMaxLOD = (TFLOAT)(a_uiNumMipLevels + 1);
    m_fLODBias = 0.0f;

    TUINT uiBytes = GetBitsPerTexel(a_uiFormat);
    TUINT uiW = a_uiWidth, uiH = a_uiHeight;
    RoundToBlocks(&uiW, &uiH, uiBytes);
    TUINT uiSize = (uiW * uiH * uiBytes) >> 3;
    {
        TUINT16 uiMipW = m_uiWidth;
        TUINT16 uiMipH = m_uiHeight;
        for (TUINT i = 0; i < a_uiNumMipLevels; i++) {
            uiMipW >>= 1;
            uiMipH >>= 1;
            uiW = uiMipW;
            uiH = uiMipH;
            RoundToBlocks(&uiW, &uiH, uiBytes);
            uiSize += (uiW * uiH * uiBytes) >> 3;
        }
    }
    m_uiSize = uiSize;
    if (a_pData == TNULL) {
        m_pData = (TUINT8 *)TMemalign(0x20, uiSize, TNULL);
    } else {
        m_pData = (TUINT8 *)a_pData;
        m_uiFlags |= 0x08000000;
        if (m_uiFlags & 0x20000000) {
            m_pPalette = a_pPalette;
            m_pPalette2 = a_pPalette2;
            switch ((TINT)m_iTexelFormat) {
                case GX_TF_C4: m_uiNumPaletteEntries = 0x10; break;
                case GX_TF_C8: m_uiNumPaletteEntries = 0x100; break;
                case GX_TF_C14X2: m_uiNumPaletteEntries = 0x4000; break;
            }
        }
        if (m_uiFlags & 4)
            GenerateMips();
        DCFlushRange(m_pData, m_uiSize);
    }
    UpdateTexObj();
}

void TTextureResourceHAL::UpdateTexObj()
{
    TUINT32 uiFlags = m_uiFlags;
    if (!(uiFlags & 0x20000000)) {
        GXInitTexObj(&m_oTexObj, m_pData, m_uiWidth, m_uiHeight, m_iTexelFormat, m_uiWrapS, m_uiWrapT,
                    (uiFlags >> 28) & 1);
    } else if (uiFlags & 0x10) {
        GXInitTlutObj(&m_oTlutObj, m_pPalette, GX_TL_IA8, m_uiNumPaletteEntries);
        GXInitTlutObj(&m_oTlutObj2, m_pPalette2, GX_TL_IA8, m_uiNumPaletteEntries);
        GXInitTexObjCI(&m_oTexObj, m_pData, m_uiWidth, m_uiHeight, GX_TF_C8, m_uiWrapS, m_uiWrapT, GX_FALSE, GX_TLUT0);
        GXInitTexObjCI(&m_oTexObj2, m_pData, m_uiWidth, m_uiHeight, GX_TF_C8, m_uiWrapS, m_uiWrapT, GX_FALSE, GX_TLUT1);
    } else {
        GXInitTexObjCI(&m_oTexObj, m_pData, m_uiWidth, m_uiHeight, m_iTexelFormat, m_uiWrapS, m_uiWrapT,
                    (uiFlags >> 28) & 1, m_uiTlutName);
        GXInitTlutObj(&m_oTlutObj, m_pPalette, m_iPaletteFormat, m_uiNumPaletteEntries);
    }
    TUINT32 uiFlags2 = m_uiFlags;
    GXInitTexObjLOD(&m_oTexObj, m_uiMinFilter, m_uiMagFilter, m_fMinLOD, m_fMaxLOD, m_fLODBias, uiFlags2 & 1, (uiFlags2 >> 1) & 1,
                m_uiMaxAnisotropy);
}

TUINT TTextureResourceHAL::GetBitsPerTexel(TINT a_uiFormat) const
{
    switch (a_uiFormat) {
        case GX_TF_I4: case GX_TF_C4: case GX_TF_CMPR: return 4;
        case GX_TF_I8: case GX_TF_IA4: case GX_TF_C8: case GX_TF_Z8: return 8;
        case GX_TF_IA8: case GX_TF_RGB565: case GX_TF_RGB5A3: case GX_TF_C14X2: case GX_TF_Z16: return 16;
        case GX_TF_RGBA8: case GX_TF_Z24X8: return 32;
        default: return 0;
    }
}

void TTextureResourceHAL::RoundToBlocks(TUINT *a_pW, TUINT *a_pH, TUINT a_uiType)
{
    switch (a_uiType) {
        case 16:
        case 32:
            *a_pW = (*a_pW + 3) & ~3;
            *a_pH = (*a_pH + 3) & ~3;
            break;
        case 8:
            *a_pW = (*a_pW + 7) & ~7;
            *a_pH = (*a_pH + 3) & ~3;
            break;
        case 4:
            *a_pW = (*a_pW + 7) & ~7;
            *a_pH = (*a_pH + 7) & ~7;
            break;
    }
}

void TTextureResourceHAL::Bind(TINT a_iMap, TINT a_ui0)
{
    GXSetNumTevStages(1);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    TUINT32 uiFlags = m_uiFlags;
    if (uiFlags & 0x20000000) {
        if (uiFlags & 0x10) {
            GXLoadTlut(&m_oTlutObj, m_uiTlutName);
            GXLoadTlut(&m_oTlutObj2, GX_TLUT1);
        } else {
            GXLoadTlut(&m_oTlutObj, m_uiTlutName);
        }
    }
    if (m_uiFlags & 0x10) {
        GXLoadTexObj(&m_oTexObj, a_iMap);
        GXLoadTexObj(&m_oTexObj2, GX_TEXMAP1);
        SetUpTwoTextureStages(a_ui0);
        return;
    }
    GXLoadTexObj(&m_oTexObj, a_iMap);
}

void TTextureResourceHAL::SetUpTwoTextureStages(TUINT a_ui0)
{
    GXColor aColor0 = {0xFF, 0xFF, 0, 0};
    GXColor aColor1 = {0, 0, 0xFF, 0xFF};
    GXSetNumTevStages(2);
    GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_ALPHA, GX_CH_ALPHA, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_BLUE, GX_CH_BLUE, GX_CH_BLUE, GX_CH_ALPHA);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP1);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP2);
    GXSetTevColor(GX_TEVREG2, aColor0);
    GXSetTevColor(GX_TEVREG1, aColor1);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C2, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C1, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_KONST, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR0A0);
    if (a_ui0 == 0) {
        GXSetNumTevStages(3);
        GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_RASC, GX_CC_CPREV, GX_CC_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_RASA, GX_CA_APREV, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    }
}

void TTextureResourceHAL::GenerateMips()
{
    TUINT16 uiW = m_uiWidth;
    TUINT16 uiH = m_uiHeight;
    TINT uiBytes = (TINT)GetBitsPerTexel(m_iTexelFormat);
    // The levels are addressed with integers, not pointers.
    TUINT32 uiSrc = (TUINT32)m_pData;
    TUINT32 uiDst = uiSrc + ((((TINT)(m_uiWidth * m_uiHeight * uiBytes) >> 3) + 0x1F) & ~0x1F);
    TINT uiLevel = 0;

    while (uiLevel < (TINT)m_uiNumMipLevels) {
        uiW >>= 1;
        uiH >>= 1;
        TINT uiDstPos = 0;
        TINT uiY = 0;
        while (uiY < m_uiHeight) {
            TINT uiX = 0;
            while (uiX < m_uiWidth) {
                TINT uiSrcPos = uiX + uiY * m_uiWidth;
                switch (uiBytes) {
                    case 32:
                        *(TUINT32 *)(uiDst + uiDstPos * 4) = *(TUINT32 *)(uiSrc + uiSrcPos * 4);
                        break;
                    case 16:
                        *(TUINT16 *)(uiDst + uiDstPos * 2) = *(TUINT16 *)(uiSrc + uiSrcPos * 2);
                        break;
                    case 8:
                        *(TUINT8 *)(uiDst + uiDstPos) = *(TUINT8 *)(uiSrc + uiSrcPos);
                        break;
                    case 4: {
                        TINT uiSrcPos2 = (uiX >> 1) + (uiY >> 1) * m_uiWidth;
                        if (uiDstPos & 1)
                            *(TUINT8 *)(uiDst + (uiDstPos >> 1)) =
                                (TUINT8)(*(TUINT8 *)(uiDst + (uiDstPos >> 1)) | ((*(TUINT8 *)(uiSrc + uiSrcPos2) & 0xF) << 4));
                        else
                            *(TUINT8 *)(uiDst + (uiDstPos >> 1)) = (TUINT8)(*(TUINT8 *)(uiSrc + uiSrcPos2) & 0xF);
                        break;
                    }
                }

                uiDstPos++;
                uiX += 1 << (uiLevel + 1);
            }
            uiY += 1 << (uiLevel + 1);
        }
        uiLevel++;
        uiDst += ((((TINT)(uiW * uiH * uiBytes) >> 3) + 0x1F) & ~0x1F);
    }
}

void TTextureResourceHAL::TileData()
{
    switch ((TINT)m_iTexelFormat) {
        case GX_TF_I4:
        case GX_TF_C4:
        case GX_TF_CMPR:
            TileData4();
            break;
        case GX_TF_I8:
        case GX_TF_IA4:
        case GX_TF_C8:
        case GX_TF_Z8:
            TileData8();
            break;
        case GX_TF_IA8:
        case GX_TF_RGB565:
        case GX_TF_RGB5A3:
        case GX_TF_C14X2:
        case GX_TF_Z16:
            TileData16();
            break;
        case GX_TF_RGBA8:
        case GX_TF_Z24X8:
            TileData32();
            break;
    }
}

void TTextureResourceHAL::TileData4()
{
    TUINT8 aLocal[0x800];
    TUINT8 *pDst = m_pData;
    TUINT uiH = m_uiHeight;
    TUINT uiW = m_uiWidth;

    for (TINT iLevel = 0; iLevel < (TINT)m_uiNumMipLevels + 1; iLevel++) {
        for (TUINT uiRow = 0; uiRow < uiH; uiRow += 8) {
            TUtil::MemCopy(aLocal, m_pData + ((uiW * uiRow) >> 1), (uiW * 8) >> 1);
            for (TUINT uiX = 0; uiX < uiW; uiX += 8) {
                TUINT8 *pSrc = (TUINT8 *)((uiX >> 1) + (TUINT)aLocal);
                for (TUINT i = 0; i < 8; i++) {
                    pDst[0] = pSrc[0];
                    pDst[1] = pSrc[1];
                    pDst[2] = pSrc[2];
                    pDst[3] = pSrc[3];
                    pSrc += (TUINT16)(uiW >> 1);
                    pDst += 4;
                }
            }
        }
        pDst = (TUINT8 *)(((TUINT)pDst + 0x1F) & ~0x1F);
        uiH >>= 1;
        uiW >>= 1;
    }
}

void TTextureResourceHAL::TileData8()
{
    TUINT8 aLocal[0x2000];
    TUINT8 *pSrc = m_pData;
    TUINT8 *pDst = pSrc;
    TUINT uiH = m_uiHeight;
    TUINT uiW = m_uiWidth;

    for (TINT iLevel = 0; iLevel < (TINT)m_uiNumMipLevels + 1; iLevel++) {
        for (TUINT uiRow = 0; uiRow < uiH; uiRow += 4) {
            TUtil::MemCopy(aLocal, pSrc + uiW * uiRow, uiW * 4);
            for (TUINT uiX = 0; uiX < uiW; uiX += 8) {
                for (TINT i = 0; i < 4; i++) {
                    // Row i of the 8x4 block. Indexed from aLocal each row
                    // (the loop pass makes the walking pointer and sets it
                    // up after the uiX + 8 the global CSE hoists, which
                    // decides their order).
                    TUINT8 *pLine = &aLocal[i * uiW + uiX];
                    pDst[0] = pLine[0];
                    pDst[1] = pLine[1];
                    pDst[2] = pLine[2];
                    pDst[3] = pLine[3];
                    pDst[4] = pLine[4];
                    pDst[5] = pLine[5];
                    pDst[6] = pLine[6];
                    pDst[7] = pLine[7];
                    pDst += 8;
                }
            }
        }
        pDst = (TUINT8 *)(((TUINT)pDst + 0x1F) & ~0x1F);
        uiH >>= 1;
        uiW >>= 1;
        pSrc = pDst;
    }
}

// Declared C style at the top: the order of the declarations gives the
// pseudo registers' order, and with it which saved registers the halved
// sizes and the destination get.
void TTextureResourceHAL::TileData16()
{
    TINT iLevel;
    TUINT uiRow;
    TUINT uiX;
    TINT i;
    TUINT16 aLocal[0x1000];
    TUINT8 *pSrc = m_pData;
    TUINT16 *pDst = (TUINT16 *)pSrc;
    TUINT16 *pLine;
    TUINT uiH = m_uiHeight;
    TUINT uiW = m_uiWidth;

    for (iLevel = 0; iLevel < (TINT)m_uiNumMipLevels + 1; iLevel++) {
        for (uiRow = 0; uiRow < uiH; uiRow += 4) {
            TUtil::MemCopy(aLocal, pSrc + uiW * uiRow * 2, uiW * 8);
            for (uiX = 0; uiX < uiW; uiX += 4) {
                for (i = 0; i < 4; i++) {
                    pLine = &aLocal[i * uiW + uiX];
                    pDst[0] = pLine[0];
                    pDst[1] = pLine[1];
                    pDst[2] = pLine[2];
                    pDst[3] = pLine[3];
                    pDst += 4;
                }
            }
        }
        pDst = (TUINT16 *)(((TUINT)pDst + 0x1F) & ~0x1F);
        uiH >>= 1;
        uiW >>= 1;
        pSrc = (TUINT8 *)pDst;
    }
}

void TTextureResourceHAL::TileData32()
{
    TUINT16 aLocal[0x2000];
    TUINT8 *pSrc = m_pData;
    TUINT16 *pDst = (TUINT16 *)pSrc;
    TUINT uiH = m_uiHeight;
    TUINT uiW = m_uiWidth;

    for (TINT iLevel = 0; iLevel < (TINT)m_uiNumMipLevels + 1; iLevel++) {
        for (TUINT uiRow = 0; uiRow < uiH; uiRow += 4) {
            TUtil::MemCopy(aLocal, pSrc + uiW * uiRow * 4, uiW * 0x10);
            for (TUINT uiX = 0; uiX < uiW; uiX += 4) {
                TUINT16 *pLine = (TUINT16 *)((uiX << 2) + (TUINT)aLocal);
                for (TINT i = 0; i < 4; i++) {
                    pDst[0] = pLine[0];
                    pDst[1] = pLine[2];
                    pDst[2] = pLine[4];
                    pDst[3] = pLine[6];
                    pDst[0x10] = pLine[1];
                    pDst[0x11] = pLine[3];
                    pDst[0x12] = pLine[5];
                    pDst[0x13] = pLine[7];
                    pLine += uiW * 2;
                    pDst += 4;
                }
                pDst += 0x10;
            }
        }
        pDst = (TUINT16 *)(((TUINT)pDst + 0x1F) & ~0x1F);
        uiH >>= 1;
        uiW >>= 1;
        pSrc = (TUINT8 *)pDst;
    }
}

void *TTextureResourceHAL::LockData()
{
    DCInvalidateRange(m_pData, m_uiSize);
    m_uiFlags = (m_uiFlags | 0x40000000) & 0x7FFFFFFF;
    return m_pData;
}

void TTextureResourceHAL::LockAllMips(void *a_pOut)
{
    TUINT32 *pOut = (TUINT32 *)a_pOut;
    TINT iBytes = (TINT)GetBitsPerTexel(m_iTexelFormat);
    pOut[0] = (TUINT32)LockData();
    pOut[1] = m_uiNumMipLevels;
    for (TUINT i = m_uiNumMipLevels; i <= 5; i++)
        pOut[i + 2] = 0;
    TUINT32 uiPtr = pOut[0] + (((TINT)(m_uiWidth * m_uiHeight * iBytes) >> 3) + 0x1F & ~0x1F);
    TUINT16 uiW = m_uiWidth;
    TUINT16 uiH = m_uiHeight;
    for (TINT i = 0; i < (TINT)m_uiNumMipLevels; i++) {
        uiW >>= 1;
        uiH >>= 1;
        pOut[i + 2] = uiPtr;
        uiPtr += (((TINT)(uiW * uiH * iBytes) >> 3) + 0x1F) & ~0x1F;
    }
}

void TTextureResourceHAL::Unlock()
{
    m_uiFlags = (m_uiFlags & 0xBFFFFFFF) | 0x80000000;
    if (m_uiFlags & 4)
        GenerateMips();
    if (!(m_uiFlags & 8))
        TileData();
    DCFlushRange(m_pData, m_uiSize);
}

TTextureFactoryHAL::TTextureFactoryHAL()
{
    TTextureFactoryHAL::ms_pSingleton = this;
    m_pUnk04 = CreateTexture(GX_TF_RGB565, GX_TL_RGB565, 8, 8, 0, 0, TNULL, TNULL, TNULL);
    m_pDefaultTexture = CreateTexture(GX_TF_RGB565, GX_TL_RGB565, 8, 8, 0, 0, TNULL, TNULL, TNULL);
    TUINT16 *p0 = (TUINT16 *)m_pUnk04->LockData();
    TUINT16 *p1 = (TUINT16 *)m_pDefaultTexture->LockData();
    TUINT16 uiColor0 = 0xFFFF;
    TUINT16 uiColor1 = 0xF81F;
    TUINT16 uiColor2 = 0x4008;
    for (TINT i = 0; i < 8; i++) {
        for (TUINT j = 0; j < 8; j++) {
            *p0 = uiColor0;
            if ((i & 1) != (j & 1))
                *p1 = uiColor1;
            else
                *p1 = uiColor2;
            p0++;
            p1++;
        }
    }
    m_pUnk04->Unlock();
    m_pDefaultTexture->Unlock();
    m_pDefaultTexture->SetFilter(GX_NEAR, GX_NEAR);
    m_pUnk04->SetFilter(GX_NEAR, GX_NEAR);
}

void TTextureFactoryHAL::Destruct(TINT a_iFlag)
{
    TTextureFactoryHAL::ms_pSingleton = TNULL;
    if (a_iFlag & 1)
        TFree(this);
}

TTextureResourceHAL *TTextureFactoryHAL::CreateTexture(TUINT a_uiFormat, TUINT a_uiPaletteFormat, TUINT a_uiWidth, TUINT a_uiHeight, TUINT a_uiFlags,
                                          TUINT a_uiNumMipLevels, void *a_pData, void *a_pPalette, void *a_pPalette2)
{
    return new TTextureResourceHAL(a_uiFormat, a_uiPaletteFormat, a_uiWidth, a_uiHeight, a_uiFlags, a_uiNumMipLevels, a_pData, a_pPalette, a_pPalette2);
}

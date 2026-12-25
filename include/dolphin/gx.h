#ifndef DOLPHIN_GX_H
#define DOLPHIN_GX_H

#include "toshi/TMatrix44.h"

class TTextureResourceHAL;

// The part of Nintendo's GX library the game uses. The library stays the
// original's code in main.dol; its functions are named from the graphics
// registers each one writes. The enumerated arguments are plain integers here.

struct GXColor {
    TUINT8 r, g, b, a;
};

// A texture's registers (0x20 bytes) and a palette's (0xC).
struct GXTexObj {
    TUINT32 m_auiRegs[8];
};
struct GXTlutObj {
    TUINT32 m_auiRegs[3];
};

struct GXLightObj {
    TUINT32 m_auiRegs[0x10];
};

// A 3x4 matrix (GX's Mtx).
struct TGXMatrix {
    TFLOAT m_af[3][4];
};

// The GX FIFO is a memory-mapped register at 0xCC008000: every store sends
// one word to the graphics processor, so its data has to be volatile. The game
// reaches it through a symbol, not a constant address: only then does GCC know
// that a store to it can't change the stack, which decides the instruction
// order in TViewport::BeginSKU. Nintendo's headers call it GXWGFifo and leave
// the address to the linker; `.set` gives it to the assembler instead, so our
// objects hold the plain address (lis 0xcc01, store -0x8000), like the original.
// Of unknown length, since ProDG reaches objects of up to 8 bytes through r13.
union GXFIFOData {
    TFLOAT m_fValue;
    TUINT32 m_uiValue;
};

asm(".set GXWGFifo, 0xCC008000");
extern volatile GXFIFOData GXWGFifo[];

static inline void GXPosition3f32(const TFLOAT a_fX, const TFLOAT a_fY, const TFLOAT a_fZ)
{
    GXWGFifo[0].m_fValue = a_fX;
    GXWGFifo[0].m_fValue = a_fY;
    GXWGFifo[0].m_fValue = a_fZ;
}

static inline void GXColor1u32(const TUINT32 a_uiColour)
{
    GXWGFifo[0].m_uiValue = a_uiColour;
}

static inline void GXTexCoord2f32(const TFLOAT a_fS, const TFLOAT a_fT)
{
    GXWGFifo[0].m_fValue = a_fS;
    GXWGFifo[0].m_fValue = a_fT;
}

// The renderer's copy of a TMatrix44 as a 3x4 matrix (toshi/TRenderGCInterface.cpp).
void MakeGXMatrix(TGXMatrix *a_pOut, const TMatrix44 *a_pMatrix);
void Bind(void *a_pTexture, TINT a_iUnk1, TINT a_iUnk2);
// Nintendo's video mode description (GXRenderModeObj), with only the
// sizes the game reads.
struct GXRenderModeObj {
    TUINT32 viTVmode;    // 0x0
    TUINT16 fbWidth;     // 0x4
    TUINT16 efbHeight;   // 0x6
    TUINT16 xfbHeight;   // 0x8
    TUINT8 m_aUnkA[0x36]; // 0xA
};

extern "C" {
// Vertices.
void GXSetVtxDesc(TINT a_iAttribute, TINT a_iType);
void GXClearVtxDesc();
void GXSetVtxAttrFmt(TINT a_iFormat, TINT a_iAttribute, TINT a_iCount, TINT a_iType, TINT a_iFraction);
void GXSetArray(TINT a_iAttribute, const void *a_pBase, TINT a_iStride);
void GXInvalidateVtxCache();
void GXSetTexCoordGen2(TINT a_iTexCoord, TINT a_iFunction, TINT a_iSource, TINT a_iMatrix, TINT a_iNormalise,
                       TINT a_iPostMatrix);
void GXSetNumTexGens(TINT a_iCount);
void GXBegin(TINT a_iPrimitive, TINT a_iFormat, TINT a_iNumVertices);
void GXCallDisplayList(void *a_pList, TUINT a_uiSize);
void GXSetCullMode(TINT a_iMode);

// The command stream.
void GXFlush();
void GXAbortFrame();
void GXDrawDone();
void GXPixModeSync();
void GXTexModeSync();

// Copies out of the frame buffer.
void GXSetTexCopySrc(TUINT16 a_uiLeft, TUINT16 a_uiTop, TUINT16 a_uiWidth, TUINT16 a_uiHeight);
void GXSetTexCopyDst(TUINT16 a_uiWidth, TUINT16 a_uiHeight, TINT a_iFormat, TINT a_iMipMap);
void GXSetCopyClear(GXColor a_oColour, TUINT32 a_uiZ);
void GXCopyTex(void *a_pDest, TINT a_iClear);

// Lighting and colour channels.
void GXInitLightPos(GXLightObj *a_pLight, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ);
void GXInitLightColor(GXLightObj *a_pLight, GXColor a_oColour);
void GXLoadLightObjImm(GXLightObj *a_pLight, TINT a_iLight);
void GXSetNumChans(TINT a_iCount);
void GXSetChanCtrl(TINT a_iChannel, TINT a_iEnable, TINT a_iAmbientSource, TINT a_iMaterialSource, TINT a_iLightMask,
                   TINT a_iDiffuse, TINT a_iAttenuation);
void GXSetChanAmbColor(TINT a_iChannel, GXColor a_oColour);
void GXSetChanMatColor(TINT a_iChannel, GXColor a_oColour);

// Textures and palettes.
void GXInitTexObj(GXTexObj *a_pTexture, void *a_pImage, TUINT16 a_uiWidth, TUINT16 a_uiHeight, TUINT a_uiFormat,
                  TUINT a_uiWrapS, TUINT a_uiWrapT, TUINT a_uiMipMap);
void GXInitTexObjCI(GXTexObj *a_pTexture, void *a_pImage, TUINT16 a_uiWidth, TUINT16 a_uiHeight, TUINT a_uiFormat,
                    TUINT a_uiWrapS, TUINT a_uiWrapT, TUINT a_uiMipMap, TUINT a_uiTlut);
void GXInitTexObjLOD(GXTexObj *a_pTexture, TUINT a_uiMinFilter, TUINT a_uiMagFilter, TFLOAT a_fMinLOD, TFLOAT a_fMaxLOD,
                     TFLOAT a_fLODBias, TUINT a_uiBiasClamp, TUINT a_uiEdgeLOD, TUINT a_uiMaxAnisotropy);
void GXLoadTexObj(GXTexObj *a_pTexture, TUINT a_uiMap);
void GXLoadTexObjPreLoaded(GXTexObj *a_pTexture, void *a_pRegion, TUINT a_uiMap);
void GXPreLoadEntireTexture(GXTexObj *a_pTexture, void *a_pRegion);
void GXInitTlutObj(GXTlutObj *a_pPalette, void *a_pData, TUINT a_uiFormat, TUINT16 a_uiNumEntries);
void GXLoadTlut(GXTlutObj *a_pPalette, TUINT a_uiTlut);
void GXInitTexCacheRegion(void *a_pRegion, TINT a_iIs32BitMipMap, TINT a_iEvenAddress, TINT a_iEvenSize,
                          TINT a_iOddAddress, TINT a_iOddSize);
void GXInitTexPreLoadRegion(void *a_pRegion, TINT a_iEvenAddress, TINT a_iEvenSize, TINT a_iOddAddress,
                            TINT a_iOddSize);
void GXInvalidateTexRegion(void *a_pRegion);
void *GXSetTexRegionCallback(void *a_pCallback);

// The texture environment (how each stage mixes colours).
void GXSetNumTevStages(TINT a_iCount);
void GXSetTevOrder(TINT a_iStage, TINT a_iTexCoord, TINT a_iMap, TINT a_iColour);
void GXSetTevOp(TINT a_iStage, TINT a_iMode);
void GXSetTevColorIn(TINT a_iStage, TINT a_iA, TINT a_iB, TINT a_iC, TINT a_iD);
void GXSetTevAlphaIn(TINT a_iStage, TINT a_iA, TINT a_iB, TINT a_iC, TINT a_iD);
void GXSetTevColorOp(TINT a_iStage, TINT a_iOp, TINT a_iBias, TINT a_iScale, TINT a_iClamp, TINT a_iOutput);
void GXSetTevAlphaOp(TINT a_iStage, TINT a_iOp, TINT a_iBias, TINT a_iScale, TINT a_iClamp, TINT a_iOutput);
void GXSetTevColor(TINT a_iRegister, GXColor a_oColour);
void GXSetTevSwapMode(TUINT a_uiStage, TUINT a_uiRasterTable, TUINT a_uiTextureTable);
void GXSetTevSwapModeTable(TUINT a_uiTable, TUINT a_uiRed, TUINT a_uiGreen, TUINT a_uiBlue, TUINT a_uiAlpha);

// Pixels.
void GXSetAlphaCompare(TINT a_iCompare0, TINT a_iReference0, TINT a_iOp, TINT a_iCompare1, TINT a_iReference1);
void GXSetBlendMode(TINT a_iType, TINT a_iSource, TINT a_iDest, TINT a_iLogicOp);
void GXSetColorUpdate(TINT a_iEnable);
void GXSetAlphaUpdate(TINT a_iEnable);
void GXSetDstAlpha(TINT a_iEnable, TINT a_iAlpha);
void GXSetZMode(TINT a_iCompare, TINT a_iFunction, TINT a_iUpdate);
void GXSetZCompLoc(TINT a_iBeforeTexture);
void GXSetFog(TINT a_iType, TFLOAT a_fStartZ, TFLOAT a_fEndZ, TFLOAT a_fNearZ, TFLOAT a_fFarZ, GXColor a_oColour);
void GXSetFogRangeAdj(TINT a_iEnable, TINT a_iCentre, const void *a_pTable);

// Matrices and the viewport.
void GXSetProjection(const void *a_pMatrix, TUINT a_uiType);
void GXSetProjectionv(const TFLOAT *a_pProjection);
void GXGetProjectionv(TFLOAT *a_pProjection);
void GXLoadPosMtxImm(const TGXMatrix *a_pMatrix, TINT a_iIndex);
void GXLoadNrmMtxImm(const TGXMatrix *a_pMatrix, TINT a_iIndex);
void GXLoadTexMtxImm(const TFLOAT *a_pMatrix, TINT a_iIndex, TINT a_iType);
void GXSetCurrentMtx(TINT a_iIndex);
void GXSetViewport(TFLOAT a_fLeft, TFLOAT a_fTop, TFLOAT a_fWidth, TFLOAT a_fHeight, TFLOAT a_fNearZ, TFLOAT a_fFarZ);
void GXSetScissor(TINT a_iLeft, TINT a_iTop, TINT a_iWidth, TINT a_iHeight);
void GXSetClipMode(TINT a_iMode);

// The data cache (Nintendo's OS library).
void DCInvalidateRange(void *a_pData, TUINT a_uiSize);
void DCFlushRange(void *a_pData, TUINT a_uiSize);
void DCStoreRange(void *a_pData, TUINT a_uiSize);
}

// The colour calls again, for the callers whose code passes the address of
// a colour (by value, the compiler copies it to the stack first).
void GXInitLightColor(GXLightObj *a_pLight, const void *a_pColour) __asm__("GXInitLightColor");
void GXSetChanAmbColor(TINT a_iChannel, const void *a_pColour) __asm__("GXSetChanAmbColor");
void GXSetChanMatColor(TINT a_iChannel, const void *a_pColour) __asm__("GXSetChanMatColor");
void GXSetTevColor(TINT a_iRegister, const void *a_pColour) __asm__("GXSetTevColor");

#endif

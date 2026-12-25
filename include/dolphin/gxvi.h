#ifndef DOLPHIN_GXVI_H
#define DOLPHIN_GXVI_H

// GX (drawing) and VI (the TV picture) as the game's C files use them. C++ files
// only get the types; their declarations of the functions are in dolphin/gx.h.

#include "dolphin/types.h"

typedef f32 Mtx[3][4];
typedef f32 Mtx44[4][4];

typedef struct _GXRenderModeObj {
    u32 viTVmode;             // 0x0
    u16 fbWidth;              // 0x4
    u16 efbHeight;            // 0x6
    u16 xfbHeight;            // 0x8
    u16 viXOrigin;            // 0xA
    u16 viYOrigin;            // 0xC
    u16 viWidth;              // 0xE
    u16 viHeight;             // 0x10
    u32 xFBmode;              // 0x14
    u8 field_rendering;       // 0x18
    u8 aa;                    // 0x19
    u8 sample_pattern[12][2]; // 0x1A
    u8 vfilter[7];            // 0x32
} GXRenderModeObj;

#ifndef __cplusplus
#include "dolphin/dolphin.h"

typedef struct _GXColor {
    u8 r, g, b, a;
} GXColor;
typedef struct _GXTexObj {
    u32 dummy[8];
} GXTexObj;

// The graphics FIFO, a hardware register: volatile, and reached through a symbol
// (dolphin/gx.h says why).
typedef union {
    u8 u8;
    u16 u16;
    u32 u32;
    s16 s16;
    f32 f32;
} PPCWGPipe;
asm(".set GXWGFifo, 0xCC008000");
extern volatile PPCWGPipe GXWGFifo[];

#define GX_TRUE 1
#define GX_FALSE 0
#define GX_MAX_Z24 0x00FFFFFF
#define GX_LEQUAL 3
#define GX_ALWAYS 7
#define GX_ORTHOGRAPHIC 1
#define GX_PNMTX0 0
#define GX_TEXMTX0 30
#define GX_IDENTITY 60
#define GX_PTIDENTITY 125
#define GX_MTX2x4 1
#define GX_TEVSTAGE0 0
#define GX_REPLACE 3
#define GX_TEXCOORD0 0
#define GX_TEXMAP0 0
#define GX_COLOR_NULL 0xFF
#define GX_BM_BLEND 1
#define GX_BL_ZERO 0
#define GX_BL_ONE 1
#define GX_LO_CLEAR 0
#define GX_LO_AND 1
#define GX_CULL_NONE 0
#define GX_PF_RGBA6_Z24 1
#define GX_PF_RGB565_Z16 2
#define GX_ZC_LINEAR 0
#define GX_GM_1_0 0
#define GX_VTXFMT0 0
#define GX_VA_POS 9
#define GX_VA_TEX0 13
#define GX_DIRECT 1
#define GX_POS_XYZ 1
#define GX_TEX_ST 1
#define GX_S16 3
#define GX_QUADS 0x80
#define GX_CLAMP 0
#define GX_LINEAR 1
#define GX_ANISO_1 0
#define GX_TG_MTX2x4 1
#define GX_TG_TEX0 4

#define VI_NTSC 0
#define VI_PAL 1
#define VI_MPAL 2
#define VI_EURGB60 5
#define VI_NON_INTERLACE 1
#define VI_DISPLAY_PIX_SZ 2
#define VIPadFrameBufferWidth(width) ((u16)(((u16)(width) + 15) & ~15))

extern GXRenderModeObj GXNtsc480IntDf;
extern GXRenderModeObj GXPal528IntDf;
extern GXRenderModeObj GXMpal480IntDf;
extern GXRenderModeObj GXEurgb60Hz480IntDf;

void VIConfigure(const GXRenderModeObj *pMode);
void VIInit(void);
void VIFlush(void);
void VIWaitForRetrace(void);
void VISetNextFrameBuffer(void *pFrameBuffer);
void VISetBlack(BOOL bBlack);
u32 VIGetNextField(void);
u32 VIGetTvFormat(void);

void *GXInit(void *pBase, u32 uiSize);
void GXAdjustForOverscan(GXRenderModeObj *pIn, GXRenderModeObj *pOut, u16 uiHorizontal, u16 uiVertical);
void GXDrawDone(void);
void GXCopyDisp(void *pDest, u8 bClear);
void GXSetCopyClear(GXColor oColour, u32 uiZ);
void GXSetDispCopySrc(u16 uiLeft, u16 uiTop, u16 uiWidth, u16 uiHeight);
void GXSetDispCopyDst(u16 uiWidth, u16 uiHeight);
void GXSetDispCopyGamma(int eGamma);
f32 GXGetYScaleFactor(u16 uiEfbHeight, u16 uiXfbHeight);
u32 GXSetDispCopyYScale(f32 fScale);
void GXSetCopyFilter(u8 bAA, u8 aSamplePattern[12][2], u8 bVFilter, u8 aVFilter[7]);
void GXSetPixelFmt(int ePixelFormat, int eZFormat);
void GXSetViewport(f32 fLeft, f32 fTop, f32 fWidth, f32 fHeight, f32 fNear, f32 fFar);
void GXSetViewportJitter(f32 fLeft, f32 fTop, f32 fWidth, f32 fHeight, f32 fNear, f32 fFar, u32 uiField);
void GXSetScissor(u32 uiLeft, u32 uiTop, u32 uiWidth, u32 uiHeight);
void GXGetScissor(u32 *pLeft, u32 *pTop, u32 *pWidth, u32 *pHeight);
void GXSetProjection(Mtx44 mProjection, int eType);
void GXLoadPosMtxImm(Mtx mMatrix, u32 uiId);
void GXLoadTexMtxImm(Mtx mMatrix, u32 uiId, int eType);
void GXSetCurrentMtx(u32 uiId);
void GXSetCullMode(int eMode);
void GXGetCullMode(int *pMode);
void GXSetZMode(u8 bCompare, int eFunction, u8 bUpdate);
void GXSetColorUpdate(u8 bUpdate);
void GXSetBlendMode(int eType, int eSrcFactor, int eDstFactor, int eOp);
void GXSetNumChans(u8 uiChannels);
void GXSetNumTevStages(u8 uiStages);
void GXSetTevOp(int eStage, int eMode);
void GXSetTevOrder(int eStage, int eCoord, int eMap, int eColour);
void GXSetNumTexGens(u8 uiTexGens);
void GXSetTexCoordGen2(int eCoord, int eFunction, int eSource, u32 uiMatrix, u8 bNormalise, u32 uiPostMatrix);
#define GXSetTexCoordGen(coord, func, src, mtx) GXSetTexCoordGen2((coord), (func), (src), (mtx), GX_FALSE, GX_PTIDENTITY)
void GXClearVtxDesc(void);
void GXSetVtxDesc(int eAttribute, int eType);
void GXSetVtxAttrFmt(int eFormat, int eAttribute, int eCount, int eType, u8 uiFraction);
void GXBegin(int eType, int eFormat, u16 uiVertices);
void GXInvalidateVtxCache(void);
void GXInvalidateTexAll(void);
void GXInitTexObj(GXTexObj *pTexture, void *pImage, u16 uiWidth, u16 uiHeight, int eFormat, int eWrapS, int eWrapT, u8 bMipmap);
void GXInitTexObjLOD(GXTexObj *pTexture, int eMinFilter, int eMagFilter, f32 fMinLOD, f32 fMaxLOD, f32 fLODBias, u8 bBiasClamp, u8 bEdgeLOD,
                     int eMaxAniso);
void GXLoadTexObj(GXTexObj *pTexture, int eMap);

void C_MTXOrtho(Mtx44 mOut, f32 fTop, f32 fBottom, f32 fLeft, f32 fRight, f32 fNear, f32 fFar);
void PSMTXIdentity(Mtx mOut);
void PSMTXScale(Mtx mOut, f32 fX, f32 fY, f32 fZ);
#define MTXOrtho C_MTXOrtho
#define MTXIdentity PSMTXIdentity
#define MTXScale PSMTXScale

static inline void GXPosition3s16(const s16 x, const s16 y, const s16 z)
{
    GXWGFifo[0].s16 = x;
    GXWGFifo[0].s16 = y;
    GXWGFifo[0].s16 = z;
}

static inline void GXTexCoord2s16(const s16 s, const s16 t)
{
    GXWGFifo[0].s16 = s;
    GXWGFifo[0].s16 = t;
}

static inline void GXEnd(void) {}
#endif

#endif

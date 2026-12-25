/* Unit 0x80041D90-0x80042480 (main.dol): the GameCube's picture (the original's
 * name is in its OSPanic call). It is Nintendo's demo library, DEMOInit.c, with
 * TGFX for DEMO, and three functions for the text of the disc error screen. */

#include "toshi/TGFX_GC.h"

#define TGFX_FIFO_SIZE 0x40000

/* What TGFXBeginText changes. */
typedef struct TGFXSavedState {
    int m_eCullMode;
    u32 m_uiLeft;
    u32 m_uiTop;
    u32 m_uiWidth;
    u32 m_uiHeight;
} TGFXSavedState;

TGFXState g_oVideoState;
static TGFXSavedState s_oSaved;
static OSThread *s_pMainThread; /* nothing reads it */

static void TGFXInitRenderMode(void);
static void TGFXInitMem(void);
static void TGFXInitFifo(void);
static void TGFXInitGX(void);
static void TGFXInitVI(void);

void TGFXInit(void)
{
    TGFXInitRenderMode();
    TGFXInitMem();
    VIConfigure(&g_oVideoState.m_oMode);
    TGFXInitFifo();
    g_oVideoState.m_pFifo = GXInit(g_oVideoState.m_pFifoBuffer, TGFX_FIFO_SIZE);
    TGFXInitGX();
    TGFXInitVI();
    g_oVideoState.m_bFirstFrame = TRUE;
    s_pMainThread = OSGetCurrentThread();
}

void TGFXBeforeRender(void)
{
    if (g_oVideoState.m_oMode.field_rendering)
        GXSetViewportJitter(0.0f, 0.0f, g_oVideoState.m_oMode.fbWidth, g_oVideoState.m_oMode.efbHeight, 0.0f, 1.0f, VIGetNextField());
    else
        GXSetViewport(0.0f, 0.0f, g_oVideoState.m_oMode.fbWidth, g_oVideoState.m_oMode.efbHeight, 0.0f, 1.0f);

    GXInvalidateVtxCache();
    GXInvalidateTexAll();
}

void TGFXDoneRender(void)
{
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXCopyDisp(g_oVideoState.m_pFrameBuffer, GX_TRUE);
    GXDrawDone();
    TGFXSwapBuffers();
}

void TGFXBeginText(void)
{
    Mtx44 mProjection;
    Mtx mView;
    GXColor oClear = { 0, 0, 0, 0 };

    GXSetCopyClear(oClear, GX_MAX_Z24);
    GXCopyDisp(g_oVideoState.m_pFrameBuffer, GX_TRUE);

    MTXOrtho(mProjection, 0.0f, g_oVideoState.m_oMode.efbHeight, 0.0f, g_oVideoState.m_oMode.fbWidth, 0.0f, -100.0f);
    GXSetProjection(mProjection, GX_ORTHOGRAPHIC);
    MTXIdentity(mView);
    GXLoadPosMtxImm(mView, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);

    GXGetCullMode(&s_oSaved.m_eCullMode);
    GXSetCullMode(GX_CULL_NONE);
    GXGetScissor(&s_oSaved.m_uiLeft, &s_oSaved.m_uiTop, &s_oSaved.m_uiWidth, &s_oSaved.m_uiHeight);
    GXSetScissor(0, 0, g_oVideoState.m_oMode.fbWidth, g_oVideoState.m_oMode.efbHeight);
}

void TGFXEndText(void)
{
    GXSetCullMode(s_oSaved.m_eCullMode);
    GXSetScissor(s_oSaved.m_uiLeft, s_oSaved.m_uiTop, s_oSaved.m_uiWidth, s_oSaved.m_uiHeight);
}

void TGFXDrawDone(void)
{
    GXDrawDone();
}

static void TGFXInitRenderMode(void)
{
    GXRenderModeObj *pMode = NULL;
    u16 uiOverscan = 16;

    switch (VIGetTvFormat()) {
    case VI_NTSC:
        pMode = &GXNtsc480IntDf;
        break;
    case VI_PAL:
        pMode = &GXPal528IntDf;
        uiOverscan = 8;
        break;
    case VI_EURGB60:
        pMode = &GXEurgb60Hz480IntDf;
        break;
    case VI_MPAL:
        pMode = &GXMpal480IntDf;
        break;
    default:
        OSPanic("Z:/Toshi/Source/TRender/TGFX_GC.c", 240, "TGFXInit: invalid TV format\n");
        break;
    }
    GXAdjustForOverscan(pMode, &g_oVideoState.m_oMode, 0, uiOverscan);
}

static void TGFXInitMem(void)
{
    void *pArenaLo = OSGetArenaLo();
    u32 uiSize = VIPadFrameBufferWidth(g_oVideoState.m_oMode.fbWidth) * g_oVideoState.m_oMode.xfbHeight * (u32)VI_DISPLAY_PIX_SZ;

    g_oVideoState.m_pFrameBuffer1 = (void *)OSRoundUp32B(pArenaLo);
    g_oVideoState.m_pFrameBuffer2 = (void *)OSRoundUp32B((u32)g_oVideoState.m_pFrameBuffer1 + uiSize);
    g_oVideoState.m_pFrameBuffer = g_oVideoState.m_pFrameBuffer2;
    OSSetArenaLo((void *)OSRoundUp32B((u32)g_oVideoState.m_pFrameBuffer2 + uiSize));
}

static void TGFXInitFifo(void)
{
    g_oVideoState.m_pFifoBuffer = (void *)OSRoundUp32B(OSGetArenaLo());
    OSSetArenaLo((void *)OSRoundUp32B((u32)g_oVideoState.m_pFifoBuffer + TGFX_FIFO_SIZE));
}

static void TGFXInitGX(void)
{
    GXSetViewport(0.0f, 0.0f, g_oVideoState.m_oMode.fbWidth, g_oVideoState.m_oMode.efbHeight, 0.0f, 1.0f);
    GXSetScissor(0, 0, g_oVideoState.m_oMode.fbWidth, g_oVideoState.m_oMode.efbHeight);
    GXSetDispCopyYScale(GXGetYScaleFactor(g_oVideoState.m_oMode.efbHeight, g_oVideoState.m_oMode.xfbHeight));
    GXSetDispCopySrc(0, 0, g_oVideoState.m_oMode.fbWidth, g_oVideoState.m_oMode.efbHeight);
    GXSetDispCopyDst(g_oVideoState.m_oMode.fbWidth, g_oVideoState.m_oMode.xfbHeight);
    GXSetCopyFilter(g_oVideoState.m_oMode.aa, g_oVideoState.m_oMode.sample_pattern, GX_TRUE, g_oVideoState.m_oMode.vfilter);

    if (g_oVideoState.m_oMode.aa)
        GXSetPixelFmt(GX_PF_RGB565_Z16, GX_ZC_LINEAR);
    else
        GXSetPixelFmt(GX_PF_RGBA6_Z24, GX_ZC_LINEAR);

    GXCopyDisp(g_oVideoState.m_pFrameBuffer, GX_TRUE);
    GXSetDispCopyGamma(GX_GM_1_0);
}

static void TGFXInitVI(void)
{
    VISetNextFrameBuffer(g_oVideoState.m_pFrameBuffer1);
    g_oVideoState.m_pFrameBuffer = g_oVideoState.m_pFrameBuffer2;
    VIFlush();
    VIWaitForRetrace();
    if (g_oVideoState.m_oMode.viTVmode & VI_NON_INTERLACE)
        VIWaitForRetrace();
}

void TGFXSwapBuffers(void)
{
    VISetNextFrameBuffer(g_oVideoState.m_pFrameBuffer);
    if (g_oVideoState.m_bFirstFrame) {
        VISetBlack(FALSE);
        g_oVideoState.m_bFirstFrame = FALSE;
    }
    VIFlush();
    VIWaitForRetrace();
    if (g_oVideoState.m_pFrameBuffer == g_oVideoState.m_pFrameBuffer1)
        g_oVideoState.m_pFrameBuffer = g_oVideoState.m_pFrameBuffer2;
    else
        g_oVideoState.m_pFrameBuffer = g_oVideoState.m_pFrameBuffer1;
}

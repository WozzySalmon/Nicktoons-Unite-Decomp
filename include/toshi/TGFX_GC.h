#ifndef TOSHI_TGFX_GC_H
#define TOSHI_TGFX_GC_H

// Toshi's C functions for the GameCube's picture (Toshi/Source/TRender/TGFX_GC.c,
// in main.dol): Nintendo's demo library (DEMOInit.c) with other names. TGFXInit
// is named in a message; the other names are ours, after Nintendo's DEMO ones.

#include "dolphin/gxvi.h"

typedef struct TGFXState {
    void *m_pFrameBuffer1;    // 0x0
    void *m_pFrameBuffer2;    // 0x4
    void *m_pFrameBuffer;     // 0x8: the one that isn't on the screen
    void *m_pFifoBuffer;      // 0xC
    void *m_pFifo;            // 0x10
    GXRenderModeObj m_oMode;  // 0x14
    u8 m_bFirstFrame;         // 0x50: the screen is still black
} TGFXState;

extern TGFXState g_oVideoState;

#ifdef __cplusplus
extern "C" {
#endif
void TGFXInit(void);
void TGFXBeforeRender(void);
void TGFXDoneRender(void);
void TGFXSwapBuffers(void);
// Sets up drawing in pixels, for text on top of everything, and back.
void TGFXBeginText(void);
void TGFXEndText(void);
void TGFXDrawDone(void);
#ifdef __cplusplus
}
#endif

#endif

// Unit 0x7F2B6120-0x7F2B66C0: the GameCube part of TViewport
// (include/toshi/TViewport.h), as OpenBarnyard's TViewport_DX8.cpp: the
// SKU hooks. BeginSKU sets the GX viewport and scissor box and clears the
// viewport, either through the copy clear colour (on the first viewport of
// a frame) or by drawing a quad in the background colour.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TViewport.h"
#include "toshi/TGFX_GC.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"

// Set by the GameCube renderer's BeginScene: the next viewport clears the
// frame through the copy clear colour (toshi/TRenderGCInterface.cpp).
extern TINT g_iClearScreen;
// The depth of the clear quad.
TFLOAT g_fClearDepth = 16777214.0f;

void TViewport::InitialiseSKU()
{
    m_oRenderContext.SetCameraMode(1);
}

void TViewport::DeinitialiseSKU()
{
}

void TViewport::ChangeSKU(ChangeEvent *a_pEvent)
{
}

void TViewport::BeginSKU()
{
    if (m_aUnk14 != TTRUE)
        return;

    const GXRenderModeObj &rcMode = g_oVideoState.m_oMode;
    TFLOAT fScale = (TFLOAT)rcMode.efbHeight / (TFLOAT)rcMode.xfbHeight;
    TINT iX = (TINT)GetX();
    TINT iY = (TINT)GetY();
    TINT iWidth = (TINT)GetWidth();
    TINT iHeight = (TINT)(GetHeight() * fScale);

    if (iX < 0) {
        iWidth += iX;
        iX = 0;
    }
    if (iY < 0) {
        iHeight += iY;
        iY = 0;
    }
    if (iWidth < 0)
        iWidth = 0;
    if (iHeight < 0)
        iHeight = 0;
    if (iX + iWidth > 0x6AB) {
        if (iX > 0x6AB)
            iX = 0;
        iWidth = 0x6AC - iX;
    }
    if (iY + iHeight > 0x6AB) {
        if (iY > 0x6AB)
            iY = 0;
        iHeight = 0x6AC - iY;
    }

    TFLOAT fX = (TFLOAT)iX;
    TFLOAT fY = (TFLOAT)iY;
    TFLOAT fWidth = (TFLOAT)iWidth;
    TFLOAT fHeight = (TFLOAT)iHeight;
    GXSetViewport(fX, fY, fWidth, fHeight, GetMinZ(), GetMaxZ());
    GXSetScissor(iX, iY, iWidth, iHeight);

    TINT iClear = (m_bAllowBackgroundClear == TTRUE);
    if (m_aUnk10 == TTRUE)
        iClear |= 2;
    if (iClear == 0)
        return;

    if (g_iClearScreen) {
        TUINT8 r, g, b, a;
        GetBackgroundColor(r, g, b, a);
        GXColor oColour = { r, g, b };
        GXSetCopyClear(oColour, 0xFFFFFF);
        g_iClearScreen = 0;
        return;
    }

    TUINT8 r, g, b, a;
    GetBackgroundColor(r, g, b, a);
    TMatrix44 oProjection;
    TFLOAT afSavedProjection[8];
    TGXMatrix oIdentity;

    GXSetCullMode(0);
    GXSetColorUpdate((TUINT8)m_bAllowBackgroundClear);
    GXSetZMode(1, 7, (TUINT8)m_aUnk10);
    GXSetAlphaCompare(7, 0x80, 1, 0, 0);
    GXSetChanCtrl(0, 0, 0, 1, 1, 0, 2);
    GXSetChanCtrl(2, 0, 1, 1, 0, 0, 2);
    GXSetViewport(fX, fY, fWidth, fHeight, 0.0f, 1.0f);
    C_MTXOrtho(&oProjection, 0.0f, fHeight, 0.0f, fWidth, 0.0f, -16777215.0f);
    GXGetProjectionv(afSavedProjection);
    GXSetProjection(&oProjection, 1);
    PSMTXIdentity(&oIdentity);
    GXLoadNrmMtxImm(&oIdentity, 0);
    GXLoadPosMtxImm(&oIdentity, 0);
    GXSetVtxAttrFmt(1, 9, 1, 4, 0);
    GXSetVtxAttrFmt(1, 0xB, 1, 5, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 4);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetBlendMode(1, 4, 5, 0xF);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXBegin(0x80, 1, 4);

    TUINT32 uiColour = (r << 24) | (g << 16) | (b << 8);
    GXPosition3f32(0.0f, 0.0f, g_fClearDepth);
    GXColor1u32(uiColour);
    GXPosition3f32(fWidth, 0.0f, g_fClearDepth);
    GXColor1u32(uiColour);
    GXPosition3f32(fWidth, fHeight, g_fClearDepth);
    GXColor1u32(uiColour);
    GXPosition3f32(0.0f, fHeight, g_fClearDepth);
    GXColor1u32(uiColour);

    GXSetProjectionv(afSavedProjection);
    GXSetZMode(1, 3, 1);
    GXSetColorUpdate(1);
    GXSetViewport(fX, fY, fWidth, fHeight, GetMinZ(), GetMaxZ());
    m_pRenderCtx->Update();
}

void TViewport::EndSKU()
{
}

void TViewport::Unk01()
{
}

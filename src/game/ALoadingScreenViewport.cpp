// Unit 0x7F06139C-0x7F062310: ALoadingScreenViewport.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AWorldShaderHAL.h"
#include "game/ALoadingScreenViewport.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"

// --- The copy-out viewport (the loading screen's) and the renderer's resources.

// The settings of the screen copy (the loading screen turns it on): the four
// optional blur passes and their offsets.
TINT g_iScreenEffectsOn = 1;

TINT g_iScreenEffectsAlt = 0;

TINT g_iBlurOn = 1;

TFLOAT g_fBlurOffset4 = 0.02f;

TINT g_iBlurPass3On = 1;

TFLOAT g_fBlurOffset3 = 0.02f;

TINT g_iBlurPass2On = 1;

TFLOAT g_fBlurOffset2 = 0.02f;

TINT g_iBlurPass1On = 1;

TFLOAT g_fBlurOffset1 = 0.01f;

// The texture region callback EndSKU replaces while it draws.
void *g_pfnOldTexRegionCallback;

// The two texture objects of the screen's halves and their cache regions.
GXTexObj s_aFrameTextures[2];
TUINT8 g_aTexCacheRegions[6 * 0x10]; // GXTexRegion
TUINT8 g_aFrameTexRegions[2 * 0x10];

TUINT8 *ALoadingScreenViewport::ResetTextureRegions()
{
    TUINT8 *pRegion = g_aTexCacheRegions;
    GXInvalidateTexRegion(pRegion);
    return pRegion;
}

ALoadingScreenViewport::ALoadingScreenViewport()
    : TViewport(TTRUE)
{
    for (TINT i = 0; i <= 5; i++)
        GXInitTexCacheRegion(g_aTexCacheRegions + i * 0x10, GX_FALSE, i * 0x8000, GX_TEXCACHE_32K, 0x80000 + i * 0x8000, GX_TEXCACHE_32K);
    m_iWidth = 0x280;
    m_iHeight = 0x1C0;
    // DEADCODE: nothing uses the ratio. The original loads the int-to-float
    // constants here, before the calls, so an unused conversion was here; what
    // it computed and its name are guesses (docs/prodg/floats_math.md).
    TFLOAT fAspect = (TFLOAT)m_iWidth / (TFLOAT)m_iHeight;
    GXInitTexPreLoadRegion(g_aFrameTexRegions, 0x4B800, 0x1A400, 0xCB800, 0x1A400);
    GXInitTexPreLoadRegion(g_aFrameTexRegions + 0x10, 0x65C00, 0x1A400, 0xE5C00, 0x1A400);
    m_aiX[0] = 0;
    m_aiY[0] = 0;
    m_aiWidth[0] = m_iWidth;
    m_aiHeight[0] = m_iHeight;
    m_aiX[1] = 0;
    m_aiY[1] = 0;
    m_aiWidth[1] = m_aiWidth[0] * 0.5f;
    m_aiHeight[1] = m_aiHeight[0] * 0.5f;
    m_aiX[2] = m_aiWidth[1];
    m_aiY[2] = 0;
    m_aiWidth[2] = m_aiWidth[1] * 0.5f;
    m_aiHeight[2] = m_aiHeight[1] * 0.5f;
    m_aiX[3] = m_aiX[2];
    m_aiY[3] = m_aiHeight[2];
    m_aiWidth[3] = m_aiWidth[2] * 0.5f;
    m_aiHeight[3] = m_aiHeight[2] * 0.5f;
    m_aiX[4] = m_aiX[3] + m_aiWidth[3];
    m_aiY[4] = m_aiY[3];
    m_aiWidth[4] = m_aiWidth[3] * 0.5f;
    m_aiHeight[4] = m_aiHeight[3] * 0.5f;
}

// The empty overrides are in the order of the vtable slots they fill
// (ChangeSKU after EndSKU).
void ALoadingScreenViewport::InitialiseSKU()
{
}

void ALoadingScreenViewport::DeinitialiseSKU()
{
}

void ALoadingScreenViewport::BeginSKU()
{
}

// Slot 3: copies the screen out in two halves, blurs it in up to four
// smaller passes and draws it back.
void ALoadingScreenViewport::EndSKU()
{
    if (g_iScreenEffectsOn != 0) {
        m_pFrameBuffer = (void *)(((TINT)TOrderTable::TakePacketMemory(0x3C020) + 0x1F) & ~0x1F);
        g_pfnOldTexRegionCallback = GXSetTexRegionCallback(ResetTextureRegions);
        GXTexModeSync();
        GXSetAlphaUpdate(GX_TRUE);
        for (TINT i = 0; i < 2; i++) {
            GXSetTexCopySrc((TUINT16)i * 0xF0, 0, 0xF0, m_iHeight * 0.5f);
            GXSetTexCopyDst(0xF0, m_iHeight * 0.5f, GX_TF_RGBA8, GX_FALSE);
            GXCopyTex(m_pFrameBuffer, GX_FALSE);
            GXPixModeSync();
            GXInitTexObj(&s_aFrameTextures[i], m_pFrameBuffer, 0xF0, m_iHeight * 0.5f, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD(&s_aFrameTextures[i], GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            GXPreLoadEntireTexture(&s_aFrameTextures[i], g_aFrameTexRegions + i * 0x10);
        }
        SetUpPieceDrawing();
        CopyPiece(0, 0, 1);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ZERO, GX_LO_SET);
        if (g_iScreenEffectsAlt != 0) {
            DrawPiece(1, 0.0f, 0.0f, 0xFF);
            GXSetTexRegionCallback(g_pfnOldTexRegionCallback);
            GXDrawDone();
            TOrderTable::ReturnPacketMemory();
            return;
        }
        for (TINT j = 0; j < 4; j++)
            DrawPiece(j + 1, 0.0f, 0.0f, 0xFF);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_SET);
        if (g_iBlurOn != 0) {
            CopyPiece(4, 1, 0);
            DrawPiece(4, g_fBlurOffset4, 0.0f, 0x7F);
            DrawPiece(4, -g_fBlurOffset4, -g_fBlurOffset4, 0x55);
            DrawPiece(5, -g_fBlurOffset4, g_fBlurOffset4, 0x3F);
        }
        if (g_iBlurPass3On != 0) {
            CopyPiece(4, 0, 0);
            DrawPiece(3, g_fBlurOffset3, 0.0f, 0x7F);
            DrawPiece(3, -g_fBlurOffset3, -g_fBlurOffset3, 0x55);
            DrawPiece(3, -g_fBlurOffset3, g_fBlurOffset3, 0x3F);
        }
        if (g_iBlurPass2On != 0) {
            CopyPiece(3, 0, 0);
            DrawPiece(2, g_fBlurOffset2, 0.0f, 0x7F);
            DrawPiece(2, -g_fBlurOffset2, -g_fBlurOffset2, 0x55);
            DrawPiece(2, -g_fBlurOffset2, g_fBlurOffset2, 0x3F);
        }
        if (g_iBlurPass1On != 0) {
            CopyPiece(2, 0, 0);
            DrawPiece(1, g_fBlurOffset1, 0.0f, 0x7F);
            DrawPiece(1, -g_fBlurOffset1, -g_fBlurOffset1, 0x55);
            DrawPiece(1, -g_fBlurOffset1, g_fBlurOffset1, 0x3F);
        }
        CopyPiece(1, 1, 0);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_SET);
        GXLoadTexObjPreLoaded(s_aFrameTextures, g_aFrameTexRegions, GX_TEXMAP0);
        DrawQuad(0, 0, 0xF0, m_iHeight * 0.5f, 0.0f, 0.0f, 0xFF);
        GXLoadTexObjPreLoaded(&s_aFrameTextures[1], g_aFrameTexRegions + 0x10, GX_TEXMAP0);
        DrawQuad(0xF0, 0, 0xF0, m_iHeight * 0.5f, 0.0f, 0.0f, 0xFF);
        GXLoadTexObj(&m_aObjects[1], GX_TEXMAP0);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_SET);
        DrawQuad(0, 0, 0x280, m_iHeight, 0.0f, 0.0f, 0xFF);
        GXSetTexRegionCallback(g_pfnOldTexRegionCallback);
        TOrderTable::ReturnPacketMemory();
    }
}

void ALoadingScreenViewport::ChangeSKU(ChangeEvent *a_pEvent)
{
}

void ALoadingScreenViewport::SetUpPieceDrawing()
{
    TINT iWidth = 640;
    GXSetCullMode(GX_CULL_NONE);
    GXSetAlphaCompare(GX_ALWAYS, 0x80, GX_AOP_OR, GX_NEVER, 0);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    TINT iHeight = m_iHeight;
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT0, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    TFLOAT fWidth = static_cast<TFLOAT>(iWidth);
    TFLOAT fHeight = static_cast<TFLOAT>(iHeight);
    GXSetViewport(1.0f, 1.0f, fWidth, fHeight, 0.0f, 1.0f);
    TUINT8 aProjection[0x40];
    TGXMatrix mIdentity;
    C_MTXOrtho(aProjection, 0.0f, fHeight, 0.0f, fWidth, 0.0f, -16777215.0f);
    GXSetProjection(aProjection, GX_ORTHOGRAPHIC);
    PSMTXIdentity(&mIdentity);
    GXLoadNrmMtxImm(&mIdentity, GX_PNMTX0);
    GXLoadPosMtxImm(&mIdentity, GX_PNMTX0);
    GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
}

void ALoadingScreenViewport::DrawPiece(TINT a_iIndex, TFLOAT a_fU, TFLOAT a_fV, TUINT8 a_ucAlpha)
{
    DrawQuad(m_aiX[a_iIndex], m_aiY[a_iIndex], m_aiWidth[a_iIndex], m_aiHeight[a_iIndex], a_fU, a_fV, a_ucAlpha);
}

void ALoadingScreenViewport::DrawQuad(TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight, TFLOAT a_fU, TFLOAT a_fV, TINT a_iAlpha)
{
    TINT16 iLeft = a_iX - 1;
    TINT16 iRight = (a_iX + a_iWidth) - 1;
    TINT16 iTop = a_iY - 1;
    TINT16 iBottom = (a_iY + a_iHeight) - 1;
    TFLOAT fV2 = a_fV + 1.0f;
    TFLOAT fU2 = a_fU + 1.0f;

    GXPixModeSync();
    GXTexModeSync();
    GXBegin(GX_QUADS, GX_VTXFMT1, 4);
    TUINT8 uiAlpha = a_iAlpha;
#define GX_VERTEX(X, Y, U, V) \
    *reinterpret_cast<volatile TINT16 *>(&GXWGFifo[0]) = X; \
    *reinterpret_cast<volatile TINT16 *>(&GXWGFifo[0]) = Y; \
    *reinterpret_cast<volatile TINT16 *>(&GXWGFifo[0]) = 0; \
    *reinterpret_cast<volatile signed char *>(&GXWGFifo[0]) = -1; \
    *reinterpret_cast<volatile signed char *>(&GXWGFifo[0]) = -1; \
    *reinterpret_cast<volatile signed char *>(&GXWGFifo[0]) = -1; \
    *reinterpret_cast<volatile TUINT8 *>(&GXWGFifo[0]) = uiAlpha; \
    GXWGFifo[0].m_fValue = U; \
    GXWGFifo[0].m_fValue = V;
    GX_VERTEX(iLeft, iTop, a_fU, a_fV)
    GX_VERTEX(iRight, iTop, fU2, a_fV)
    GX_VERTEX(iRight, iBottom, fU2, fV2)
    GX_VERTEX(iLeft, iBottom, a_fU, fV2)
#undef GX_VERTEX
}

void ALoadingScreenViewport::CopyPiece(TINT a_iIndex, TINT a_iObject, TINT a_iMode)
{
    TINT iFormat = GX_TF_RGB5A3;
    TINT iWidth;
    TINT iHeight;
    TINT iFlag;
    if (a_iIndex != 0)
        iFormat = GX_TF_RGB565;
    if (a_iMode == 1) {
        iFlag = GX_TRUE;
        iWidth = static_cast<TINT>(static_cast<TFLOAT>(m_aiWidth[a_iIndex]) * 0.5f);
        iHeight = static_cast<TINT>(static_cast<TFLOAT>(m_aiHeight[a_iIndex]) * 0.5f);
    } else {
        iWidth = m_aiWidth[a_iIndex];
        iHeight = m_aiHeight[a_iIndex];
        iFlag = GX_FALSE;
    }
    GXSetTexCopySrc(m_aiX[a_iIndex], m_aiY[a_iIndex], m_aiWidth[a_iIndex], m_aiHeight[a_iIndex]);
    GXSetTexCopyDst(iWidth, iHeight, iFormat, iFlag);
    GXCopyTex(m_pFrameBuffer, GX_FALSE);
    GXPixModeSync();
    GXTexObj *pObject = &m_aObjects[a_iObject];
    GXInitTexObj(pObject, m_pFrameBuffer, iWidth, iHeight, iFormat, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(pObject, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(pObject, GX_TEXMAP0);
}

// Unit 0x7F06139C-0x7F062310: ALoadingScreenViewport.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AWorldShaderHAL.h"
#include "game/ALoadingScreenViewport.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"

// --- The copy-out viewport (the loading screen's) and the renderer's resources.

extern TUINT8 g_aTexCacheRegions[];

extern TUINT8 g_aFrameTexRegions[];

extern TUINT8 g_aBackFrameTexRegion[];

// The settings of the screen copy (the loading screen turns it on): the four
// optional blur passes and their offsets.
extern TINT g_iScreenEffectsOn;

extern TINT g_iScreenEffectsAlt;

extern TINT g_iBlurOn;

extern TFLOAT g_fBlurOffset4;

extern TINT g_iBlurPass3On;

extern TFLOAT g_fBlurOffset3;

extern TINT g_iBlurPass2On;

extern TFLOAT g_fBlurOffset2;

extern TINT g_iBlurPass1On;

extern TFLOAT g_fBlurOffset1;

// The texture region callback EndSKU replaces while it draws.
void *g_pfnOldTexRegionCallback;

// The two texture objects of the screen's halves and their cache regions.
extern GXTexObj s_aFrameTextures[2];

extern GXTexObj g_oBackFrameTexture;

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
        GXInitTexCacheRegion(g_aTexCacheRegions + i * 0x10, 0, i * 0x8000, 0, 0x80000 + i * 0x8000, 0);
    m_iWidth = 0x280;
    m_iHeight = 0x1C0;
    // DEADCODE: nothing uses the ratio. The original loads the int-to-float
    // constants here, before the calls, so an unused conversion was here; what
    // it computed and its name are guesses (docs/prodg/floats_math.md).
    TFLOAT fAspect = (TFLOAT)m_iWidth / (TFLOAT)m_iHeight;
    GXInitTexPreLoadRegion(g_aFrameTexRegions, 0x4B800, 0x1A400, 0xCB800, 0x1A400);
    GXInitTexPreLoadRegion(g_aBackFrameTexRegion, 0x65C00, 0x1A400, 0xE5C00, 0x1A400);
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
// (Unk05, Unk06, BeginSKU; ChangeSKU after EndSKU).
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
        g_pfnOldTexRegionCallback = GXSetTexRegionCallback((void *)ResetTextureRegions);
        GXTexModeSync();
        GXSetAlphaUpdate(1);
        for (TINT i = 0; i < 2; i++) {
            GXSetTexCopySrc((TUINT16)i * 0xF0, 0, 0xF0, m_iHeight * 0.5f);
            GXSetTexCopyDst(0xF0, m_iHeight * 0.5f, 6, 0);
            GXCopyTex(m_pFrameBuffer, 0);
            GXPixModeSync();
            GXInitTexObj(&s_aFrameTextures[i], m_pFrameBuffer, 0xF0, m_iHeight * 0.5f, 6, 0, 0, 0);
            GXInitTexObjLOD(&s_aFrameTextures[i], 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
            GXPreLoadEntireTexture(&s_aFrameTextures[i], g_aFrameTexRegions + i * 0x10);
        }
        SetUpPieceDrawing();
        CopyPiece(0, 0, 1);
        GXSetBlendMode(1, 4, 0, 0xF);
        if (g_iScreenEffectsAlt != 0) {
            DrawPiece(1, 0.0f, 0.0f, 0xFF);
            GXSetTexRegionCallback(g_pfnOldTexRegionCallback);
            GXDrawDone();
            TOrderTable::ReturnPacketMemory();
            return;
        }
        for (TINT j = 0; j < 4; j++)
            DrawPiece(j + 1, 0.0f, 0.0f, 0xFF);
        GXSetBlendMode(1, 4, 1, 0xF);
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
        GXSetBlendMode(1, 1, 0, 0xF);
        GXLoadTexObjPreLoaded(s_aFrameTextures, g_aFrameTexRegions, 0);
        DrawQuad(0, 0, 0xF0, m_iHeight * 0.5f, 0.0f, 0.0f, 0xFF);
        GXLoadTexObjPreLoaded(&g_oBackFrameTexture, g_aBackFrameTexRegion, 0);
        DrawQuad(0xF0, 0, 0xF0, m_iHeight * 0.5f, 0.0f, 0.0f, 0xFF);
        GXLoadTexObj(&m_aObjects[1], 0);
        GXSetBlendMode(1, 1, 1, 0xF);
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
    GXSetCullMode(0);
    GXSetAlphaCompare(7, 0x80, 1, 0, 0);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevSwapMode(1, 0, 0);
    TINT iHeight = m_iHeight;
    GXSetChanCtrl(0, 0, 0, 1, 1, 0, 2);
    GXSetChanCtrl(2, 0, 1, 1, 0, 0, 2);
    TFLOAT fWidth = static_cast<TFLOAT>(iWidth);
    TFLOAT fHeight = static_cast<TFLOAT>(iHeight);
    GXSetViewport(1.0f, 1.0f, fWidth, fHeight, 0.0f, 1.0f);
    TUINT8 aProjection[0x40];
    TGXMatrix mIdentity;
    C_MTXOrtho(aProjection, 0.0f, fHeight, 0.0f, fWidth, 0.0f, -16777215.0f);
    GXSetProjection(aProjection, 1);
    PSMTXIdentity(&mIdentity);
    GXLoadNrmMtxImm(&mIdentity, 0);
    GXLoadPosMtxImm(&mIdentity, 0);
    GXSetVtxAttrFmt(1, 9, 1, 3, 0);
    GXSetVtxAttrFmt(1, 0xD, 1, 4, 0);
    GXSetVtxAttrFmt(1, 0xB, 1, 5, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 0);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetBlendMode(1, 4, 5, 0xF);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 1);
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
    GXBegin(0x80, 1, 4);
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
    TINT iFormat = 5;
    TINT iWidth;
    TINT iHeight;
    TINT iFlag;
    if (a_iIndex != 0)
        iFormat = 4;
    if (a_iMode == 1) {
        iFlag = 1;
        iWidth = static_cast<TINT>(static_cast<TFLOAT>(m_aiWidth[a_iIndex]) * 0.5f);
        iHeight = static_cast<TINT>(static_cast<TFLOAT>(m_aiHeight[a_iIndex]) * 0.5f);
    } else {
        iWidth = m_aiWidth[a_iIndex];
        iHeight = m_aiHeight[a_iIndex];
        iFlag = 0;
    }
    GXSetTexCopySrc(m_aiX[a_iIndex], m_aiY[a_iIndex], m_aiWidth[a_iIndex], m_aiHeight[a_iIndex]);
    GXSetTexCopyDst(iWidth, iHeight, iFormat, iFlag);
    GXCopyTex(m_pFrameBuffer, 0);
    GXPixModeSync();
    GXTexObj *pObject = &m_aObjects[a_iObject];
    GXInitTexObj(pObject, m_pFrameBuffer, iWidth, iHeight, iFormat, 0, 0, 0);
    GXInitTexObjLOD(pObject, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(pObject, 0);
}
